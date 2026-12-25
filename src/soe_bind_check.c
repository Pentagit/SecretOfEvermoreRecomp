/*
 * Every bound C routine against the ROM's own code, from entry states, inside the recomp (the native counterpart of
 * everscript-vscode's gate G1, tools/c-to-rom/g1.mts, which compiles the C for the 65816 and runs both on a slow interpreter).
 *
 * For each state the routine runs twice from the same machine: its ROM code in the interpreter with every generic row off, and
 * its C through the same helper the game uses, with the deadline ignored. Then everything must be equal: A X Y S D DB P, all 128 KB
 * of WRAM with the dead bytes below S (what the walk's pushes leave, SOE_PUSH), VRAM, CGRAM and OAM, and the master clock (the marks,
 * SOE_LOAD). G1 sees neither of the last two; a replay sees them only on the paths it takes.
 *
 *   SOE_BIND_CHECK=<list>          one line per row: name, bus address (hex), file of states (soe_state_capture.c's records)
 *   SOE_BIND_CHECK_FUZZ=<n>        variants of each state (default 24): registers, flags, direct page, variables
 *   SOE_BIND_CHECK_SWEEP=1         no variants of the state: the state itself, started n times, 2 clocks earlier before line 0 each time
 *   SOE_BIND_CHECK_ONE=<n>:<k>     only the variant k of state n, as the first difference names it (a state alone: <n>:0)
 *   SOE_BIND_CHECK_LOG=<file>      what the runs say on stderr, appended (with SOE_HLE_LOG=1: which C ran, how it ended)
 *   SOE_BIND_CHECK_COVER=<dir>     <name>.txt per row: the ROM addresses its states ran
 *
 * Each run is a child process (fork): a state can hang the ROM code or stop the walk, and nothing it did to the machine stays.
 * A variant counts only when the ROM code itself comes back from it, and the C may stop at an I/O address a random pointer named
 * (soe_bus). One line per row: "<name> real <ok>/<n> fuzz <ok>/<n> clock <ok>/<n> io <n> stop <ok>/<n>" (stop: the C left at a loop
 * head, where the game may stop it, and the ROM code finished with its registers), then the first difference of each kind.
 */
#include "soe_bind_check.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "snes/interp_bridge.h"
#include "snes/ppu.h"
#include "snes/snes.h"
#include "soe_frame_driver.h"
#include "soe_mesen_rules.h"

int g_soe_bind_check, g_soe_bind_check_leave, g_soe_bind_check_admitted;
uint32_t g_soe_bind_check_back;

#if defined(__unix__) || defined(__APPLE__)
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

enum { LINE = 1364, HEADER = 24, WRAM_BYTES = 0x20000, ROM_BYTES = 0x400000, AT_REST = 0x8084E1 /* any address: the hook runs instead of it */ };
typedef struct { uint8_t h[HEADER]; uint8_t ram[WRAM_BYTES]; } State;
typedef struct {
    bool done;
    int declined;
    int ret;
    uint16_t a, x, y, s, d;
    uint8_t db, p;
    uint64_t clocks, picture, longest;
    uint8_t ram[WRAM_BYTES];
    char said[400];
} Result;

static char s_log[64];                      /* what a child says on stderr */
static Result *s_result;                    /* [0] the ROM, [1] the C: shared with the children */
static uint8_t *s_ran;                      /* a byte per ROM offset: run by the ROM code from some state */

/* S at the entry, and the highest S the routine's own code reached since: by a TCS or TXS, or by pulling what its caller pushed. Its
 * callees' frames lie below that; it is over once a return leaves S above it. */
static uint16_t s_entry_s, s_limit_s;
static uint8_t op_at(uint32_t pc24) { return g_rom[pc24 & (ROM_BYTES - 1)]; }
void soe_bind_check_moved(uint16_t s) { if (s > s_limit_s) s_limit_s = s; }
void soe_bind_check_pulled(uint16_t from, uint16_t to) { if (from == s_limit_s) s_limit_s = to; }
static bool op_pulls(uint8_t op) { return op == 0x68 || op == 0xFA || op == 0x7A || op == 0x28 || op == 0xAB || op == 0x2B; }
static _Noreturn void finish(CpuState *cpu, RecompReturn ret);
static void rules(uint32_t pc24, int m, int x) { (void)m; (void)x; soe_mesen_rules_instruction(pc24); }
static void (*s_hook)(uint32_t, int, int);  /* the frame driver's, for MesenCE's rules (soe_mesen_rules.c) */
static void note_pc(uint32_t pc24, int m, int x) {
    if (s_hook) s_hook(pc24, m, x);
    static uint8_t before;                  /* the instruction before, and S as it began (SNESRECOMP_WLOG_STATE keeps g_cpu true here) */
    static uint16_t s_before;
    if (before == 0x1B || before == 0x9A) soe_bind_check_moved(g_cpu.S);
    if (op_pulls(before)) soe_bind_check_pulled(s_before, g_cpu.S);
    if (g_cpu.S > s_limit_s && (before == 0x60 || before == 0x6B || before == 0x40)) finish(&g_cpu, RECOMP_RETURN_NORMAL);     /* returned, from a stack a callee moved */
    before = op_at(pc24); s_before = g_cpu.S;
    if (g_soe_bind_check == 1) s_ran[pc24 & (ROM_BYTES - 1)] = 1;
}
static uint64_t hash(const void *data, size_t n, uint64_t h) {
    const uint8_t *p = data;
    for (size_t i = 0; i < n; i++) h = (h ^ p[i]) * 1099511628211u;
    return h;
}
static uint16_t word(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }

static struct { uint32_t entry; const SoeBindRow *row; unsigned index; int mode; uint32_t wait; } s_job;
/* wait_for_nmi ($80:858C: LDA $0100, then CMP $0100 and BEQ until the NMI has counted on). No NMI comes here: its counter moves on
 * and the wait ends, for the ROM's run and the C's alike, with another button pressed every other time ($0EC6 held, $0104 new: a menu
 * then goes somewhere). */
static uint16_t count_on(void) {
    const uint16_t was = word(g_ram + 0x100), now = (uint16_t)(was + 1);
    g_ram[0x100] = (uint8_t)now; g_ram[0x101] = (uint8_t)(now >> 8);
    static unsigned waits;
    const uint32_t h = (++waits * 2654435761u) >> 16;
    const uint16_t held = waits & 1 ? (uint16_t)(0x10u << (h % 12)) : 0, before = word(g_ram + 0xEC6), fresh = held & (uint16_t)~before;
    g_ram[0xEC6] = (uint8_t)held; g_ram[0xEC7] = (uint8_t)(held >> 8);
    g_ram[0x104] = (uint8_t)fresh; g_ram[0x105] = (uint8_t)(fresh >> 8);
    return was;
}
static void nmi_came(CpuState *cpu, uint32_t pc24) {
    (void)pc24;
    const uint16_t was = count_on(), now = (uint16_t)(was + 1);
    cpu->A = was;
    cpu->P = (uint8_t)((cpu->P & ~0x83) | 0x80 | (was >= now ? 0x01 : 0));
    cpu_p_to_mirrors(cpu);
    interp_bridge_pre_opcode_redirect(0x808594);
}
/* field_spare_time_loop ($8F:9817), at its LDA $0100, PHA: the frame is over at once, no spare time. */
static void spare_time_over(CpuState *cpu, uint32_t pc24) {
    (void)pc24;
    const uint16_t was = count_on(), now = (uint16_t)(was + 1);
    g_ram[cpu->S] = (uint8_t)(was >> 8); g_ram[(uint16_t)(cpu->S - 1)] = (uint8_t)was;
    cpu->S = (uint16_t)(cpu->S - 2);
    cpu->A = now;
    cpu->P = (uint8_t)((cpu->P & ~0x83) | (now >= was ? 0x01 : 0x80));
    cpu_p_to_mirrors(cpu);
    interp_bridge_pre_opcode_redirect(0x8F9861);
}
/* The run is over: what the machine holds now. */
static uint64_t s_start;
static _Noreturn void finish(CpuState *cpu, RecompReturn ret) {
    Result *out = &s_result[s_job.mode - 1];
    out->ret = cpu->S > s_entry_s ? 0 : (int)ret;       /* it returned, to its caller or (S further up) past it */
    cpu_mirrors_to_p(cpu);
    soe_frame_driver_settle_refresh();
    out->a = cpu->A; out->x = cpu->X; out->y = cpu->Y; out->s = cpu->S; out->d = cpu->D; out->db = cpu->DB; out->p = cpu->P;
    out->clocks = cpu->master_cycles - s_start;
    out->longest = soe_bind_longest(s_job.index);
    out->declined = g_soe_bind_check_admitted >= 2 ? g_soe_bind_check_admitted - 1 : 0;
    out->picture = hash(g_ppu->oam, sizeof g_ppu->oam, hash(g_ppu->cgram, sizeof g_ppu->cgram, hash(g_ppu->vram, sizeof g_ppu->vram, 14695981039346656037u)));
    memcpy(out->ram, g_ram, WRAM_BYTES);
    out->done = true;
    fflush(stderr);
    _exit(0);
}
_Noreturn void soe_bind_check_leave(CpuState *cpu, uint32_t pc24) {
    RecompReturn ret = RECOMP_RETURN_NORMAL;
    for (;;) {
        const uint16_t s = cpu->S;
        uint32_t back = 0;
        cpu->PB = (uint8_t)(pc24 >> 16);
        g_soe_bind_check_back = 0;
        ret = cpu_dispatch_call_pc_pushed(cpu, pc24, pc24, 3, &back);
        if (!back) back = g_soe_bind_check_back;
        if (cpu->S > s_limit_s || cpu->S <= s) finish(cpu, ret);
        if (!back) {                                     /* a bound row's C returned: its frame says to where */
            const uint8_t *f = g_ram + cpu->S;
            back = cpu->S - s == 3 ? (uint32_t)f[0] << 16 | (uint16_t)(word(f - 2) + 1) : (pc24 & 0xFF0000u) | (uint16_t)(word(f - 1) + 1);
        }
        pc24 = back;
    }
}
_Noreturn void soe_bind_check_returned(CpuState *cpu, uint32_t pc24) {
    if (cpu->S > s_limit_s) finish(cpu, RECOMP_RETURN_NORMAL);
    soe_bind_check_leave(cpu, pc24);
}
/* The run itself, as a hook the interpreter calls before an instruction: the C's timed I/O needs the bridge around it, as in the game. */
static void inside(CpuState *cpu, uint32_t pc24) {
    (void)pc24;
    g_soe_bind_check = s_job.mode;
    s_hook = g_interp_bridge_pc_hook ? g_interp_bridge_pc_hook : rules;
    g_interp_bridge_pc_hook = note_pc;
    cpu->PB = (uint8_t)(s_job.entry >> 16);
    cpu_add_aot_master_cycles(cpu, s_job.wait);
    soe_frame_driver_settle_refresh();
    s_start = cpu->master_cycles;
    s_entry_s = s_limit_s = cpu->S;
    uint32_t back = 0;
    const RecompReturn ret = cpu_dispatch_call_pc_pushed(cpu, s_job.entry, s_job.entry, s_job.row->rtl ? 3 : 2, &back);
    if (!back) back = g_soe_bind_check_back;
    if (cpu->S > s_entry_s && cpu->S <= s_limit_s && back) soe_bind_check_leave(cpu, back);   /* a call's return on a stack it moved up */
    finish(cpu, ret);
}
static void child(const State *st, uint32_t entry, const SoeBindRow *row, int mode, unsigned ms) {
    const int log = open(s_log, O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (log >= 0) { dup2(log, 2); close(log); }
    const char *all = getenv("SOE_BIND_CHECK_LOG");
    if (all) { const int k = open(all, O_WRONLY | O_CREAT | O_APPEND, 0600); if (k >= 0) { dup2(k, 2); close(k); } setvbuf(stderr, NULL, _IOLBF, 1024); fprintf(stderr, "== %s: the %s\n", row->name, mode == 1 ? "ROM" : "C"); }
    /* the child's own time, so that a busy machine changes nothing; real time for one that waits (the audio thread's lock) */
    const struct itimerval own = { { 0, 0 }, { ms / 1000, (ms % 1000) * 1000 } }, all_of_it = { { 0, 0 }, { ms / 1000 * 6 + 4, 0 } };
    signal(SIGALRM, SIG_DFL);
    signal(SIGPROF, SIG_DFL);
    setitimer(ITIMER_PROF, &own, NULL);
    setitimer(ITIMER_REAL, &all_of_it, NULL);
    memcpy(g_ram, st->ram, WRAM_BYTES);
    CpuState *cpu = &g_cpu;
    cpu->A = word(st->h + 8); cpu->X = word(st->h + 10); cpu->Y = word(st->h + 12); cpu->S = word(st->h + 14); cpu->D = word(st->h + 16);
    cpu->DB = st->h[18]; cpu->P = st->h[19]; cpu->PB = (uint8_t)(entry >> 16);
    cpu_p_to_mirrors(cpu);
    s_job.entry = entry; s_job.row = row; s_job.mode = mode;
    setenv("SNESRECOMP_WLOG_STATE", "1", 1);
    if (mode == 1) cpu_select_interpreted_program();         /* no helper at all: one that hands back to the ROM code does so in a host call */
    interp_bridge_set_pre_opcode_hook(AT_REST, inside);
    interp_bridge_add_pre_opcode_hook(0x80858C, nmi_came);
    interp_bridge_add_pre_opcode_hook(0x8F981D, spare_time_over);
    interp_bridge_run(cpu, AT_REST);
    _exit(1);
}
/* One run; false when it did not come back (killed by its timer, an abort). */
static bool run(const State *st, uint32_t entry, const SoeBindRow *row, int mode, unsigned ms) {
    Result *out = &s_result[mode - 1];
    out->done = false;
    out->said[0] = 0;
    fflush(NULL);
    const pid_t pid = fork();
    if (pid == 0) child(st, entry, row, mode, ms);
    int status = 0;
    if (pid < 0 || waitpid(pid, &status, 0) != pid) return false;
    if (out->done) return true;
    if (WIFSIGNALED(status) && (WTERMSIG(status) == SIGALRM || WTERMSIG(status) == SIGPROF)) { snprintf(out->said, sizeof out->said, "no return"); return false; }
    FILE *f = fopen(s_log, "r");
    if (f) { while (fgets(out->said, sizeof out->said, f) && strstr(out->said, "SOE_HLE_MEASURE")) { } fclose(f); }
    out->said[strcspn(out->said, "\n")] = 0;
    if (!out->said[0]) snprintf(out->said, sizeof out->said, "ended by signal %d", WIFSIGNALED(status) ? WTERMSIG(status) : 0);
    return false;
}
/* The first difference between the two runs, or NULL. */
static const char *difference(uint16_t entry_s) {
    static char why[200];
    const Result *r = &s_result[0], *c = &s_result[1];
#define SAME(field, name, w) if (r->field != c->field) { snprintf(why, sizeof why, name " $%0" #w "X, the C $%0" #w "X", r->field, c->field); return why; }
    SAME(ret, "result", 1) SAME(s, "S", 4) SAME(a, "A", 4) SAME(x, "X", 4) SAME(y, "Y", 4) SAME(d, "D", 4) SAME(db, "DB", 2) SAME(p, "P", 2)
    if (memcmp(r->ram, c->ram, WRAM_BYTES)) {
        uint32_t i = 0, n = 0;
        for (uint32_t k = WRAM_BYTES; k-- > 0;) if (r->ram[k] != c->ram[k]) { i = k; n++; }
        const bool dead = i <= entry_s && i > (uint16_t)(entry_s - 0x100);
        snprintf(why, sizeof why, "%s $%06X: $%02X, the C $%02X (%u bytes)", dead ? "below S" : "WRAM", 0x7E0000u + i, r->ram[i], c->ram[i], n);
        return why;
    }
    if (r->picture != c->picture) return "VRAM, CGRAM or OAM";
    return NULL;
}

/* The same time, but for the DRAM refresh: outside a slice a long stretch of C pays it as one jump, and the framework takes one of
 * more than 4,096 lines for a teleport that pays none. */
static bool same_clock(uint64_t rom, uint64_t c) {
    const uint64_t d = rom > c ? rom - c : c - rom;
    return d == 0 || (rom > 1364 && d % 40 == 0 && d <= (rom / 1364 + 1) * 40);
}

static uint32_t s_seed;
static uint32_t rnd(void) { s_seed ^= s_seed << 13; s_seed ^= s_seed >> 17; s_seed ^= s_seed << 5; return s_seed; }
/* A variant of a real state: everything random (as G1's), or a little, so that it still gets past the first checks. */
static void vary(State *v, const State *st, const SoeBindRow *row, unsigned k) {
    memcpy(v, st, sizeof *v);
    const uint8_t p = v->h[19];
    const uint16_t s = word(v->h + 14), d = word(v->h + 16);
    const bool x8 = (p & 0x10) != 0;
    const unsigned kind = k % 7;
    if (kind == 0 || kind == 1) { v->h[8] = (uint8_t)rnd(); v->h[9] = (uint8_t)rnd(); }
    if (kind == 0 || kind == 2) { v->h[10] = (uint8_t)rnd(); v->h[11] = x8 ? 0 : (uint8_t)rnd(); }
    if (kind == 0 || kind == 3) { v->h[12] = (uint8_t)rnd(); v->h[13] = x8 ? 0 : (uint8_t)rnd(); }
    v->h[19] = (uint8_t)((p & ~0xC3) | (rnd() & 0xC3));
    if (kind == 0 || kind >= 4)
        for (unsigned i = 0; i < 0x100; i++) {
            const uint16_t at = (uint16_t)(d + i);
            if (at < 0x2000 && (at <= s - 0x40 || at > s) && (kind == 0 || rnd() % 6 == 0)) v->ram[at] = (uint8_t)rnd();
        }
    if (kind == 6) {                        /* another DB the helper lets the C run with */
        static const uint8_t system[] = { 0x80, 0x8C, 0x8E, 0x8F, 0x90, 0x91, 0x00, 0x0F };
        if (row->sdb) v->h[18] = system[rnd() % 8];
        else if (row->wdb) v->h[18] ^= (v->h[18] & 0xFE) == 0x7E ? 1 : 0;
        else v->h[18] = rnd() & 1 ? 0x7E + (rnd() & 1) : system[rnd() % 8];
    }
    if (kind == 4) for (unsigned i = 0x0E00; i < 0x1500; i++) if (rnd() % 8 == 0) v->ram[i] = (uint8_t)rnd();
    if (kind == 5) for (unsigned i = 0; i < 0x4F00; i++) if (i < s - 0x40u || i > s) if (rnd() % 16 == 0) v->ram[i] = rnd() & 1 ? 0 : (uint8_t)(rnd() & (rnd() & 1 ? 0xFF : 0x07));
}

/* When the run starts: a DMA halts the CPU for a time that depends on the clock it comes at (its 8-clock grid, MesenCE's HDMA event at
 * the start of line 0). So anywhere on a line, every third time in the last lines of the field. */
static bool s_sweep;                        /* SOE_BIND_CHECK_SWEEP: no other states, each started at clock after clock */
static uint32_t start_clock(unsigned n) {
    if (s_sweep) return (262u - g_snes->vPos) % 262 * LINE + 262 * LINE + LINE / 4 - 2 * n;     /* ever earlier before line 0 */
    const uint32_t on_line = rnd() % (LINE / 2) * 2;
    if (n % 3 != 2) return on_line;
    const unsigned line = 256 + rnd() % 6;
    return (line + 262 - g_snes->vPos) % 262 * LINE + on_line;
}

static void check_row(const SoeBindRow *row, unsigned index, uint32_t entry, const char *path, unsigned fuzz, const char *cover) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf("%s no states\n", row->name); return; }
    static State st, v;
    unsigned real = 0, real_ok = 0, fz = 0, fz_ok = 0, clock = 0, clock_ok = 0, io = 0, stop = 0, stop_ok = 0;
    char bad_real[640] = "", bad_fuzz[640] = "", bad_clock[640] = "", bad_stop[640] = "", bad_io[640] = "";
    memset(s_ran, 0, ROM_BYTES);
    s_job.index = index;
    uint64_t longest = 0, longest_real = 0;
    unsigned one_n = 0, one_k = 0;
    const char *only = getenv("SOE_BIND_CHECK_ONE");
    const bool one = only && sscanf(only, "%u:%u", &one_n, &one_k) == 2;
    unsigned lost = 0;                          /* states in a row the ROM code never came back from */
    int no_why = 0, no_db = 0;
    unsigned declined = 0, tried = 0, hung = 0;               /* variants run; C runs that never ended */
    for (unsigned n = 0; fread(&st, sizeof st, 1, f) == 1 && lost < 3 && hung < 3; n++) {
        for (unsigned k = 0; k <= fuzz && hung < 3; k++) {
            if (k && !one && tried > 40 && fz < tried / 20) break;     /* the variants all send the ROM code astray */
            if (k) tried++;
            s_seed = (entry * 2654435761u ^ (n * 1009u + k) * 40503u) | 1u;
            if (k && !s_sweep) vary(&v, &st, row, n * fuzz + k - 1); else v = st;
            s_job.wait = start_clock(s_sweep ? k : n + k);
            if (one && (n != one_n || k != one_k)) continue;
            const uint16_t s = word(v.h + 14);
            if (!run(&v, entry, row, 1, k ? 150 : 4000) || s_result[0].ret != RECOMP_RETURN_NORMAL || s_result[0].s <= s) {
                if (k) continue;
                lost++;
                break;                          /* not even the real state returns: its variants would only cost time */
            }
            lost = 0;
            bool back = run(&v, entry, row, 2, k ? 900 : 6000);
            /* once more: a fork while the audio thread holds the APU's lock leaves the child waiting for it */
            if (!back && !strcmp(s_result[1].said, "no return")) back = run(&v, entry, row, 2, k ? 900 : 6000);
            if (!back && !strcmp(s_result[1].said, "no return")) hung++;
            if (back && s_result[1].declined) { if (!declined++) { no_why = s_result[1].declined - 1; no_db = v.h[18]; } continue; }        /* the ROM code ran in the C's place: nothing compared */
            const char *why = back ? difference(s) : s_result[1].said;
            if (k && back && s_result[1].ret == RECOMP_RETURN_LLE_UNWIND_BASE) { io++; continue; }      /* a variant sent both off the code (BRK) */
            if (!back && (strstr(why, "bus access") || strstr(why, "pointer read from I/O"))) {
                io++;
                const unsigned kind = k ? (n * fuzz + k - 1) % 7 : 7;    /* a random pointer reaches I/O; a DB the helper admits, or a state as recorded, must not */
                if (kind >= 6 && !bad_io[0]) snprintf(bad_io, sizeof bad_io, "state %u:%u X=%04X Y=%04X DB=%02X: %s", n, k, word(v.h + 10), word(v.h + 12), v.h[18], why);
                continue;
            }
            char *bad = k ? bad_fuzz : bad_real;
            if (k) fz++; else real++;
            if (!why) { if (k) fz_ok++; else real_ok++; }
            else if (!bad[0]) snprintf(bad, 640, "state %u:%u A=%04X X=%04X Y=%04X S=%04X D=%04X DB=%02X P=%02X: %s", n, k, word(v.h + 8), word(v.h + 10), word(v.h + 12), s, word(v.h + 16), v.h[18], v.h[19], why);
            if (back && s_result[1].longest > longest) longest = s_result[1].longest;
            if (back && !k && s_result[1].longest > longest_real) longest_real = s_result[1].longest;
            if (why) continue;
            if (stop < 40 && k < 2) {                      /* the C stops at its first, second or third loop head: the ROM code goes on */
                g_soe_bind_check_leave = 1 + (int)((n + k) % 3);
                const bool b2 = run(&v, entry, row, 2, k ? 900 : 6000);
                g_soe_bind_check_leave = 0;
                const char *w2 = b2 ? difference(s) : s_result[1].said;
                stop++;
                if (!w2) stop_ok++;
                else if (!bad_stop[0]) snprintf(bad_stop, sizeof bad_stop, "state %u:%u stop %u: %s", n, k, 1 + (n + k) % 3, w2);
                if (w2) continue;
                run(&v, entry, row, 2, k ? 900 : 6000);
            }
            clock++;
            if (same_clock(s_result[0].clocks, s_result[1].clocks)) clock_ok++;
            else if (!bad_clock[0]) snprintf(bad_clock, sizeof bad_clock, "state %u:%u A=%04X X=%04X Y=%04X DB=%02X: %llu clocks, the C %llu", n, k, word(v.h + 8), word(v.h + 10), word(v.h + 12), v.h[18],
                                             (unsigned long long)s_result[0].clocks, (unsigned long long)s_result[1].clocks);
        }
    }
    fclose(f);
    printf("%s real %u/%u fuzz %u/%u clock %u/%u io %u stop %u/%u\n", row->name, real_ok, real, fz_ok, fz, clock_ok, clock, io, stop_ok, stop);
    static const char *const said_no[6] = { "A width", "X width or emulation", "D", "decimal", "DB", "off, or no time" };
    if (declined) printf("  declined: %u, first for its %s (DB=%02X)\n", declined, said_no[no_why], (unsigned)no_db);
    if (longest) printf("  longest: %llu, from the states as recorded %llu\n", (unsigned long long)longest, (unsigned long long)longest_real);
    if (bad_io[0]) printf("  io: %s\n", bad_io);
    if (bad_stop[0]) printf("  stop: %s\n", bad_stop);
    if (bad_real[0]) printf("  real: %s\n", bad_real);
    if (bad_fuzz[0]) printf("  fuzz: %s\n", bad_fuzz);
    if (bad_clock[0]) printf("  clock: %s\n", bad_clock);
    if (cover) {
        char out[1024];
        snprintf(out, sizeof out, "%s/%s.txt", cover, row->name);
        FILE *c = fopen(out, "w");
        if (c) { for (uint32_t i = 0; i < ROM_BYTES; i++) if (s_ran[i]) fprintf(c, "%06X\n", 0x800000u | i); fclose(c); }
    }
    fflush(stdout);
}

bool soe_bind_check_run(void) {
    const char *list = getenv("SOE_BIND_CHECK"), *n = getenv("SOE_BIND_CHECK_FUZZ"), *cover = getenv("SOE_BIND_CHECK_COVER");
    if (!list || !*list) return false;
    s_sweep = getenv("SOE_BIND_CHECK_SWEEP") != NULL;
    FILE *f = fopen(list, "r");
    if (!f) { fprintf(stderr, "soe_bind_check: cannot read %s\n", list); exit(2); }
    snprintf(s_log, sizeof s_log, "/tmp/soe_bind_check.%d.log", (int)getpid());
    RtlAudioSetProducerWait(NULL);          /* no pacing by the audio device: a child has no audio thread to wait for */
    s_result = mmap(NULL, 2 * sizeof *s_result, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    s_ran = mmap(NULL, ROM_BYTES, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (s_result == MAP_FAILED || s_ran == MAP_FAILED) { fprintf(stderr, "soe_bind_check: no shared memory\n"); exit(2); }
    char name[200], path[1024];
    unsigned entry;
    while (fscanf(f, "%199s %x %1023s", name, &entry, path) == 3) {
        SoeBindRow row;
        unsigned i = 0;
        while (soe_bind_row(i, &row) && strcmp(row.name, name)) i++;
        if (!soe_bind_row(i, &row)) { printf("%s not bound\n", name); continue; }
        check_row(&row, i, entry, path, n ? (unsigned)atoi(n) : 24, cover);
    }
    fclose(f);
    unlink(s_log);
    exit(0);
}
#else
/* No fork on Windows, so no check: g_soe_bind_check stays 0 and the bindings never call these; they only have to link. */
bool soe_bind_check_run(void) { return false; }
void soe_bind_check_moved(uint16_t s) { (void)s; }
void soe_bind_check_pulled(uint16_t from, uint16_t to) { (void)from; (void)to; }
_Noreturn void soe_bind_check_leave(CpuState *cpu, uint32_t pc24) { (void)cpu; (void)pc24; abort(); }
_Noreturn void soe_bind_check_returned(CpuState *cpu, uint32_t pc24) { (void)cpu; (void)pc24; abort(); }
#endif
