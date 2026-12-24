/*
 * Routines replaced with everscript-vscode's reconstructed C (`hle_func`, docs/game-rtl.md §4b).
 *
 * The C is compiled from src/bound-c/, exported from everscript-vscode's reconstructed-c (CMake: SOE_RECONSTRUCTED_C).
 * It is the documented code, never edited for us: this file only adapts the machine to it. A
 * binding must be indistinguishable from the ROM routine, so a helper takes the C path only when that is provable:
 *  - the C runs in one step, so it runs only when the routine would finish before the frame driver's next
 *    deadline, or crosses only a DRAM refresh stop with no IRQ possible (fits() below);
 *  - it charges the cycles the asm would charge on the path taken (6 master clocks per CPU cycle plus each bus
 *    access at its region's speed, as bus-exact compiled code does) and leaves S, registers, flags and the open
 *    bus as the RTL does;
 *  - it touches WRAM and ROM directly, whose access times inside the routine cannot be seen, and I/O only through
 *    soe_io_* (timed on the bus at the asm's own instruction); calls into ROM code go through soe_call_rtl/rts.
 * Otherwise the helper runs the routine's first instruction itself (when it has a `first`) and yields to the
 * scheduler at the second, a compiled root (`body=` in recomp/seed-exclusions.txt), so the ROM bytes run compiled,
 * exactly; without a `first` the yield lands at the entry and the interpreter runs that instruction.
 * Most bindings are rows of SOE_LEAVES (one generic helper, hle_leaf); the hand-written helpers are the loop heads,
 * the stepped raycast, the RNG and the routines with a `first` instruction.
 *
 * SOE_HLE_STATS=1 prints how often each helper took each path at exit. SOE_HLE_MUTATE=<helper's name> (1: all)
 * corrupts the C path's result: a control that shows the sync replays catch a wrong binding.
 */
#include <setjmp.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cpu_state.h"
#include "soe_frame_driver.h"
#include "soe_bind_check.h"
#include "soe_cost.h"
#include "common_rtl.h"
#include "common_cpu_infra.h"
#include "snes/snes.h"
#include "soe_ws_alive.h"
#include "soe_cheats.h"
#include "soe_god_mode.h"
#include "soe_room_tour.h"
#include "soe_combat_rng.h"
#include "soe_convenience.h"

#ifdef SOE_RECONSTRUCTED_C
#define SOE_COST
#include "soe.h"

/* soe.h's host bus: WRAM through any bank that maps it, and HiROM for read-only descriptor tables. */
uint8_t *soe_bus(uint32_t addr) {
    const uint8_t bank = (uint8_t)(addr >> 16);
    if (bank == 0x7E || bank == 0x7F) return &g_ram[addr & 0x1FFFF];
    if (!(bank & 0x40) && (addr & 0xFFFF) < 0x2000) return &g_ram[addr & 0x1FFF];
    if ((bank & 0x40) || (addr & 0x8000)) return (uint8_t *)&g_rom[(addr & 0x3F0000) | (addr & 0xFFFF)];
    /* save RAM: HiROM's $20-$3F/$A0-$BF:$6000-$7FFF, 8 KB a bank, mirrored over the cart's size (SOE_DB_GATE rows) */
    if ((bank & 0x60) == 0x20 && (addr & 0xE000) == 0x6000 && g_sram && g_sram_size)
        return &g_sram[(((uint32_t)(bank & 0x1F) << 13) | (addr & 0x1FFF)) & (uint32_t)(g_sram_size - 1)];
    fprintf(stderr, "soe_bindings: bus access $%06X outside WRAM/ROM/SRAM\n", (unsigned)addr);
    abort();
}

void random_number_generator_bind(soe_regs r);
void update_entity_plane_bind(soe_regs r);
void eval_tile_collision_bind(soe_regs r);
void init_entity_pool_bind(soe_regs r);
void entity_sprite_depth_bind(soe_regs r);
void vram_dma_upload_tile_block_bind(soe_regs r);
void map_anim_tile_channel_tick_and_vram_stream_bind(soe_regs r);
void oam_depth_sorted_sprite_insert_node_bind(soe_regs r);
void sprite_sorting_canopy_occlusion_and_render_depth_bind(soe_regs r);
void direction_index_from_signed_byte_pair_bind(soe_regs r);
void anim_start_record_bind(soe_regs r);
void companion_waypoint_history_poll_bind(soe_regs r);
void audio_master_volume_fade_tick_bind(soe_regs r);
void elevation_vector_shear_step_bind(soe_regs r);
void elevation_manhattan_distance_eval_bind(soe_regs r);
void elevation_compass_direction_resolve_bind(soe_regs r);
#include "raycast.h"
#include "spare_time.h"

/* The raycast's STA $004202 and LDA $004216, in the registers the game can read back. Inside the generic helper (a C that
 * inlines the raycast) they are the asm's two I/O accesses, timed on the bus like any soe_io_*. */
static bool in_generic_c(void);
uint16_t soe_multiply(uint16_t factors) {
    if (in_generic_c()) { soe_io_write16(0x4202, factors); return soe_io_read16(0x4216); }
    g_snes->multiplyA = (uint8_t)factors;
    g_snes->multiplyResult = (uint16_t)((factors & 0xFF) * (factors >> 8));
    return g_snes->multiplyResult;
}
#endif

/*
 * Generic bindings (rows of SOE_LEAVES, written by tools/bindings.mts from recomp/bindings.txt and everscript-vscode's
 * manifest src/bound-c/bindings.json): routines whose C (everscript-vscode, G1-rated) reads and writes WRAM and ROM,
 * reaches I/O through soe_io_*, calls ROM code through soe_call_rtl/rts and names its pushes the walk cannot know
 * (SOE_PUSH). One row each, one helper for all (hle_leaf below): entry, body (the second instruction), RTS or RTL,
 * the entry's A width as the CDL recorded it, a flag for asm (callees included) with DB-relative operands (then the C
 * runs only with DB $7E or $7F: soe_bus reaches no I/O), and an upper bound of the path in master clocks for fits()
 * (instructions x 10 cycles x 8 clocks, callees included; a loop's bound is measured and set in bindings.txt;
 * SOE_HLE_STATS flags a run past it). SOE_HLE_ONLY=<name>,<name> runs only those rows as C (bisecting).
 */
#include "soe_leaves.inc"   /* generated by tools/bindings.mts from recomp/bindings.txt */
#define LEAF_ID(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) id,
#define LEAF_DECL(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) RecompReturn HleLeaf_##name(CpuState *cpu);
#define LEAF_NAME(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) { #name },

enum {
    RNG, PLANE, TILE, POOL, DEPTH, RAY, SPARE, WAIT, DMA, ANIM, OAM_INSERT, SPRITE_SORT, DIR_PAIR, ANIM_START, WAYPOINT_POLL,
    AUDIO_FADE, SHEAR_STEP, MANHATTAN_DIST, COMPASS_DIR, SLEEP_WAKE, FREE_BEGIN, FREE_END, PICK_TARGET, CHECK_AGGRO, STATIONARY_PLAYER, SPAWNER, SPAWN_STEP,
    FIELD_TICK, RUN_STEP, SOE_LEAVES(LEAF_ID) BINDINGS
};
static struct { const char *name; unsigned long long c, across, compiled, over, abandoned, unknown_push, max, why[6]; bool mutate; } s_bind[BINDINGS] = {
    { "random_number_generator" }, { "update_entity_plane" }, { "eval_tile_collision" },
    { "init_entity_pool" }, { "entity_sprite_depth" }, { "companion_metatile_raycast_line_stepper" },
    { "field_spare_time_pass" }, { "wait_for_nmi_pass" },
    { "vram_dma_upload_tile_block" }, { "map_anim_tile_channel_tick_and_vram_stream" },
    { "oam_depth_sorted_sprite_insert_node" }, { "sprite_sorting_canopy_occlusion_and_render_depth" },
    { "direction_index_from_signed_byte_pair" }, { "hook_anim_start_record" }, { "companion_waypoint_history_poll" },
    { "audio_master_volume_fade_tick" }, { "elevation_vector_shear_step" },
    { "elevation_manhattan_distance_eval" }, { "elevation_compass_direction_resolve" }, { "hook_entity_sleep_wake" },
    { "hook_field_tick_free_begin" }, { "hook_field_tick_free_end" },   /* hook_: a mod's, the counts are what the mod did */
    { "hook_ai_pick_target" }, { "hook_enemy_ai_check_aggro" }, { "hook_ai_stationary_player" }, { "hook_spawner" }, { "hook_spawner_spawn_step" },
    { "hook_per_frame_field_tick" }, { "hook_run_step" }, SOE_LEAVES(LEAF_NAME)
};
SOE_LEAVES(LEAF_DECL)
static int s_stats = -1;
static unsigned long long s_frames_call, s_frames_tail, s_frames_none, s_first_past;
static void print_stats(void) {
    for (int i = 0; i < BINDINGS; i++)
        fprintf(stderr, "[hle] %s: %llu in C (%llu across a refresh stop), %llu compiled, longest %llu clocks%s%s%s\n", s_bind[i].name,
                s_bind[i].c, s_bind[i].across, s_bind[i].compiled, s_bind[i].max, s_bind[i].over ? " PAST ITS BOUND" : "",
                s_bind[i].abandoned ? " (some left to the ROM at a call)" : "", s_bind[i].unknown_push ? " UNKNOWN PUSH" : "");
    for (int i = 0; i < BINDINGS; i++)
        if (s_bind[i].abandoned) fprintf(stderr, "[hle] %s: %llu C runs left to the ROM code at a call\n", s_bind[i].name, s_bind[i].abandoned);
    static const char *const why[6] = { "A width", "X width or emulation", "D", "decimal", "DB", "deadline" };
    for (int i = 0; i < BINDINGS; i++) {
        char line[256]; int n = 0;
        for (int k = 0; k < 6; k++) if (s_bind[i].why[k]) n += snprintf(line + n, sizeof line - n, " %s %llu", why[k], s_bind[i].why[k]);
        if (n) fprintf(stderr, "[hle] %s: declined:%s\n", s_bind[i].name, line);
    }
    fprintf(stderr, "[hle] instructions run as C: %llu\n", (unsigned long long)g_soe_cost_insns);
    fprintf(stderr, "[hle] yields with their frame: %llu called, %llu tail, %llu without; %llu first instructions past a refresh stop\n",
            s_frames_call, s_frames_tail, s_frames_none, s_first_past);
}
#ifdef SOE_RECONSTRUCTED_C
static void entered_from_c(uint32_t pc24, uint16_t s, uint16_t d, uint8_t db);
static const soe_regs_t *running_c(void);     /* the registers of the C that runs, NULL: none */
#endif
static void stats_init(void) {
    if (s_stats >= 0) return;
#ifdef SOE_RECONSTRUCTED_C
    g_soe_cost_entered = entered_from_c;
#endif
    const char *e = getenv("SOE_HLE_STATS"), *m = getenv("SOE_HLE_MUTATE");
    s_stats = e && e[0] == '1';
    for (int i = 0; m && i < BINDINGS; i++) s_bind[i].mutate = !strcmp(m, "1") || !strcmp(m, s_bind[i].name);
    if (s_stats) atexit(print_stats);
}

/* Master clocks of one access at a 24-bit address, beyond the 6 every CPU cycle costs. */
static uint64_t extra(uint32_t addr24) { return cpu_region_speed(addr24 & 0xFFFFFFu) - 6u; }

/* What a path through a routine costs, as bus-exact code charges an instruction: 6 master clocks per CPU cycle, each
 * code fetch at the code's speed, each data access at its address's (extra() is the part above 6). */
typedef struct { uint64_t cycles, fetches, data; } Cost;
static void insn(Cost *c, unsigned cycles, unsigned bytes) { c->cycles += cycles; c->fetches += bytes; }
static void imm16(Cost *c) { insn(c, 3, 3); }                                /* LDA AND ORA EOR BIT CMP # */
static void implied(Cost *c) { insn(c, 2, 1); }
static void branch(Cost *c, bool taken) { insn(c, taken ? 3 : 2, 2); }
static void word_at(Cost *c, uint32_t addr24) { c->data += extra(addr24) + extra(addr24 + 1u); }
/* LDA/STA/... abs,X or abs,Y with 16-bit A and index: the index always costs its cycle. */
static void abs_i16(Cost *c, uint32_t addr24) { insn(c, 6, 3); word_at(c, addr24); }
static void abs16(Cost *c, uint32_t addr24) { insn(c, 5, 3); word_at(c, addr24); }
/* A 16-bit direct page read or write: DL != 0 costs a cycle. */
static void dp16(Cost *c, const CpuState *cpu, uint8_t offset) {
    insn(c, (cpu->D & 0xFF) ? 5 : 4, 2);
    word_at(c, (uint16_t)(cpu->D + offset));
}
static void rtl(Cost *c, const CpuState *cpu) {
    const uint16_t s = cpu->S;
    insn(c, 6, 1);                                                           /* 3 pulls */
    c->data += extra((uint16_t)(s + 1)) + extra((uint16_t)(s + 2)) + extra((uint16_t)(s + 3));
}
static uint64_t master_of(const Cost *c, const CpuState *cpu) {
    const uint64_t fetch = ((g_memsel && (cpu->PB & 0x80)) ? 6u : 8u) - 6u;
    return 6 * c->cycles + c->fetches * fetch + c->data;
}
static void charge(CpuState *cpu, const Cost *c) {
    cpu->cycles += c->cycles;
    if (g_soe_bind_check) { cpu_add_aot_master_cycles(cpu, master_of(c, cpu)); return; }   /* no frame driver there to run the APU up to the clock */
    cpu->master_cycles += master_of(c, cpu);
}
/* The RTL/RTS at the end of the C path: S, the open bus its last read leaves, and when a tail transfer from a
 * frameless-resumed routine reached this helper, the unwind back to the scheduler at the popped return address. */
static RecompReturn leave_rtl(CpuState *cpu) {
    const uint16_t s0 = cpu->S;
    const uint32_t rpc = ((g_ram[(uint16_t)(s0 + 1)] | (uint16_t)g_ram[(uint16_t)(s0 + 2)] << 8) + 1u) & 0xFFFFu;
    const uint8_t rpb = g_ram[(uint16_t)(s0 + 3)];
    cpu->open_bus = rpb;
    cpu->PB = rpb;
    cpu->S = (uint16_t)(s0 + 3);
    if (interp_bridge_return_targets_owner(s0, cpu->S) || (interp_bridge_in_lle_scheduler() && rpc == 0x9821u))
        return interp_bridge_lle_yield_unwind(cpu, (uint32_t)rpb << 16 | rpc);
    return RECOMP_RETURN_NORMAL;
}
static RecompReturn leave_rts(CpuState *cpu) {
    const uint16_t s0 = cpu->S;
    const uint32_t rpc = ((g_ram[(uint16_t)(s0 + 1)] | (uint16_t)g_ram[(uint16_t)(s0 + 2)] << 8) + 1u) & 0xFFFFu;
    cpu->open_bus = g_ram[(uint16_t)(s0 + 2)];
    cpu->S = (uint16_t)(s0 + 2);
    if (interp_bridge_return_targets_owner(s0, cpu->S))
        return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | rpc);
    return RECOMP_RETURN_NORMAL;
}
#ifdef SOE_RECONSTRUCTED_C
/* The generic helper returns RECOMP_RETURN_NORMAL to the host code that called it, which is right only when the frame
 * its RTL/RTS pops is that call's: pushed by a JSL/JSR to this routine (the bytes before the return address), or the
 * entry frame of the compiled routine that jumped here (a JMP/JML tail shares its caller's frame). Anything else (ai_keep_going
 * pops its own JSR frame and jumps to entity_anim_set_walk, whose RTL then returns from ai_wander) is a non-local return:
 * generated code resolves it against the live frames, which needs to know whether the helper was entered by a tail (its
 * framework wrapper drops that), so the ROM's own RTL/RTS takes it instead (leave_by_rom_return). */
/* A bound routine that a C ends in runs as a call from here, on its caller's frame (call_rom): that frame is paired. */
static uint32_t s_tail_s = ~0u;
enum { TAIL_NEST = 24 };
static unsigned s_tail_depth;           /* tails run as C inside one another */
static bool return_paired(const CpuState *cpu, uint16_t s0, bool rtl, uint16_t entry) {
    if (s0 == s_tail_s) return true;
    const uint16_t ret = (uint16_t)(g_ram[(uint16_t)(s0 + 1)] | g_ram[(uint16_t)(s0 + 2)] << 8);   /* the call's last byte */
    const uint32_t bank = rtl ? (uint32_t)g_ram[(uint16_t)(s0 + 3)] << 16 : (uint32_t)cpu->PB << 16;
    const uint32_t op = bank | (uint16_t)(ret - (rtl ? 3 : 2));
    const uint8_t code = soe_bus_rom8(op);
    const uint16_t target = (uint16_t)(soe_bus_rom8((op + 1) & 0xFFFFFFu) | soe_bus_rom8((op + 2) & 0xFFFFFFu) << 8);
    if (rtl ? code == 0x22 && target == entry : (code == 0x20 && target == entry) || code == 0xFC) return true;
    uint16_t es; uint8_t hrv; int tail;   /* the compiled frame right under this helper's wrapper */
    if (g_recomp_stack_top >= 2 && cpu_entry_frame(g_recomp_stack_top - 2, &es, &hrv, &tail)) return es == s0;
    return true;                          /* under the interpreter: leave_rtl's own checks, as before */
}
#endif
static void set_nz16(CpuState *cpu, uint16_t v) {
    cpu->P = (uint8_t)((cpu->P & ~(CPU_P_N | CPU_P_Z)) | (v ? 0 : CPU_P_Z) | (v & 0x8000 ? CPU_P_N : 0));
}

static bool wide_a(const CpuState *cpu) { return !cpu->emulation && !cpu->m_flag; }
/* Direct page in the low WRAM mirror, where soe_bus finds it. */
static bool dp_in_wram(const CpuState *cpu, uint16_t last) { return (uint16_t)(cpu->D + last) < 0x2000 && cpu->D < 0x2000; }
/* A row whose only DB-relative risks are abs,Y on a Y it never changes (bindings.json y_ptr_span, everscript-vscode
 * manifest.mts): with DB in a system bank they are the low WRAM mirror while Y + span stays at or below $2000. */
static bool y_pointer_low(const CpuState *cpu, uint16_t span) {
    return span && !(cpu->DB & 0x40) && !cpu->x_flag && (uint32_t)cpu->Y + span <= 0x2000u;
}
static bool db_in_wram(const CpuState *cpu) { return cpu->DB == 0x7E || !(cpu->DB & 0x40); }

/* The C may run when the routine ends before the slice's deadline (0: none), or runs past DRAM refresh stops only:
 * the frame driver charges a refresh after the slice from the points it crossed, so a WRAM-only stretch cannot tell.
 * A C that does I/O or calls ROM code pays the refreshes crossed so far first (io_begin, call_rom), so the access or
 * the callee starts on the absolute clock the asm's has (a DMA aligns to it). The run must still end before the next
 * stop that is not a refresh, with no IRQ to take: the driver takes IRQs between slices, so the original could be
 * interrupted at the refresh stop. */
static bool fits(const CpuState *cpu, uint64_t master, int which) {
    if (interp_bridge_lle_master_deadline_reached(cpu)) return false;
    /* the refreshes the run may cross are charged only after it (40 clocks a line of 1,364): count them in, or a long run
     * (companion_waypoint_raycast_probe, 145k clocks, ~4,000 of refreshes) ends past the deadline it was checked against */
    const uint64_t deadline = soe_frame_driver_deadline(), end = cpu->master_cycles + master + 40u * (master / 1324u + 1u);
    if ((deadline || g_soe_bind_check == 2) && end >= soe_frame_driver_hdma_stop()) return false;
    if (!deadline || end < deadline) return true;
    static int never_across = -1;   /* SOE_HLE_NO_ACROSS=1: no row crosses a refresh stop (diagnosing) */
    if (never_across < 0) never_across = getenv("SOE_HLE_NO_ACROSS") && getenv("SOE_HLE_NO_ACROSS")[0] == '1';
    if (never_across) return false;
    if (end < soe_frame_driver_hard_deadline() && !soe_frame_driver_irq_possible()) { s_bind[which].across++; return true; }
    return false;
}

/* The next step of a long routine: past refresh stops as `fits`, whose first check it has passed once already. */
static bool fits_more(uint64_t master) {
    const uint64_t end = g_cpu.master_cycles + master;
    return soe_frame_driver_deadline() == 0 || (end < soe_frame_driver_hard_deadline() && end < soe_frame_driver_hdma_stop() && !soe_frame_driver_irq_possible());
}

/* The ROM bytes, compiled: `first` runs the routine's first instruction, then the scheduler goes on at `body`, the
 * compiled root behind it, between the same two instructions as any compiled code. A deadline already reached at
 * the entry stops there first. `first` is NULL when the widths or the operand's place are not the ones it handles:
 * the interpreter then runs from the entry, as it does outside the scheduler (a nested run). */
/*
 * The frame a helper's yield leaves behind (docs/research/bound-c-on-main.md). A yield unwinds every compiled frame,
 * and snesrecomp's compiled resume re-enters them from the entry frames on its recomp stack (aot_resume_walk). A generated
 * hle stub clears its own slot's entry frame (cpu_take_tailcall_return_context(NULL, NULL)), so a yield from a helper
 * ended that walk at once: the routine's caller and every frame above it ran interpreted until the next slice. Before
 * a yield the helper gives its slot back the frame a generated prologue records, where the machine proves which one:
 *  - a routine entry called by JSL (JSR): the call's return frame at entry_s + 1 points behind a JSL (JSR) to this
 *    routine, and the caller said so (host_return_valid 3 or 2); entry S is the S at the routine's entry;
 *  - a point inside a routine (`inside`), reached by a compiled tail transfer: the frame below the stub is the
 *    routine's own and the tail context the stub swallowed is that frame's, so the slot becomes a tail frame of it.
 * Otherwise the slot stays empty, as before. Which tier runs an instruction does not change the run.
 */
extern const char *g_recomp_stack[];   /* common_cpu_infra.c: the recomp stack's names */
static int rom_byte(uint8_t bank, uint16_t addr) {
    if (!(bank & 0x40) && !(addr & 0x8000)) return -1;
    if ((bank & 0x3F) >= 0x30) return -1;
    return g_rom[(uint32_t)(bank & 0x3F) << 16 | addr];
}
/* The return frame at entry_s + 1 is the one a JSL (JSR) to this routine left, and the caller said so. */
static bool called_here(const CpuState *cpu, uint16_t entry_s, uint32_t entry24) {
    const uint8_t hrv = cpu->host_return_valid;
    const uint16_t ret = (uint16_t)(g_ram[(uint16_t)(entry_s + 1)] | g_ram[(uint16_t)(entry_s + 2)] << 8);
    const int lo = (int)(entry24 & 0xFF), hi = (int)((entry24 >> 8) & 0xFF);
    if (hrv == 3) {
        const uint8_t rb = g_ram[(uint16_t)(entry_s + 3)];
        const uint16_t site = (uint16_t)(ret - 3);
        const int bank = rom_byte(rb, (uint16_t)(site + 3));
        return rom_byte(rb, site) == 0x22 && rom_byte(rb, (uint16_t)(site + 1)) == lo
            && rom_byte(rb, (uint16_t)(site + 2)) == hi && bank >= 0 && (bank & 0x3F) == (int)((entry24 >> 16) & 0x3F);
    }
    if (hrv == 2) {
        const uint8_t pb = (uint8_t)(entry24 >> 16);
        const uint16_t site = (uint16_t)(ret - 2);
        return rom_byte(pb, site) == 0x20 && rom_byte(pb, (uint16_t)(site + 1)) == lo && rom_byte(pb, (uint16_t)(site + 2)) == hi;
    }
    return false;
}
/* SOE_HLE_FRAMES=0 turns own_frame off (the A/B lever); SOE_HLE_STATS=1 counts what it did. */
static int s_frames_on = -1;
static void own_frame(const CpuState *cpu, uint16_t entry_s, uint32_t entry24, bool inside) {
    if (s_frames_on < 0) { const char *e = getenv("SOE_HLE_FRAMES"); s_frames_on = !(e && e[0] == '0'); }
    if (!s_frames_on || g_recomp_stack_top < 1) return;
    const int top = g_recomp_stack_top;
    const char *name = g_recomp_stack[top - 1];
    if (!inside && called_here(cpu, entry_s, entry24)) {
        RecompStackPopYield();
        RecompStackPush(name);                       /* a valid slot: S now, the caller's host_return_valid */
        g_cpu_entry_s[g_recomp_stack_top - 1] = entry_s;
        s_frames_call++;
        return;
    }
    /* A tail transfer: the frame below the stub is the one that transferred (its own tail context, which the stub
     * swallowed, still names it). A frame that was itself tail-entered could match a stale context: not taken. */
    uint16_t e; uint8_t h; int t;
    CpuTailcallContextSave tc;
    cpu_tailcall_context_save(&tc);
    if (top < 2 || !cpu_entry_frame(top - 2, &e, &h, &t) || (h != 2 && h != 3) || (!inside && t)
        || tc.valid || tc.entry_s != e || tc.hrv != h) {
        s_frames_none++;
        return;
    }
    RecompStackPopYield();
    RecompStackPush(name);
    cpu_tailcall_inherit_return_context(e, h);
    uint16_t e2; uint8_t h2;
    cpu_take_tailcall_return_context(&e2, &h2);      /* the slot becomes a tail frame of the one below */
    g_cpu_entry_s[g_recomp_stack_top - 1] = e;
    s_frames_tail++;
}
static RecompReturn yield_in_frame(CpuState *cpu, uint32_t pc24, uint16_t entry_s, uint32_t entry24, bool inside) {
#ifdef SOE_INTERPRETER_ONLY
    /* No generated code (src/no_generated_code.c): no compiled frame to keep. The interpreter goes on at pc24; at the entry
     * itself it would find this helper in the resume table again, for ever, so the entry is handed back: it runs that
     * one instruction. */
    (void)inside;
    if (pc24 == entry24) return interp_tier_dispatch_tail(cpu, entry24, entry24, entry_s, 0);
    return interp_bridge_lle_yield_unwind(cpu, pc24);
#endif
    own_frame(cpu, entry_s, entry24, inside);
    return interp_bridge_lle_yield_unwind(cpu, pc24);
}
/* The hle points inside a routine: the loop heads, the JSLs of per_frame_field_tick, the spawner's spawn step. */
static bool inside_routine(int which) {
    return which == SPARE || which == WAIT || which == FREE_BEGIN || which == FREE_END || which == SPAWN_STEP;
}
/* An upper bound on any `first` instruction here, in master clocks. SOE_HLE_FIRST_ACROSS=0 turns its use off. */
#define FIRST_BOUND 120u
static int s_first_across = -1;
static bool first_across(void) {
    if (s_first_across < 0) { const char *e = getenv("SOE_HLE_FIRST_ACROSS"); s_first_across = !(e && e[0] == '0'); }
    return s_first_across;
}

static RecompReturn run_rom_bytes_frame(CpuState *cpu, int which, uint16_t entry16, uint16_t body16, void (*first)(CpuState *), int frame) {
    const uint32_t bank = (uint32_t)cpu->PB << 16, entry = bank | entry16;
    const uint16_t entry_s = cpu->S;
    s_bind[which].compiled++;
    if (!interp_bridge_in_lle_scheduler()) return interp_tier_run_call_frame(cpu, entry, entry, frame, &g_soe_bind_check_back);
    /* A deadline reached at the entry stops there, unless only DRAM refresh stops lie behind it and the first
     * instruction ends before the next stop that is not one, with no IRQ to take: the first instruction touches only
     * registers and WRAM, so as for the C path (fits()) it cannot tell. Then the yield lands at `body`, which has a
     * compiled resume case; the entry, an hle point, has none, and the interpreter would run on from it. An HDMA halt must
     * not fall into it either: only the interpreter places one between an instruction's bus cycles. */
    if (!first || cpu->master_cycles + FIRST_BOUND >= soe_frame_driver_hdma_stop()
        || (interp_bridge_lle_master_deadline_reached(cpu) && !(first_across() && fits_more(FIRST_BOUND))))
        return yield_in_frame(cpu, entry, entry_s, entry, inside_routine(which));
    if (interp_bridge_lle_master_deadline_reached(cpu)) s_first_past++;
    cpu_aot_insn_begin(cpu, entry16);
    cpu_mirrors_to_p(cpu);
    first(cpu);
    cpu_p_to_mirrors(cpu);
    return yield_in_frame(cpu, bank | body16, entry_s, entry, inside_routine(which));
}
static RecompReturn run_rom_bytes(CpuState *cpu, int which, uint16_t entry16, uint16_t body16, void (*first)(CpuState *)) {
    return run_rom_bytes_frame(cpu, which, entry16, body16, first, 3);
}

/* Registers the C sees and hands back (A, X, Y and P), then the RTL: its result is the helper's (an unwind when a
 * tail transfer from a frameless-resumed routine reached the helper, leave_rtl). */
#ifdef SOE_RECONSTRUCTED_C
static RecompReturn run_c(CpuState *cpu, int which, void (*bind)(soe_regs), const Cost *c) {
    soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
    bind(&r);
    cpu->A = s_bind[which].mutate ? (uint16_t)(r.a ^ 1) : r.a;
    cpu->X = r.x;
    cpu->Y = r.y;
    cpu->P = r.p;
    cpu_p_to_mirrors(cpu);
    const RecompReturn ret = leave_rtl(cpu);
    charge(cpu, c);
    s_bind[which].c++;
    return ret;
}
/* run_c with the marks' cost held against the one worked out by hand: they must agree on every call. */
static RecompReturn run_checked(CpuState *cpu, int which, void (*bind)(soe_regs), const Cost *c, uint32_t entry) {
    SoeCostTrace t;
    soe_cost_begin(entry, cpu->D, cpu->DB, wide_a(cpu), !cpu->x_flag, cpu->S);
    const RecompReturn ret = run_c(cpu, which, bind, c);
    soe_cost_end(&t);
    if (t.cycles != c->cycles || t.fetches != c->fetches || t.data != c->data) {
        fprintf(stderr, "soe_cost: %s %llu/%llu/%llu, by hand %llu/%llu/%llu\n", s_bind[which].name, (unsigned long long)t.cycles,
                (unsigned long long)t.fetches, (unsigned long long)t.data, (unsigned long long)c->cycles,
                (unsigned long long)c->fetches, (unsigned long long)c->data);
        abort();
    }
    return ret;
}
static uint16_t dp_word(const CpuState *cpu, uint8_t offset) {
    const uint16_t a = (uint16_t)(cpu->D + offset);
    return (uint16_t)(g_ram[a] | g_ram[a + 1] << 8);
}
#endif

/* $80:859B, first instruction: LDA $0139. */
static void rng_first(CpuState *cpu) {
    const uint32_t a = (uint32_t)cpu->DB << 16 | 0x0139;
    Cost c = { 0 };
    insn(&c, 5, 3); word_at(&c, a);
    cpu->A = (uint16_t)(g_ram[0x0139] | g_ram[0x013A] << 8);
    set_nz16(cpu, cpu->A);
    cpu->open_bus = g_ram[0x013A];
    charge(cpu, &c);
}

/*
 * $80:859B random_number_generator (RTL; everscript-vscode knowledge/rom/80859b.md). Four times: LDA abs, ROL A,
 * BCC over an INC abs, ADC abs, STA abs; then RTL. The branches depend only on bit 15 of each rotated word, which
 * follow from the state at entry, so the path is known before the C runs.
 */
RecompReturn HleRandomNumberGenerator(CpuState *cpu) {
    stats_init();
    SoeCombatRngOnRandom(cpu);   /* reads who asks for the roll (src/soe_combat_rng.c); nothing while that mod is off */
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint32_t db = (uint32_t)cpu->DB << 16;
    if (wide_a(cpu) && !(cpu->P & CPU_P_D) && db_in_wram(cpu)) {
        static const uint16_t rot[4] = { 0x0139, 0x0137, 0x0135, 0x0133 };   /* each step: rotate, bump, add, store */
        static const uint16_t bump[4] = { 0x0137, 0x0135, 0x0133, 0x0139 };
        static const uint16_t add[4] = { 0x0135, 0x0133, 0x0137, 0x0139 };
        Cost c = { 0 };
        uint16_t bumped[4] = { 0 };   /* +1 a word got from an earlier step's INC, before it is rotated */
        for (int i = 0; i < 4; i++) {
            const uint16_t w = (uint16_t)(g_ram[rot[i]] | g_ram[rot[i] + 1] << 8);
            const bool carry = ((uint16_t)(w + bumped[i]) & 0x8000) != 0;
            insn(&c, 5, 3); word_at(&c, db | rot[i]);                                    /* LDA abs */
            implied(&c);                                                                 /* ROL A */
            branch(&c, !carry);                                                          /* BCC */
            if (carry) {                                                                 /* INC abs: read, write */
                insn(&c, 8, 3); word_at(&c, db | bump[i]); word_at(&c, db | bump[i]);
                for (int j = i + 1; j < 4; j++) if (rot[j] == bump[i]) bumped[j]++;
            }
            insn(&c, 5, 3); word_at(&c, db | add[i]);                                    /* ADC abs */
            insn(&c, 5, 3); word_at(&c, db | rot[i]);                                    /* STA abs */
        }
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), RNG)) {
            const RecompReturn ret = run_checked(cpu, RNG, random_number_generator_bind, &c, (uint32_t)cpu->PB << 16 | 0x859B);
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, RNG, 0x859B, 0x859E, wide_a(cpu) && db_in_wram(cpu) ? rng_first : NULL);
}

/* $8F:A914, first instruction: BIT #$2040 (immediate: Z only). */
static void plane_first(CpuState *cpu) {
    Cost c = { 0 };
    imm16(&c);
    cpu->P = (uint8_t)((cpu->P & ~CPU_P_Z) | (cpu->A & 0x2040 ? 0 : CPU_P_Z));
    cpu->open_bus = 0x20;
    charge(cpu, &c);
}

/*
 * $8F:A914 update_entity_plane (RTL; knowledge/rom/8fa914.md). The path follows from A alone: BIT #$2040, BNE;
 * then AND, STA $44 or BIT #$0040, BNE and AND, ORA, STA $44 or LDA #$0040, TRB $44.
 */
RecompReturn HleUpdateEntityPlane(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (wide_a(cpu) && dp_in_wram(cpu, 0x45)) {
        Cost c = { 0 };
        const uint16_t a = cpu->A;
        imm16(&c);                                                                       /* BIT #$2040 */
        branch(&c, a & 0x2040);
        if (!(a & 0x2040)) {
            imm16(&c); dp16(&c, cpu, 0x44);                                              /* AND, STA $44 */
        } else {
            imm16(&c);                                                                   /* BIT #$0040 */
            branch(&c, a & 0x0040);
            if (!(a & 0x0040)) {
                imm16(&c); imm16(&c); dp16(&c, cpu, 0x44);                               /* AND, ORA, STA $44 */
            } else {
                imm16(&c);                                                               /* LDA #$0040 */
                dp16(&c, cpu, 0x44); word_at(&c, (uint16_t)(cpu->D + 0x44)); insn(&c, 3, 0);   /* TRB $44: read, write */
            }
        }
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), PLANE)) {
            const RecompReturn ret = run_checked(cpu, PLANE, update_entity_plane_bind, &c, 0x8FA914);
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, PLANE, 0xA914, 0xA917, wide_a(cpu) ? plane_first : NULL);
}

/* $90:9DE8, first instruction: LDA $50. */
static void tile_first(CpuState *cpu) {
    const uint16_t a = (uint16_t)(cpu->D + 0x50);
    Cost c = { 0 };
    dp16(&c, cpu, 0x50);
    cpu->A = (uint16_t)(g_ram[a & 0x1FFF] | g_ram[(a + 1) & 0x1FFF] << 8);
    set_nz16(cpu, cpu->A);
    cpu->open_bus = (uint8_t)(cpu->A >> 8);
    charge(cpu, &c);
}

#ifdef SOE_RECONSTRUCTED_C
/* $90:9E2F and $90:9E3A on: the geometry of the word, ending in the routine's RTL. */
static void tile_table(Cost *c, uint16_t word) {
    imm16(c); implied(c); implied(c);                                                    /* AND, ASL A, TAX */
    insn(c, 6, 4); word_at(c, 0x909E73u + (uint32_t)((word & 0x000F) << 1));             /* LDA long,X */
}
static void tile_geometry(Cost *c, const CpuState *cpu, uint16_t word) {
    dp16(c, cpu, 0x50); imm16(c);                                                        /* LDA $50, BIT #$2000 */
    branch(c, word & 0x2000);
    if (word & 0x2000) tile_table(c, word);
    else imm16(c);                                                                       /* AND #$000F */
}
/* The path from $90:9DE8 to its RTL, instruction by instruction; the branches follow from DP $44, $4C, $50. */
static void tile_path(Cost *c, const CpuState *cpu) {
    const uint16_t word = dp_word(cpu, 0x50), plane = dp_word(cpu, 0x44), actor = dp_word(cpu, 0x4C);
    uint16_t a = word;
    bool solid = false;
    dp16(c, cpu, 0x50); imm16(c);                                                        /* LDA $50, BIT #$0100 */
    branch(c, !(word & 0x0100));
    if (word & 0x0100) {
        bool gate = true;
        a ^= 0x0300; imm16(c); imm16(c);                                                 /* EOR, BIT */
        branch(c, !(a & 0x0F00));
        if (!(a & 0x0F00)) {                                                             /* $9E19 */
            dp16(c, cpu, 0x4C); imm16(c);
            solid = actor < 0x4E89;
            branch(c, solid);
        } else {
            a ^= 0x0600; imm16(c); imm16(c);
            branch(c, !(a & 0x0F00));
            if (!(a & 0x0F00)) {                                                         /* $9E10 */
                dp16(c, cpu, 0x4C); imm16(c);
                solid = actor == 0x4F37;
                branch(c, solid);
                if (!solid) branch(c, true);                                             /* BRA $9E20 */
            } else {
                a ^= 0x0200; imm16(c); imm16(c);
                gate = !(a & 0x0F00);
                branch(c, !gate);                                                        /* BNE $9E22 */
                if (gate) {
                    dp16(c, cpu, 0x4C); imm16(c);
                    solid = actor >= 0x4E89;
                    branch(c, solid);
                    if (!solid) branch(c, true);                                         /* BRA $9E20 */
                }
            }
        }
        if (solid) { imm16(c); return; }                                                 /* $9E64 LDA #$000F */
        if (gate) { dp16(c, cpu, 0x50); a = word; }                                      /* $9E20 LDA $50 */
    }
    imm16(c);                                                                            /* $9E22 BIT #$0040 */
    branch(c, a & 0x0040);
    if (a & 0x0040) {                                                                    /* $9E44 EOR $44, AND */
        const bool differ = ((a ^ plane) & 0x0030) != 0;
        dp16(c, cpu, 0x44); imm16(c);
        branch(c, differ);
        if (differ) implied(c);                                                          /* $9E51 TDC */
        else { dp16(c, cpu, 0x50); imm16(c); }                                           /* LDA $50, AND */
        return;
    }
    const uint16_t d = (uint16_t)(a - plane) & 0x0030;
    implied(c); dp16(c, cpu, 0x44); imm16(c);                                            /* SEC, SBC $44, AND */
    branch(c, d);
    if (!d) { tile_geometry(c, cpu, word); return; }
    imm16(c);                                                                            /* $9E53 BIT #$0020 */
    branch(c, !(d & 0x0020));
    if (!(d & 0x0020)) {                                                                 /* $9E68 */
        dp16(c, cpu, 0x50); imm16(c);                                                    /* LDA $50, BIT #$2000 */
        branch(c, word & 0x2000);
        if (word & 0x2000) tile_table(c, word);
        else imm16(c);                                                                   /* LDA #$000F */
        return;
    }
    imm16(c);                                                                            /* BIT #$0010 */
    branch(c, !(d & 0x0010));
    if (d & 0x0010) {
        dp16(c, cpu, 0x44); imm16(c);                                                    /* LDA $44, BIT #$0040 */
        branch(c, plane & 0x0040);
        if (plane & 0x0040) { tile_geometry(c, cpu, word); return; }
    }
    imm16(c);                                                                            /* $9E64 LDA #$000F */
}
#endif

/* $90:9DE8 eval_tile_collision (RTL; knowledge/rom/909de8.md). */
RecompReturn HleEvalTileCollision(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (wide_a(cpu) && !cpu->x_flag && !(cpu->P & CPU_P_D) && dp_in_wram(cpu, 0x51)) {
        Cost c = { 0 };
        tile_path(&c, cpu);
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), TILE)) {
            const RecompReturn ret = run_checked(cpu, TILE, eval_tile_collision_bind, &c, 0x909DE8);
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, TILE, 0x9DE8, 0x9DEA, wide_a(cpu) && dp_in_wram(cpu, 0x51) ? tile_first : NULL);
}

/* $80:9685, first instruction: PHB. */
static void pool_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 3, 1); c.data += extra(cpu->S);
    g_ram[cpu->S] = cpu->DB;
    cpu->S = (uint16_t)(cpu->S - 1);
    cpu->open_bus = cpu->DB;
    charge(cpu, &c);
}

/*
 * $80:9685 init_entity_pool (RTL; knowledge/routines/init_entity_pool.md). One path: 16 passes of a fixed loop. The stack
 * bytes PHB and PEA leave below S are the asm's, not the C's: WRAM must hold them as the ROM leaves them.
 */
RecompReturn HleInitEntityPool(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (wide_a(cpu) && !cpu->x_flag && !(cpu->P & CPU_P_D) && cpu->S < 0x2000 && cpu->S > 2) {
        const uint32_t pool = 0x7E0000u | 0x50A7;
        const uint16_t s = cpu->S;
        Cost c = { 0 };
        insn(&c, 3, 1); c.data += extra(s);                                              /* PHB */
        insn(&c, 5, 3); c.data += extra((uint16_t)(s - 1)) + extra((uint16_t)(s - 2));   /* PEA #$7E7E */
        insn(&c, 4, 1); c.data += extra((uint16_t)(s - 2));                              /* PLB */
        insn(&c, 4, 1); c.data += extra((uint16_t)(s - 1));                              /* PLB */
        imm16(&c); imm16(&c); abs_i16(&c, pool);                                         /* LDX, LDA, STA $0004,x */
        implied(&c); imm16(&c);                                                          /* CLC, LDA */
        for (int pass = 0; pass < 16; pass++) {
            implied(&c); abs_i16(&c, pool);                                              /* TAY, STA $0002,x */
            implied(&c); abs_i16(&c, pool); abs_i16(&c, pool);                           /* TXA, STA $0006,x, STA $0000,y */
            imm16(&c); abs_i16(&c, pool);                                                /* LDA, STA $0004,y */
            implied(&c); implied(&c); imm16(&c); imm16(&c);                              /* TYX, TYA, ADC, CMP */
            branch(&c, pass < 15);                                                       /* BNE */
        }
        imm16(&c); abs16(&c, pool);                                                      /* LDA, STA $1276 */
        insn(&c, 4, 1); c.data += extra(s);                                              /* PLB */
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), POOL)) {
            g_ram[s] = cpu->DB; g_ram[(uint16_t)(s - 1)] = 0x7E; g_ram[(uint16_t)(s - 2)] = 0x7E;
            const RecompReturn ret = run_checked(cpu, POOL, init_entity_pool_bind, &c, (uint32_t)cpu->PB << 16 | 0x9685);
            if (s_bind[POOL].mutate) g_ram[0x50AF + 2] ^= 8;                             /* A is dead here: corrupt a link */
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, POOL, 0x9685, 0x9686, cpu->S < 0x2000 ? pool_first : NULL);
}

/* $8F:C773, first instruction: LDA $0010,y. */
static void depth_first(CpuState *cpu) {
    const uint16_t a = (uint16_t)(cpu->Y + 0x0010);
    Cost c = { 0 };
    abs_i16(&c, 0x7E0000u | a);
    cpu->A = (uint16_t)(g_ram[a] | g_ram[a + 1] << 8);
    set_nz16(cpu, cpu->A);
    cpu->open_bus = (uint8_t)(cpu->A >> 8);
    charge(cpu, &c);
}

#ifdef SOE_RECONSTRUCTED_C
/* The path of $8F:C773: every branch follows from the record, DP and two words of WRAM, read before the C runs. */
static void depth_path(Cost *c, const CpuState *cpu) {
    const uint16_t y = cpu->Y, d = cpu->D;
    const uint32_t bank = 0x7E0000u;
    #define REC(o) ((uint16_t)(g_ram[(uint16_t)(y + (o))] | g_ram[(uint16_t)(y + (o)) + 1] << 8))
    #define REC_AT(o) (bank | (uint16_t)(y + (o)))
    enum { CC30, ATTR };
    int to = -1;
    abs_i16(c, REC_AT(0x10)); imm16(c);                                                  /* LDA, BIT #$0400 */
    branch(c, !(REC(0x10) & 0x0400));
    if (REC(0x10) & 0x0400) {
        const uint16_t v = (uint16_t)(g_ram[0x23C1] | g_ram[0x23C2] << 8);
        abs16(c, bank | 0x23C1);
        branch(c, v);
        if (v) to = CC30;
    }
    if (to < 0) {
        const uint16_t x = REC(0x3C), a = (uint16_t)(x ^ 0x0800);
        abs_i16(c, REC_AT(0x3C)); implied(c); imm16(c); imm16(c);                        /* LDA, TAX, EOR, BIT */
        branch(c, a & 0x0F00);
        if (!(a & 0x0F00)) {                                                             /* TDC, STA $08, STA $0084,y */
            implied(c); dp16(c, cpu, 0x08); abs_i16(c, REC_AT(0x84));
            return;
        }
        const uint16_t mine = a & 0x0030, plane = REC(0x18) & 0x0030;
        imm16(c); dp16(c, cpu, 0x12);                                                    /* AND, STA $12 */
        abs_i16(c, REC_AT(0x18)); imm16(c); dp16(c, cpu, 0x12);                          /* LDA, AND, CMP $12 */
        branch(c, plane == mine);
        if (plane == mine) {
            implied(c); imm16(c);                                                        /* TXA, BIT #$1000 */
            branch(c, x & 0x1000);
            if (x & 0x1000) to = CC30;
            else {
                const bool fc20 = ((x ^ 0x0400) & 0x0F00) == 0;
                imm16(c); imm16(c);                                                      /* EOR, BIT */
                branch(c, fc20);
                imm16(c); branch(c, true);                                               /* LDA, BRA */
                to = ATTR;
            }
        } else {
            const bool negative = ((uint16_t)(plane - mine) & 0x8000) != 0;
            branch(c, negative);
            if (negative) to = CC30;
            else { imm16(c); branch(c, true); to = ATTR; }                               /* LDA, BRA */
        }
    }
    if (to == CC30) imm16(c);                                                            /* $C7C1 LDA #$CC30 */
    dp16(c, cpu, 0x06);                                                                  /* STA $06 */
    abs_i16(c, REC_AT(0x0C));
    branch(c, REC(0x0C));
    if (!REC(0x0C)) imm16(c);                                                            /* ORA #$0200 */
    dp16(c, cpu, 0x06); word_at(c, (uint16_t)(d + 0x06)); insn(c, 3, 0);                 /* TSB $06: read, write */
    abs_i16(c, REC_AT(0x1A)); implied(c); dp16(c, cpu, 0x59); dp16(c, cpu, 0x02);        /* LDA, SEC, SBC $59, STA $02 */
    abs_i16(c, REC_AT(0x1C)); implied(c); dp16(c, cpu, 0x5B); dp16(c, cpu, 0x04);        /* LDA, SEC, SBC $5B, STA $04 */
    uint16_t y_on_screen = (uint16_t)(REC(0x1C) - dp_word(cpu, 0x5B));
    abs_i16(c, REC_AT(0x18)); imm16(c);                                                  /* LDA, AND */
    uint16_t a = REC(0x18) & 0x0030;
    branch(c, a);
    if (!a) {
        const uint16_t mode = (uint16_t)(g_ram[0x241F] | g_ram[0x2420] << 8);
        insn(c, 6, 4); word_at(c, bank | 0x241F); imm16(c);                              /* LDA $7E241F, CMP #2 */
        branch(c, mode != 2);
        if (mode == 2) {
            abs_i16(c, REC_AT(0x1A)); implied(c); abs16(c, bank | 0x010E); dp16(c, cpu, 0x02);
            abs_i16(c, REC_AT(0x1C)); implied(c); abs16(c, bank | 0x0110); implied(c); dp16(c, cpu, 0x04);
            y_on_screen = (uint16_t)(REC(0x1C) - (uint16_t)(g_ram[0x0110] | g_ram[0x0111] << 8) + 1);
        }
        implied(c);                                                                      /* TDC */
        a = d;
    }
    a ^= 0x0030;
    const unsigned shifted = (unsigned)a << 1;                                           /* ASL: the carry goes into ADC */
    const unsigned sum = (shifted & 0xFFFF) + 0x0040 + (shifted >> 16);
    const uint16_t total = (uint16_t)((sum & 0xFFFF) + y_on_screen + (sum >> 16));
    imm16(c); implied(c); imm16(c); dp16(c, cpu, 0x04); imm16(c);                        /* EOR, ASL, ADC, ADC $04, BIT */
    branch(c, total & 0xFE00);
    if (total & 0xFE00) implied(c);                                                      /* TDC */
    else { implied(c); imm16(c); }                                                       /* CLC, ADC #$0080 */
    dp16(c, cpu, 0x08); abs_i16(c, REC_AT(0x84));                                        /* STA $08, STA $0084,y */
    #undef REC
    #undef REC_AT
}
#endif

/* $8F:C773 entity_sprite_depth (RTL; knowledge/routines/entity_sprite_depth.md). Records live in bank $7E. */
RecompReturn HleEntitySpriteDepth(CpuState *cpu) {
    stats_init();
    const bool in_bank = cpu->DB == 0x7E && (uint32_t)cpu->Y + 0x90 < 0x10000u;
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (wide_a(cpu) && !cpu->x_flag && !(cpu->P & CPU_P_D) && in_bank && dp_in_wram(cpu, 0x5C)) {
        Cost c = { 0 };
        depth_path(&c, cpu);
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), DEPTH)) {
            const RecompReturn ret = run_checked(cpu, DEPTH, entity_sprite_depth_bind, &c, 0x8FC773);
            if (s_bind[DEPTH].mutate) g_ram[(uint16_t)(cpu->Y + 0x84)] ^= 1;             /* A is dead here: corrupt the depth */
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, DEPTH, 0xC773, 0xC776, wide_a(cpu) && !cpu->x_flag && in_bank ? depth_first : NULL);
}

/* $8F:9F05, first instruction: SEP #$30. */
static void ray_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 3, 2);
    cpu->P |= CPU_P_M | CPU_P_X;
    cpu->X &= 0xFF;
    cpu->Y &= 0xFF;
    cpu->open_bus = 0x30;
    charge(cpu, &c);
}

#ifdef SOE_RECONSTRUCTED_C
/* Far more than any one step's clocks: a step fits when this does. */
#define RAY_STEP_BOUND 6000u
/* The same for a pass of field_spare_time_loop and a task's head, about 1,100 at their longest. */
#define SPARE_PASS_BOUND 1500u
/* And for a pass of wait_for_nmi, about 80. */
#define WAIT_PASS_BOUND 200u

static void charge_trace(CpuState *cpu) {
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    soe_frame_driver_settle_refresh();
}
static void take_regs(CpuState *cpu, const soe_regs_t *r) {
    cpu->A = r->a; cpu->X = r->x; cpu->Y = r->y; cpu->P = r->p;
    cpu_p_to_mirrors(cpu);
}
#endif

/*
 * $8F:9F05 companion_metatile_raycast_line_stepper (RTS; knowledge/routines). A walk can outlast a slice, so its C runs a step
 * at a time and each step is charged by its marks. Everything a step carries over is in WRAM or on the stack, kept here as
 * the asm keeps it, so at $9F43 the compiled ROM code can take over between two instructions when the next step might not fit.
 */
RecompReturn HleRaycast(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s0 = cpu->S;
    if (interp_bridge_in_lle_scheduler() && !(cpu->P & CPU_P_D) && dp_in_wram(cpu, 0x6B) && db_in_wram(cpu)
        && (g_ram[(uint16_t)(cpu->D + 0x58)] & 0xFE) == 0x7E && s0 > 16 && s0 < 0x1FF0
        && fits(cpu, RAY_STEP_BOUND, RAY)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        RaycastLoop l;
        SoeCostTrace t;
        const bool m16 = wide_a(cpu), x16 = !cpu->x_flag;
        soe_cost_begin(0x8F9F05, cpu->D, cpu->DB, m16, x16, s0);
        bool go = raycast_start(&r, &l);
        if (go) {
            g_ram[s0] = (uint8_t)(l.direction >> 8); g_ram[(uint16_t)(s0 - 1)] = (uint8_t)l.direction;   /* PHX, PHY */
            g_ram[(uint16_t)(s0 - 2)] = (uint8_t)(l.steps >> 8); g_ram[(uint16_t)(s0 - 3)] = (uint8_t)l.steps;
            soe_at(0x9F43);
            charge_trace(cpu);
            cpu->S = (uint16_t)(s0 - 4);
            while (go) {
                if (!fits_more(RAY_STEP_BOUND) || (l.direction & 1) || l.direction > 0xE) {
                    take_regs(cpu, &r);
                    s_bind[RAY].compiled++;
                    return interp_bridge_lle_yield_unwind(cpu, 0x8F9F43);
                }
                go = raycast_step(&r, &l);
                if (go) {
                    g_ram[(uint16_t)(s0 - 3)] = (uint8_t)l.steps; g_ram[(uint16_t)(s0 - 2)] = (uint8_t)(l.steps >> 8);   /* PHA */
                    charge_trace(cpu);
                }
            }
        }
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        cpu->S = s0;
        const RecompReturn ret = leave_rts(cpu);
        charge(cpu, &c);
        if (s_bind[RAY].mutate) g_ram[(uint16_t)(cpu->D + 0x66)] ^= 1;
        s_bind[RAY].c++;
        return ret;
    }
#endif
    return run_rom_bytes(cpu, RAY, 0x9F05, 0x9F07, ray_first);
}

/* $8F:9821, first instruction: LDA $0100. */
static void spare_first(CpuState *cpu) {
    const uint32_t a = (uint32_t)cpu->DB << 16 | 0x0100;
    Cost c = { 0 };
    insn(&c, 5, 3); word_at(&c, a);
    cpu->A = (uint16_t)(g_ram[0x0100] | g_ram[0x0101] << 8);
    set_nz16(cpu, cpu->A);
    cpu->open_bus = g_ram[0x0101];
    charge(cpu, &c);
}

/*
 * $8F:9821, the head of field_spare_time_loop (knowledge/routines). Nothing but the NMI ends the loop, and the NMI comes
 * between slices, so a pass in C cannot see the frame counter move: the C runs passes while one fits before the next stop, and
 * the compiled ROM code from $9824 runs the passes around the NMI and sees the new frame. The head of a task is C too; the rest
 * of a task goes on in compiled code inside the routine (an entry has no resume case), and its return to $9821 comes back here.
 */
RecompReturn HleSpareTime(CpuState *cpu) {
    stats_init();
    soe_frame_driver_free_time(false);
    if (!interp_bridge_in_lle_scheduler()) {
        fprintf(stderr, "soe_bindings: field_spare_time_loop outside the scheduler\n");
        abort();
    }
    const bool plain = wide_a(cpu) && !cpu->x_flag && cpu->DB == 0x7E;
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s = cpu->S;
    const uint16_t frame = (uint16_t)(g_ram[(uint16_t)(s + 1)] | g_ram[(uint16_t)(s + 2)] << 8);
    if (plain && !(cpu->P & CPU_P_D) && dp_in_wram(cpu, 0x4F) && s > 16 && s < 0x1FF0
        && frame == (uint16_t)(g_ram[0x0100] | g_ram[0x0101] << 8)
        && soe_frame_driver_deadline() && fits(cpu, SPARE_PASS_BOUND, SPARE)) {
        const uint32_t bank = (uint32_t)cpu->PB << 16;
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        soe_cost_begin(bank | 0x9821, cpu->D, cpu->DB, true, true, s);
        soe_at(0x9821);
        for (;;) {
            const uint16_t next = field_spare_time_pass(&r, frame);
            charge_trace(cpu);
            s_bind[SPARE].c++;
            if (next == SPARE_NEW_FRAME) {
                fprintf(stderr, "soe_bindings: the frame counter moved inside a C pass\n");
                abort();
            }
            if (next != SPARE_NEXT) {
                g_ram[s] = cpu->PB;                                                      /* PHK, PEA $9820 */
                g_ram[(uint16_t)(s - 1)] = 0x98;
                g_ram[(uint16_t)(s - 2)] = 0x20;
                const uint16_t rest = field_spare_time_task(&r, next);
                charge_trace(cpu);
                if (rest != SPARE_NEXT) {
                    cpu->S = (uint16_t)(s - 3);
                    take_regs(cpu, &r);
                    if (s_bind[SPARE].mutate) g_ram[0x3BC5] ^= 2;                        /* the next task */
                    return interp_bridge_lle_yield_unwind(cpu, bank | rest);
                }
            }
            if (!soe_frame_driver_deadline() || !fits_more(SPARE_PASS_BOUND)) break;
        }
        take_regs(cpu, &r);
    }
#endif
    return run_rom_bytes(cpu, SPARE, 0x9821, 0x9824, plain ? spare_first : NULL);
}

/* $80:858F, first instruction: CMP $0100. */
static void wait_first(CpuState *cpu) {
    const uint32_t a = (uint32_t)cpu->DB << 16 | 0x0100;
    const uint16_t m = (uint16_t)(g_ram[0x0100] | g_ram[0x0101] << 8), d = (uint16_t)(cpu->A - m);
    Cost c = { 0 };
    insn(&c, 5, 3); word_at(&c, a);
    set_nz16(cpu, d);
    cpu->P = (uint8_t)((cpu->P & ~CPU_P_C) | (cpu->A >= m ? CPU_P_C : 0));
    cpu->open_bus = g_ram[0x0101];
    charge(cpu, &c);
}

/*
 * $80:858F, the spin of wait_for_nmi (knowledge/routines). As in HleSpareTime the NMI comes between slices: the C spins while a
 * pass fits before the next stop, and the compiled ROM code from $8592 runs the last passes and sees the counter move.
 */
RecompReturn HleWaitForNmi(CpuState *cpu) {
    stats_init();
    soe_frame_driver_free_time(false);
    if (!interp_bridge_in_lle_scheduler()) {
        fprintf(stderr, "soe_bindings: wait_for_nmi outside the scheduler\n");
        abort();
    }
    const bool plain = wide_a(cpu) && db_in_wram(cpu);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && cpu->A == (uint16_t)(g_ram[0x0100] | g_ram[0x0101] << 8) && soe_frame_driver_deadline()
        && fits(cpu, WAIT_PASS_BOUND, WAIT)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0x858F, cpu->D, cpu->DB, true, !cpu->x_flag, cpu->S);
        soe_at(0x858F);
        do {
            if (!wait_for_nmi_pass(&r)) {
                fprintf(stderr, "soe_bindings: the frame counter moved inside a C pass\n");
                abort();
            }
            charge_trace(cpu);
            s_bind[WAIT].c++;
        } while (soe_frame_driver_deadline() && fits_more(WAIT_PASS_BOUND));
        take_regs(cpu, &r);
        if (s_bind[WAIT].mutate) cpu->master_cycles += 6;                                /* a late NMI */
    }
#endif
    return run_rom_bytes(cpu, WAIT, 0x858F, 0x8592, plain ? wait_first : NULL);
}

/* $80:8650, first instruction: SEP #$20. */
static void dma_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 3, 2);
    cpu->P |= CPU_P_M;
    cpu->open_bus = 0x20;
    charge(cpu, &c);
}

/*
 * $80:8650 vram_dma_upload_tile_block (RTL; knowledge/routines/vram_dma_upload_tile_block.md). During active display
 * ($0106 bit 7 clear) the routine only stages an 8-byte descriptor into the WRAM ring buffer at $013F,x and advances
 * $013D; during forced blank ($0106 bit 7 set) it writes PPU/DMA registers directly, which stays in compiled ROM code.
 */
RecompReturn HleVramDmaUploadTileBlock(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint32_t db = (uint32_t)cpu->DB << 16;
    if (!cpu->emulation && !cpu->x_flag && !(cpu->P & CPU_P_D) && db_in_wram(cpu) && dp_in_wram(cpu, 0x2F)
        && !(g_ram[0x0106] & 0x80)) {
        Cost c = { 0 };
        insn(&c, 3, 2);                                                                  /* SEP #$20 */
        insn(&c, 4, 3); c.data += extra(db | 0x0106);                                    /* LDA $0106 */
        branch(&c, true);                                                                /* BPL $8686 */
        dp16(&c, cpu, 0x12);                                                             /* STX $12 */
        abs16(&c, db | 0x013D);                                                          /* LDX $013D */
        insn(&c, 2, 2);                                                                  /* LDA #$80 */
        insn(&c, 5, 3); c.data += extra(db | 0x013F);                                    /* STA $013F,x */
        insn(&c, (cpu->D & 0xFF) ? 4 : 3, 2); c.data += extra((uint16_t)(cpu->D + 0x28));/* LDA $28 */
        insn(&c, 5, 3); c.data += extra(db | 0x0142);                                    /* STA $0142,x */
        insn(&c, 3, 2);                                                                  /* REP #$30 */
        dp16(&c, cpu, 0x26); abs_i16(&c, db | 0x0140);                                   /* LDA $26, STA $0140,x */
        dp16(&c, cpu, 0x2E); abs_i16(&c, db | 0x0143);                                   /* LDA $2E, STA $0143,x */
        dp16(&c, cpu, 0x12); abs_i16(&c, db | 0x0145);                                   /* LDA $12, STA $0145,x */
        implied(&c); implied(&c); imm16(&c); imm16(&c);                                  /* TXA, CLC, ADC #$0008, AND #$01FF */
        abs16(&c, db | 0x013D);                                                          /* STA $013D */
        rtl(&c, cpu);
        if (fits(cpu, master_of(&c, cpu), DMA)) {
            const RecompReturn ret = run_checked(cpu, DMA, vram_dma_upload_tile_block_bind, &c, (uint32_t)cpu->PB << 16 | 0x8650);
            if (s_bind[DMA].mutate) g_ram[0x013D] ^= 8;
            return ret;
        }
    }
#endif
    return run_rom_bytes(cpu, DMA, 0x8650, 0x8652, !cpu->emulation ? dma_first : NULL);
}

/*
 * $90:A1B4 map_anim_tile_channel_tick_and_vram_stream (RTL; knowledge/routines/map_anim_tile_channel_tick_and_vram_stream.md).
 * Ticks the active room's background tile animation channels and queues expired 16x16 tiles for VRAM DMA via $80:8650.
 * When active display is on ($0106 bit 7 clear), all reads/writes are in WRAM and ROM, and the path is charged from the
 * SOE_AT marks across both $90:A1B4 and nested $80:8650 calls.
 */
RecompReturn HleMapAnimTileChannelTick(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s0 = cpu->S;
    if (wide_a(cpu) && !cpu->x_flag && !(cpu->P & CPU_P_D) && dp_in_wram(cpu, 0xDA) && s0 > 16 && s0 < 0x1FF0
        && !(g_ram[0x0106] & 0x80)) {
        const uint16_t count = (uint16_t)(g_ram[0x106C] | g_ram[0x106D] << 8);
        const uint8_t desc_bank = g_ram[(uint16_t)(cpu->D + 0xA9)];
        const uint16_t desc_off = dp_word(cpu, 0xA7);
        const bool desc_in_rom = (desc_bank & 0x40) != 0 || desc_off >= 0x8000;
        if (count <= 50 && g_ram[0x504A + count] != 0 && desc_in_rom) {
            int updates = 0, last_ch = -1;
            for (uint16_t ch = 0; ch < count && updates < 10; ch++) {
                if (g_ram[0x504A + ch] != 0 && ((uint8_t)(g_ram[0x5018 + ch] - 1) & 0x80) != 0) {
                    last_ch = (int)ch;
                    updates++;
                }
            }
            const uint64_t bound = 500u + 250u * count + 2600u * (unsigned)updates;
            if (fits(cpu, bound, ANIM)) {
                soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
                SoeCostTrace t;
                soe_cost_begin((uint32_t)cpu->PB << 16 | 0xA1B4, cpu->D, cpu->DB, true, true, s0);
                map_anim_tile_channel_tick_and_vram_stream_bind(&r);
                soe_cost_end(&t);
                if (last_ch >= 0) {
                    g_ram[(uint16_t)(s0 - 1)] = (uint8_t)(last_ch >> 8);
                    g_ram[(uint16_t)(s0 - 2)] = (uint8_t)last_ch;
                }
                const Cost c = { t.cycles, t.fetches, t.data };
                take_regs(cpu, &r);
                charge(cpu, &c);
                if (s_bind[ANIM].mutate) g_ram[(uint16_t)(cpu->D + 0xD8)] ^= 4;
                s_bind[ANIM].c++;
                if (last_ch >= 0) s_bind[DMA].c += (unsigned long long)(2 * updates);
                return leave_rtl(cpu);
            }
        }
    }
#endif
    return run_rom_bytes(cpu, ANIM, 0xA1B4, 0xA1B5, cpu->S < 0x2000 ? pool_first : NULL);
}

/*
 * $80:960A oam_depth_sorted_sprite_insert_node (RTL; knowledge/routines/oam_depth_sorted_sprite_insert_node.md).
 * Allocates a 15-byte OAM sprite node from the free pool at $7E1276 and inserts it into the depth-sorted doubly
 * linked list at $7E1278 in bank $7E. Charged from SOE_AT marks.
 */
RecompReturn HleOamInsertNode(CpuState *cpu) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s0 = cpu->S;
    if (wide_a(cpu) && !cpu->x_flag && !(cpu->P & CPU_P_D) && dp_in_wram(cpu, 0x15) && s0 > 8 && s0 < 0x1FF8
        && (uint16_t)(g_ram[0x1276] | g_ram[0x1277] << 8) < 0xC000u
        && (uint16_t)(g_ram[0x1278] | g_ram[0x1279] << 8) < 0xC000u
        && fits(cpu, 3000u, OAM_INSERT)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0x960A, cpu->D, cpu->DB, true, true, s0);
        oam_depth_sorted_sprite_insert_node_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[OAM_INSERT].mutate) g_ram[0x1276] ^= 0x0F;
        s_bind[OAM_INSERT].c++;
        return leave_rtl(cpu);
    }
#endif
    return run_rom_bytes(cpu, OAM_INSERT, 0x960A, 0x960B, cpu->S < 0x2000 ? pool_first : NULL);
}

/* $8F:C6C5, first instruction: LDY $4C. */
static void sort_first(CpuState *cpu) {
    Cost c = { 0 };
    dp16(&c, cpu, 0x4C);
    cpu->Y = dp_word(cpu, 0x4C);
    set_nz16(cpu, cpu->Y);
    cpu->open_bus = (uint8_t)(cpu->Y >> 8);
    charge(cpu, &c);
}

/*
 * $8F:C6C5 sprite_sorting_canopy_occlusion_and_render_depth (RTS; knowledge/routines/sprite_sorting_canopy_occlusion_and_render_depth.md).
 * Computes sprite depth via $8F:C773, evaluates BG canopy occlusion, and inserts the entity's main and shadow OAM
 * nodes via $80:960A. Charged from SOE_AT marks across $8F:C6C5 and its nested $8F:C773 / $80:960A calls.
 */
RecompReturn HleSpriteSort(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && dp_in_wram(cpu, 0x5C);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s0 = cpu->S;
    if (plain && !(cpu->P & CPU_P_D) && cpu->DB == 0x7E && s0 > 16 && s0 < 0x1FF0
        && (uint32_t)dp_word(cpu, 0x4C) + 0x90 < 0x10000u
        && (uint16_t)(g_ram[0x1276] | g_ram[0x1277] << 8) < 0xC000u
        && (uint16_t)(g_ram[0x1278] | g_ram[0x1279] << 8) < 0xC000u
        && fits(cpu, 8500u, SPRITE_SORT)) {
        const uint16_t free_before = (uint16_t)(g_ram[0x1276] | g_ram[0x1277] << 8);
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xC6C5, cpu->D, cpu->DB, true, true, s0);
        sprite_sorting_canopy_occlusion_and_render_depth_bind(&r);
        soe_cost_end(&t);
        const uint16_t free_after = (uint16_t)(g_ram[0x1276] | g_ram[0x1277] << 8);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[SPRITE_SORT].mutate) g_ram[(uint16_t)(dp_word(cpu, 0x4C) + 0x84)] ^= 1;
        s_bind[SPRITE_SORT].c++;
        s_bind[DEPTH].c++;
        if (free_after > free_before) s_bind[OAM_INSERT].c += (unsigned long long)((free_after - free_before) / 0x0Fu);
        return leave_rts(cpu);
    }
#endif
    return run_rom_bytes_frame(cpu, SPRITE_SORT, 0xC6C5, 0xC6C7, plain ? sort_first : NULL, 2);
}

/* $8F:AA51, first instruction: XBA. */
static void dir_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 3, 1);
    cpu->A = (uint16_t)((cpu->A & 0xFF) << 8 | (cpu->A >> 8));
    cpu->P = (uint8_t)((cpu->P & ~(CPU_P_N | CPU_P_Z)) | ((cpu->A & 0xFF) == 0 ? CPU_P_Z : 0) | (cpu->A & 0x80 ? CPU_P_N : 0));
    cpu->open_bus = 0xEB;
    charge(cpu, &c);
}

/*
 * $8F:AA51 direction_index_from_signed_byte_pair (RTL; knowledge/routines/direction_index_from_signed_byte_pair.md).
 * Pure register routine (entered with 8-bit A) that maps signed (dx, dy) in A low/high bytes to an even direction
 * index $00..$10. Charged from SOE_AT marks.
 */
RecompReturn HleDirectionFromSignedBytePair(CpuState *cpu) {
    stats_init();
    const bool plain = !cpu->emulation && cpu->m_flag;
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && !(cpu->P & CPU_P_D) && fits(cpu, 250u, DIR_PAIR)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xAA51, cpu->D, cpu->DB, false, !cpu->x_flag, cpu->S);
        direction_index_from_signed_byte_pair_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[DIR_PAIR].mutate) cpu->A ^= 2;
        s_bind[DIR_PAIR].c++;
        return leave_rtl(cpu);
    }
#endif
    return run_rom_bytes(cpu, DIR_PAIR, 0xAA51, 0xAA52, plain ? dir_first : NULL);
}

/*
 * $90:8124 anim_start_record (RTL; knowledge/routines/anim_start_record.md). Initializes an animation record in
 * bank $7E from the table entry at $C4:0000,x. The combat RNG display looks here; then the generic row. A C that calls this one or
 * the random number generator directly comes past neither helper: entered_from_c tells the display.
 */
#ifdef SOE_RECONSTRUCTED_C
static void entered_from_c(uint32_t pc24, uint16_t s, uint16_t d, uint8_t db) {
    const soe_regs_t *r = running_c();
    if (!r) return;
    CpuState at = g_cpu;
    at.S = s; at.D = d; at.DB = db; at.X = r->x; at.Y = r->y;
    if (pc24 == 0x80859Bu) SoeCombatRngOnRandom(&at); else SoeCombatRngOnAnimStart(&at);
}
#endif
RecompReturn HleAnimStartRecord(CpuState *cpu) {
    stats_init();
    SoeCombatRngOnAnimStart(cpu);   /* notes a knockback start (src/soe_combat_rng.c); nothing while that mod is off */
    return HleLeaf_anim_start_record(cpu);
}

/* $8F:A723, first instruction: PHY. */
static void poll_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 4, 1); word_at(&c, (uint16_t)(cpu->S - 1));
    g_ram[cpu->S] = (uint8_t)(cpu->Y >> 8);
    g_ram[(uint16_t)(cpu->S - 1)] = (uint8_t)cpu->Y;
    cpu->S = (uint16_t)(cpu->S - 2);
    cpu->open_bus = (uint8_t)cpu->Y;
    charge(cpu, &c);
}

/*
 * $8F:A723 companion_waypoint_history_poll (RTL; knowledge/routines/companion_waypoint_history_poll.md). Advances the
 * 16-entry companion waypoint ring buffer in bank $7E when the leader moves by more than 16 pixels on either axis.
 * Charged from SOE_AT marks.
 */
RecompReturn HleCompanionWaypointHistoryPoll(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && cpu->S > 4 && cpu->S < 0x1FFE;
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    const uint16_t s0 = cpu->S;
    if (plain && !(cpu->P & CPU_P_D) && cpu->DB == 0x7E && cpu->X < 0xC000u
        && (uint16_t)(g_ram[0x3BFF + cpu->X] | g_ram[0x3C00 + cpu->X] << 8) < 0xC000u
        && fits(cpu, 1200u, WAYPOINT_POLL)) {
        g_ram[s0] = (uint8_t)(cpu->Y >> 8);
        g_ram[(uint16_t)(s0 - 1)] = (uint8_t)cpu->Y;
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xA723, cpu->D, cpu->DB, true, true, s0);
        companion_waypoint_history_poll_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[WAYPOINT_POLL].mutate) g_ram[0x3C12 + cpu->X] ^= 0x10;
        s_bind[WAYPOINT_POLL].c++;
        return leave_rtl(cpu);
    }
#endif
    return run_rom_bytes(cpu, WAYPOINT_POLL, 0xA723, 0xA724, plain ? poll_first : NULL);
}

/* $8E:E5FC, first instruction: LDA $0106. */
static void audio_fade_first(CpuState *cpu) {
    Cost c = { 0 };
    abs16(&c, (uint32_t)cpu->DB << 16 | 0x0106);
    cpu->A = (uint16_t)(g_ram[0x0106] | g_ram[0x0107] << 8);
    set_nz16(cpu, cpu->A);
    cpu->open_bus = (uint8_t)(cpu->A >> 8);
    charge(cpu, &c);
}

/*
 * $8E:E5FC audio_master_volume_fade_tick (RTL; knowledge/routines/audio_master_volume_fade_tick.md).
 * Updates master audio volume / brightness fading towards target byte $0B83. Charged from SOE_AT marks.
 */
RecompReturn HleAudioMasterVolumeFadeTick(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && db_in_wram(cpu);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && !(cpu->P & CPU_P_D) && fits(cpu, 350u, AUDIO_FADE)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xE5FC, cpu->D, cpu->DB, true, !cpu->x_flag, cpu->S);
        audio_master_volume_fade_tick_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[AUDIO_FADE].mutate) g_ram[0x0106] ^= 1;
        s_bind[AUDIO_FADE].c++;
        return leave_rtl(cpu);
    }
#endif
    return run_rom_bytes(cpu, AUDIO_FADE, 0xE5FC, 0xE5FF, plain ? audio_fade_first : NULL);
}

/* $8F:A963 / $8F:A97D / $8F:A999, first instruction: LDA $12 (8-bit A). */
static void shear_first(CpuState *cpu) {
    const uint16_t addr = (uint16_t)(cpu->D + 0x12);
    Cost c = { 0 };
    insn(&c, (cpu->D & 0xFF) ? 4 : 3, 2);
    c.data += extra(addr);
    const uint8_t b = g_ram[addr & 0x1FFF];
    cpu->A = (uint16_t)((cpu->A & 0xFF00) | b);
    cpu->P = (uint8_t)((cpu->P & ~(CPU_P_N | CPU_P_Z)) | (b == 0 ? CPU_P_Z : 0) | (b & 0x80 ? CPU_P_N : 0));
    cpu->open_bus = b;
    charge(cpu, &c);
}

/*
 * $8F:A963 elevation_vector_shear_step (RTS; knowledge/routines/elevation_vector_shear_step.md).
 * min(|dx|, |dy|) of signed DP $12, $13; stores |dx| to DP $14. Charged from SOE_AT marks.
 */
RecompReturn HleElevationVectorShearStep(CpuState *cpu) {
    stats_init();
    const bool plain = !cpu->emulation && cpu->m_flag && dp_in_wram(cpu, 0x14);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && !(cpu->P & CPU_P_D) && fits(cpu, 250u, SHEAR_STEP)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xA963, cpu->D, cpu->DB, false, !cpu->x_flag, cpu->S);
        elevation_vector_shear_step_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[SHEAR_STEP].mutate) cpu->A ^= 1;
        s_bind[SHEAR_STEP].c++;
        return leave_rts(cpu);
    }
#endif
    return run_rom_bytes_frame(cpu, SHEAR_STEP, 0xA963, 0xA965, plain ? shear_first : NULL, 2);
}

/*
 * $8F:A97D elevation_manhattan_distance_eval (RTS; knowledge/routines/elevation_manhattan_distance_eval.md).
 * Evaluates Manhattan distance |dx| + |dy| from signed DP $12, $13. Charged from SOE_AT marks.
 */
RecompReturn HleElevationManhattanDistanceEval(CpuState *cpu) {
    stats_init();
    const bool plain = !cpu->emulation && cpu->m_flag && dp_in_wram(cpu, 0x14);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && !(cpu->P & CPU_P_D) && fits(cpu, 250u, MANHATTAN_DIST)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xA97D, cpu->D, cpu->DB, false, !cpu->x_flag, cpu->S);
        elevation_manhattan_distance_eval_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[MANHATTAN_DIST].mutate) cpu->A ^= 1;
        s_bind[MANHATTAN_DIST].c++;
        return leave_rts(cpu);
    }
#endif
    return run_rom_bytes_frame(cpu, MANHATTAN_DIST, 0xA97D, 0xA97F, plain ? shear_first : NULL, 2);
}

/*
 * $8F:A999 elevation_compass_direction_resolve (RTS; knowledge/routines/elevation_compass_direction_resolve.md).
 * Resolves 4-way compass direction from signs of DP $12, $13. Charged from SOE_AT marks.
 */
RecompReturn HleElevationCompassDirectionResolve(CpuState *cpu) {
    stats_init();
    const bool plain = !cpu->emulation && cpu->m_flag && dp_in_wram(cpu, 0x13);
#ifdef SOE_RECONSTRUCTED_C
    cpu_mirrors_to_p(cpu);
    if (plain && !(cpu->P & CPU_P_D) && fits(cpu, 250u, COMPASS_DIR)) {
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | 0xA999, cpu->D, cpu->DB, false, !cpu->x_flag, cpu->S);
        elevation_compass_direction_resolve_bind(&r);
        soe_cost_end(&t);
        const Cost c = { t.cycles, t.fetches, t.data };
        take_regs(cpu, &r);
        charge(cpu, &c);
        if (s_bind[COMPASS_DIR].mutate) cpu->A ^= 2;
        s_bind[COMPASS_DIR].c++;
        return leave_rts(cpu);
    }
#endif
    return run_rom_bytes_frame(cpu, COMPASS_DIR, 0xA999, 0xA99B, plain ? shear_first : NULL, 2);
}

/* kE6Deadline: widescreen E6's helpers below (sleep/wake, the aggro gates, the spawner) take E6's branch even when the
 * slice's deadline has been reached. Falling back to the ROM there let the ROM decide: 4 spawns in a walk through the
 * east jungle bypassed the density gate. E6 runs in free time (the clock is put back after every slice), so the one
 * instruction a helper does natively costs nothing; the ROM's way still stops at the deadline as before. */

/*
 * $8F:C40F entity_sleep_wake (RTS; knowledge/routines/entity_sleep_wake.md). The generic row runs it. With widescreen experiment E6 on (src/soe_ws_alive.c) the decision is E6's: the helper does the first
 * instruction (LDY $4C) and the ROM code goes on at the instruction of the branch it picked (RTS, the sleep path
 * or the wake path), so every change of state is still the game's own. E6 changes the game; its path is never
 * taken with E6 off.
 */
RecompReturn HleEntitySleepWake(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && dp_in_wram(cpu, 0x5C);
    if (plain && interp_bridge_in_lle_scheduler()) {   /* E6's branch, also past the deadline (see kE6Deadline) */
        const uint16_t d = cpu->D;
#define DP_WORD(o) (uint16_t)(g_ram[(uint16_t)(d + (o))] | g_ram[(uint16_t)(d + (o) + 1)] << 8)
        const uint16_t to = SoeAliveDecide(DP_WORD(0x4C), DP_WORD(0x59), DP_WORD(0x5B));
#undef DP_WORD
        if (to != kAliveRom) {
            s_bind[SLEEP_WAKE].c++;
            cpu_aot_insn_begin(cpu, 0xC40F);
            cpu_mirrors_to_p(cpu);
            sort_first(cpu);
            cpu_p_to_mirrors(cpu);
            return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | to);
        }
    }
    return HleLeaf_entity_sleep_wake(cpu);
}

/*
 * Free time for widescreen E6 (src/soe_ws_alive.c, docs/widescreen/enemies.md "E6 as built"): the script and entity
 * part of per_frame_field_tick, from its JSL script_scheduler_pass at $8E:E45C to its JSL field_spare_time_loop at
 * $8E:E4B0, costs no emulated time while E6 is on, so every enemy of a room fits a frame. A wait for the NMI inside it
 * (HleWaitForNmi, HleSpareTime) ends free time first: time has to pass there.
 * Both helpers only switch free time (soe_frame_driver.c) and leave the JSL to the interpreter (no compiled code at a
 * bound entry): with E6 off they are the ROM's instructions, exactly.
 */
static void field_frame_mods(const CpuState *cpu) {
    SoeRoomTourFieldFrame(); /* the room tour (src/soe_room_tour.c): first, the next ones may hold no clip too */
    SoeCheatsFieldFrame();   /* the practice hotkeys (src/soe_cheats.c); nothing while that mod is off */
    SoeRunFieldFrame();      /* run without mashing (src/soe_convenience.c); likewise */
    SoeGodModeFieldFrame();  /* God mode (src/soe_god_mode.c); likewise */
    SoeAliveFrame((uint16_t)(g_ram[(uint16_t)(cpu->D + 0x59)] | g_ram[(uint16_t)(cpu->D + 0x5A)] << 8),
                  (uint16_t)(g_ram[(uint16_t)(cpu->D + 0x5B)] | g_ram[(uint16_t)(cpu->D + 0x5C)] << 8));
}
RecompReturn HleFieldTickFreeBegin(CpuState *cpu) {
    stats_init();
    field_frame_mods(cpu);
    if (SoeAliveFreeTime()) { soe_frame_driver_free_time(true); s_bind[FREE_BEGIN].c++; }
    return run_rom_bytes(cpu, FREE_BEGIN, 0xE45C, 0xE460, NULL);
}
RecompReturn HleFieldTickFreeEnd(CpuState *cpu) {
    stats_init();
    soe_frame_driver_free_time(false);
    return run_rom_bytes(cpu, FREE_END, 0xE4B0, 0xE4B4, NULL);
}

/* $8E:E41E, first instruction: PHB. */
static void phb_first(CpuState *cpu) {
    Cost c = { 0 };
    insn(&c, 3, 1);
    c.data += extra(cpu->S);
    g_ram[cpu->S] = cpu->DB;
    cpu->open_bus = cpu->DB;
    cpu->S = (uint16_t)(cpu->S - 1);
    charge(cpu, &c);
}

/*
 * $8E:E41E, per_frame_field_tick's entry (RTL; the field loop and the dialogue's button waits call it once a frame).
 * The convenience mod (src/soe_convenience.c) is told the caller, the JSL's return address at S+1: "Hold to talk"
 * acts in the dialogue's waits, "Run without mashing" in the field loop's tick. Then the generic row, whose call at $E45C tells the
 * other mods (call_rom); with E6 on the ROM routine, which free time needs.
 */
RecompReturn HleFieldTick(CpuState *cpu) {
    stats_init();
    const uint16_t s = cpu->S;
    SoeTextFieldTick((uint32_t)g_ram[(uint16_t)(s + 3)] << 16 | (uint32_t)g_ram[(uint16_t)(s + 2)] << 8 | g_ram[(uint16_t)(s + 1)]);
    if (!SoeAliveEnabled()) return HleLeaf_per_frame_field_tick(cpu);
    return run_rom_bytes(cpu, FIELD_TICK, 0xE41E, 0xE41F, cpu->emulation ? NULL : phb_first);
}

/*
 * $90:82A8, the run step (JML from the Boy's control at $8F:CE85 and the Dog's; ends in the run animation). With the
 * convenience mod's "Run without mashing" and the Jaguar Ring the ROM code goes on at $90:8279, the run animation,
 * past the stamina part, recharging the gauge instead (src/soe_convenience.c). Otherwise the generic row.
 */
RecompReturn HleRunStep(CpuState *cpu) {
    stats_init();
    if (SoeRunWithoutStamina() && interp_bridge_in_lle_scheduler() && dp_in_wram(cpu, 0x4D)) {
        s_bind[RUN_STEP].c++;
        SoeRunRecharge((uint16_t)(g_ram[(uint16_t)(cpu->D + 0x4C)] | g_ram[(uint16_t)(cpu->D + 0x4D)] << 8));
        return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | 0x8279);
    }
    return HleLeaf_party_run_step(cpu);
}

/*
 * Widescreen E6's aggro cap (src/soe_ws_alive.c, SoeAliveMayAggro) at the three places an enemy takes the party as its
 * target. When the cap says no, the ROM code goes on at the routine's own "no target" exit, as if its tests had failed:
 * $8F:D911 (ai_pick_target: TDC, TAX, STA $24,Y, RTS; the caller wanders), $8F:D6C9 (enemy_ai_check_aggro: PLA, JML to
 * the default action), $8F:D766 (ai_stationary_player: JML walk). Otherwise, and always with E6 off, the generic row.
 */
static RecompReturn aggro_gate(CpuState *cpu, int which, uint16_t no, RecompReturn (*row)(CpuState *)) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && cpu->DB == 0x7E && dp_in_wram(cpu, 0x5C);
    if (plain && interp_bridge_in_lle_scheduler()) {   /* E6's branch, also past the deadline (see kE6Deadline) */
        const uint16_t d = cpu->D;
#define DP_WORD(o) (uint16_t)(g_ram[(uint16_t)(d + (o))] | g_ram[(uint16_t)(d + (o) + 1)] << 8)
        if (!SoeAliveMayAggro(cpu->Y, DP_WORD(0x59), DP_WORD(0x5B), which == PICK_TARGET)) {
#undef DP_WORD
            s_bind[which].c++;
            return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | no);
        }
    }
    return row(cpu);
}
RecompReturn HleAiPickTarget(CpuState *cpu) { return aggro_gate(cpu, PICK_TARGET, 0xD911, HleLeaf_ai_pick_target); }
RecompReturn HleEnemyAiCheckAggro(CpuState *cpu) { return aggro_gate(cpu, CHECK_AGGRO, 0xD6C9, HleLeaf_enemy_ai_check_aggro); }
RecompReturn HleAiStationaryPlayer(CpuState *cpu) { return aggro_gate(cpu, STATIONARY_PLAYER, 0xD766, HleLeaf_ai_stationary_player); }

/*
 * $8F:DDBB, the spawner (dog_foraging_ingredient_node_spawn_dice; RTL). During a room's load with widescreen E6 on the
 * record is E6's (src/soe_ws_alive.c, SoeAliveSpawnPick): the helper does what the ROM does before a spawn (INC $6185,
 * PHA of the loop count) and the ROM code spawns it from $DE43 (PLA, then the record in X; at a bound entry the
 * interpreter runs the ROM bytes, not HleSpawnerSpawn); with no record it returns. E6 runs here in free time, so no
 * cycles are charged. Otherwise the generic row with E6 off, and the ROM routine with it on: its spawn step below is E6's too.
 */
RecompReturn HleSpawner(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && cpu->DB == 0x7E && cpu->S > 4;
    if (plain && interp_bridge_in_lle_scheduler()) {   /* E6's branch, also past the deadline (see kE6Deadline) */
        const uint16_t d = cpu->D;
        const uint16_t rec = SoeAliveSpawnPick((uint16_t)(g_ram[(uint16_t)(d + 0x59)] | g_ram[(uint16_t)(d + 0x5A)] << 8),
                                               (uint16_t)(g_ram[(uint16_t)(d + 0x5B)] | g_ram[(uint16_t)(d + 0x5C)] << 8));
        if (rec != kAliveSpawnRom) {
            const uint16_t scans = (uint16_t)((g_ram[0x6185] | g_ram[0x6186] << 8) + 1);
            g_ram[0x6185] = (uint8_t)scans;
            g_ram[0x6186] = (uint8_t)(scans >> 8);
            if (!rec) return leave_rtl(cpu);
            s_bind[SPAWNER].c++;
            g_ram[cpu->S] = 0x00;                                       /* PHA #$000A, the loop count $DE43 pulls */
            g_ram[(uint16_t)(cpu->S - 1)] = 0x0A;
            cpu->S = (uint16_t)(cpu->S - 2);
            cpu->A = 0x000A;
            cpu->X = rec;
            return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | 0xDE43);
        }
    }
    if (!SoeAliveEnabled()) return HleLeaf_dog_foraging_ingredient_node_spawn_dice_roll(cpu);
    return run_rom_bytes(cpu, SPAWNER, 0xDDBB, 0xDDBE, NULL);
}

/*
 * $8F:DE43, the spawner's spawn step (PLA of its loop count, then the record in X is spawned). With widescreen E6 on a
 * record whose box is full, or any while the 4:3 view is crowded (src/soe_ws_alive.c, SoeAliveSpawnAllowed), is
 * skipped: the ROM code goes on at $DE3B, where the loop goes on to its next record (PLA, DEC, ...) with the same stack.
 * Otherwise the ROM's instruction (interpreted at a bound entry).
 */
RecompReturn HleSpawnerSpawn(CpuState *cpu) {
    stats_init();
    const bool plain = wide_a(cpu) && !cpu->x_flag && cpu->DB == 0x7E && dp_in_wram(cpu, 0x5C);
    if (plain && interp_bridge_in_lle_scheduler()) {   /* E6's branch, also past the deadline (see kE6Deadline) */
        const uint16_t d = cpu->D;
#define DP_WORD(o) (uint16_t)(g_ram[(uint16_t)(d + (o))] | g_ram[(uint16_t)(d + (o) + 1)] << 8)
        const int allowed = SoeAliveSpawnAllowed(cpu->X, DP_WORD(0x59), DP_WORD(0x5B));
#undef DP_WORD
        if (!allowed) {
            s_bind[SPAWN_STEP].c++;
            return interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | 0xDE3B);
        }
    }
    return run_rom_bytes(cpu, SPAWN_STEP, 0xDE43, 0xDE44, NULL);
}

typedef struct { uint16_t entry, body; bool rtl, m8, x8, wdb, sdb; uint16_t yspan; uint32_t bound; } Leaf;
/* SOE_HLE_MEASURE=1: a probe for a loop's bound, never a proof. Every generic row runs its C whenever the machine allows,
 * deadline or not (so the run is not exact), and SOE_HLE_STATS reports each row's longest path ("longest N clocks"):
 * recomp/bindings.txt then takes a bound= above it. */
static bool measuring(void) {
    if (g_soe_bind_check) return true;
    static int on = -1;
    if (on < 0) { const char *e = getenv("SOE_HLE_MEASURE"); on = e && e[0] == '1'; if (on) fprintf(stderr, "soe_bindings: SOE_HLE_MEASURE=1: the generic rows ignore the slice deadline; this run is not exact\n"); }
    return on;
}
static bool leaf_on(int which) {
    if (g_soe_bind_check == 1) return false;
    static int only = -1;
    static const char *list;
    if (only < 0) { list = getenv("SOE_HLE_ONLY"); only = list && *list; }
    if (!only) return true;
    const char *name = s_bind[which].name;
    const size_t n = strlen(name);
    for (const char *p = list; (p = strstr(p, name)); p += n)
        if ((p == list || p[-1] == ',') && (p[n] == ',' || p[n] == 0)) return true;
    return false;
}

/* SOE_HLE_BOUND=<name>=<clocks>,...: overrides a generic row's bound for this run (diagnosing a parked row without an
 * import and a build). A probe only: the bound a row keeps is the one in recomp/bindings.txt. */
static uint32_t leaf_bound(int which, uint32_t bound) {
    static int set = -1;
    static const char *list;
    if (set < 0) { list = getenv("SOE_HLE_BOUND"); set = list && *list; }
    if (!set) return bound;
    const char *name = s_bind[which].name;
    const size_t n = strlen(name);
    for (const char *p = list; (p = strstr(p, name)); p += n)
        if ((p == list || p[-1] == ',') && p[n] == '=') return (uint32_t)strtoul(p + n + 1, NULL, 10);
    return bound;
}

#ifdef SOE_RECONSTRUCTED_C
/*
 * The C path in progress (one at a time per nesting level: a callee reached through soe_call_* may be a bound routine
 * itself, whose helper saves and restores this). A call from the C into ROM code (soe_call_rtl/rts) runs the callee as
 * the JSL/JSR would: the walk charges the C's path up to the call and writes the return frame, and the callee runs
 * through snesrecomp's paired call (compiled, or interpreted until it pops that frame), on the clock. When the callee
 * yields at the slice's deadline, or the C's next part might not fit before it, the C is left there (longjmp): the
 * ROM code goes on behind the call, from a machine the asm would have at that point. That is why a call needs the C
 * to have done exactly what the asm has done before it (the G1 contract, and the order of the C's writes).
 */
/* seg_start, seg_max: the C's longest stretch on the master clock between its entry, its calls and its return, I/O
 * included. That is what `bound` must cover: the admission covers the stretch to the first call, and after each call
 * the C goes on only when its bound fits again. */
typedef struct { jmp_buf jb; CpuState *cpu; int which; uint32_t bound; RecompReturn ret; bool in_call, rtl; uint64_t seg_start, seg_max; const soe_regs_t *regs; } CRun;
static void segment_end(CRun *run) {
    const uint64_t seg = run->cpu->master_cycles - run->seg_start;
    if (seg > run->seg_max) run->seg_max = seg;
}
static void segment_stat(CRun *run) {
    if (run->seg_max > run->bound) s_bind[run->which].over++;
    if (run->seg_max > s_bind[run->which].max) s_bind[run->which].max = run->seg_max;
}
static CRun *s_run;
static const soe_regs_t *running_c(void) { return s_run ? s_run->regs : NULL; }
/* SOE_HLE_LOG=1: one line per C run of a generic binding (frame counter $0100, outcome), for bisecting a desync.
 * SOE_HLE_LOG_FROM=<frame>: only from that frame of the run on. */
static bool log_from(void) {
    extern int snes_frame_counter;
    static int from = -1;
    if (from < 0) { const char *e = getenv("SOE_HLE_LOG_FROM"); from = e ? atoi(e) : 0; }
    return snes_frame_counter >= from;
}
static void run_log(int which, const char *what) {
    static int on = -1;
    if (on < 0) on = getenv("SOE_HLE_LOG") && (getenv("SOE_HLE_LOG")[0] == '1' || getenv("SOE_HLE_LOG")[0] == '2');
    if (on && log_from()) fprintf(stderr, "[hlelog] %u %s %s S=%04X\n", (unsigned)(g_ram[0x100] | g_ram[0x101] << 8), s_bind[which].name, what, g_cpu.S);
}

/* the C of a generic row is running now (not ROM code it called, where a hand-written helper may run its own C) */
static bool in_generic_c(void) { return s_run != NULL && !s_run->in_call; }
static void c_leave(RecompReturn ret) {
    s_run->ret = ret;
    longjmp(s_run->jb, 1);
}
/* The C's next stretch, behind a call or at a loop head: may it run? The refreshes crossed so far are paid now, as the raycast
 * pays them between its steps, so the clock is true and a refresh stop behind it is no reason to leave: only the next stop
 * that is not a refresh is (fits_more). With `fits` here, a loop left the C at the first refresh it crossed, about 1,300
 * clocks in, and the ROM code ran the rest (the LZSS decompressor, 2026-12-23). */
static bool goes_on(const CRun *run) {
    soe_frame_driver_settle_refresh();
    return fits_more(run->bound);
}
/* The check has no slice, but the C stops for an HDMA halt there as well (one the routine switched on: the NMI handler). */
static bool check_halts(const CRun *run) {
    if (g_soe_bind_check != 2) return false;
    soe_frame_driver_settle_refresh();
    return run->cpu->master_cycles + run->bound >= soe_frame_driver_hdma_stop();
}
static void call_rom(uint32_t target, soe_regs r) {
    CRun *run = s_run;
    if (!run) { fprintf(stderr, "soe_bindings: a call to $%06X from C outside the generic helper (SOE_LEAVES)\n", (unsigned)target); abort(); }
    CpuState *cpu = run->cpu;
    uint32_t site; unsigned frame;
    soe_cost_call(target, &site, &frame);
    /* The bank of the code that calls: a C reached by a direct call or a JML from another bank's C ($90:81C0 into the sprite
     * assembler $80:9033) runs in its own bank, not the row's. With the row's bank the ROM code went on at $90:A4B5 instead
     * of $80:A4B5 (replay 02 at key 19740, 2026-12-23). hle_leaf puts the row's bank back when the C returns. */
    cpu->PB = (uint8_t)(site >> 16);
    if (site == 0x8EE45Cu) field_frame_mods(cpu);     /* per_frame_field_tick's C: what HleFieldTickFreeBegin does for the ROM code */
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    soe_frame_driver_settle_refresh();     /* the callee starts on the absolute clock: refreshes crossed so far, paid now */
    segment_end(run);
    SoeCostTrace saved;
    soe_cost_save(&saved);
    cpu->A = r->a; cpu->X = r->x; cpu->Y = r->y; cpu->D = r->d; cpu->DB = r->db; cpu->P = r->p;
    cpu->S = saved.s;
    cpu_p_to_mirrors(cpu);
    /* A tail to a bound routine, on the frame this routine was entered with: its C runs now and returns for this one, instead of
     * the ROM code from there on (an entity's behaviour, reached by JMP (abs,x); 2026-12-24). A decoder whose handlers jump on to the
     * next one ($8C:CA33, a tail per symbol) would nest on the host's stack without end: past TAIL_NEST the scheduler takes it up at
     * the target, where that row's C starts afresh. */
    unsigned back_frame;
    const uint32_t to24 = ((uint32_t)cpu->PB << 16 & 0xC00000u) | (target & 0x3FFFFFu);
    if (frame == 0 && !(s_tail_depth >= TAIL_NEST && interp_bridge_in_lle_scheduler()) && soe_cost_tail_frame(&back_frame) && cpu_dispatch_has_entry(cpu, to24)) {
        if (!back_frame) back_frame = run->rtl ? 3 : 2;
        const uint32_t outer_tail = s_tail_s;
        const uint8_t pb = cpu->PB;
        s_tail_s = cpu->S;
        cpu->PB = (uint8_t)(to24 >> 16);
        run->in_call = true;
        uint32_t back = 0;
        g_soe_bind_check_back = 0;
        s_tail_depth++;
        const RecompReturn rr = cpu_dispatch_call_pc_pushed(cpu, to24, to24, (uint8_t)back_frame, &back);
        s_tail_depth--;
        run->in_call = false;
        s_tail_s = outer_tail;
        s_run = run;
        soe_cost_restore(&saved);
        cpu->PB = pb;
        cpu_mirrors_to_p(cpu);
        if (rr != RECOMP_RETURN_NORMAL && g_soe_bind_check) soe_bind_check_returned(cpu, back ? back : g_soe_bind_check_back);
        if (rr != RECOMP_RETURN_NORMAL || cpu->S != (uint16_t)(saved.s + back_frame)) {
            if (rr == RECOMP_RETURN_NORMAL) {
                fprintf(stderr, "soe_bindings: %s: tail to $%06X came back with S $%04X (want $%04X)\n", s_bind[run->which].name, (unsigned)target, cpu->S,
                        (uint16_t)(saved.s + back_frame));
                abort();
            }
            run_log(run->which, "callee yielded");
            c_leave(rr);
        }
        r->a = cpu->A; r->x = cpu->X; r->y = cpu->Y; r->d = cpu->D; r->db = cpu->DB; r->p = cpu->P;
        run->seg_start = cpu->master_cycles;
        soe_cost_tail_returned(cpu->S, !cpu->m_flag, !cpu->x_flag, cpu->DB, cpu->D, cpu->A, cpu->X, cpu->Y, cpu->P);
        SoeCostTrace at;
        soe_cost_save(&at);
        if (!at.done && interp_bridge_in_lle_scheduler() && !measuring() && !goes_on(run)) {   /* a direct call's tail: its caller's C goes on */
            run_log(run->which, "no time after a call");
            cpu->PB = (uint8_t)(at.pc >> 16);
            c_leave(interp_bridge_lle_yield_unwind(cpu, at.pc & 0xFFFFFFu));
        }
        if (!at.done && check_halts(run)) soe_bind_check_leave(cpu, at.pc & 0xFFFFFFu);
        return;
    }
    if (frame == 0 && g_soe_bind_check) soe_bind_check_leave(cpu, ((uint32_t)cpu->PB << 16 & 0xC00000u) | (target & 0x3FFFFFu));
    if (frame == 0) {                      /* a tail: the ROM code at the target finishes the routine and returns for it */
        if (!interp_bridge_in_lle_scheduler()) {
            fprintf(stderr, "soe_bindings: %s: tail to $%06X outside the scheduler\n", s_bind[run->which].name, (unsigned)target);
            abort();
        }
        c_leave(interp_bridge_lle_yield_unwind(cpu, ((uint32_t)cpu->PB << 16 & 0xC00000u) | (target & 0x3FFFFFu)));
    }
    uint32_t ret_pc = 0;
    const uint32_t site24 = (uint32_t)cpu->PB << 16 | (site & 0xFFFF);
    if (frame == 3) cpu->PB = (uint8_t)(target >> 16);     /* the JSL's bank: a bound callee walks its own bytes */
#ifdef SOE_INTERPRETER_ONLY
    /* A callee that is not bound has no compiled code here, and the framework would run it whole in a nested interpreter,
     * past the slice's deadline (the title screen's decompressor: 19 fields without an NMI). The scheduler's interpreter
     * runs it instead, from the pushed return frame, and goes on in the ROM behind the call. */
    if (interp_bridge_in_lle_scheduler() && !cpu_dispatch_has_entry(cpu, target)) {
        run_log(run->which, "callee not bound");
        c_leave(interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | (target & 0xFFFFu)));
    }
#endif
    run->in_call = true;
    const RecompReturn rr = cpu_dispatch_call_pc_pushed(cpu, target, site24, (uint8_t)frame, &ret_pc);
    run->in_call = false;
    s_run = run;
    soe_cost_restore(&saved);
    if (rr != RECOMP_RETURN_NORMAL && g_soe_bind_check && !ret_pc) ret_pc = g_soe_bind_check_back;
    if (rr != RECOMP_RETURN_NORMAL && g_soe_bind_check && ret_pc) soe_bind_check_returned(cpu, ret_pc);   /* it returned past its caller */
    if (rr != RECOMP_RETURN_NORMAL) {
        if (!interp_bridge_lle_unwind_pending() && (int)rr <= RECOMP_RETURN_SKIP_3) {
            fprintf(stderr, "soe_bindings: %s: call to $%06X returned %d\n", s_bind[run->which].name, (unsigned)target, (int)rr);
            abort();
        }
        run_log(run->which, "callee yielded");
        c_leave(rr);                       /* the callee yielded: the ROM code goes on behind the call after it */
    }
    cpu_mirrors_to_p(cpu);
    cpu->PB = (uint8_t)(site24 >> 16);     /* a host-returned paired call leaves PB to its caller, as generated code does */
    if (cpu->S != (uint16_t)(saved.s + frame)) {
        fprintf(stderr, "soe_bindings: %s: call to $%06X came back with S $%04X PB $%02X (want $%04X $%02X)\n",
                s_bind[run->which].name, (unsigned)target, cpu->S, cpu->PB, (uint16_t)(saved.s + frame), (unsigned)(site24 >> 16));
        abort();
    }
    r->a = cpu->A; r->x = cpu->X; r->y = cpu->Y; r->d = cpu->D; r->db = cpu->DB; r->p = cpu->P;
    run->seg_start = cpu->master_cycles;
    soe_cost_returned(cpu->S, !cpu->m_flag, !cpu->x_flag, cpu->DB, cpu->D, cpu->A, cpu->X, cpu->Y, cpu->P);
    /* The C's next part must fit as its first did; else the ROM code takes over behind the call. */
    if (interp_bridge_in_lle_scheduler() && !measuring() && !goes_on(run)) {
        run_log(run->which, "no time after a call");
        c_leave(interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | ((site + frame + 1) & 0xFFFF)));
    }
    if (check_halts(run)) soe_bind_check_leave(cpu, (uint32_t)cpu->PB << 16 | ((site + frame + 1) & 0xFFFF));
}
/* STP from C (soe.h soe_stp: the asm's STP, which halts this game's CPU). The path to it is charged and the walk's S
 * kept; then the ROM code takes over at the STP itself, so the CPU stops there as it does on the hardware. */
void soe_stp(void) {
    CRun *run = s_run;
    if (!run) { fprintf(stderr, "soe_bindings: STP from C outside the generic helper (SOE_LEAVES)\n"); abort(); }
    CpuState *cpu = run->cpu;
    const uint32_t pc = soe_cost_to_stp();
    cpu->PB = (uint8_t)(pc >> 16);
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    cpu->S = t.s;
    if (g_soe_bind_check) soe_bind_check_leave(cpu, (uint32_t)cpu->PB << 16 | (pc & 0xFFFF));
    if (!interp_bridge_in_lle_scheduler()) {
        fprintf(stderr, "soe_bindings: %s: STP at $%02X:%04X outside the scheduler\n", s_bind[run->which].name, cpu->PB, (unsigned)(pc & 0xFFFF));
        abort();
    }
    c_leave(interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | (pc & 0xFFFF)));
}
/* TCS from C (soe.h soe_tcs: S onto a stack the routine did not enter on). The walk moves S at the asm's TCS and the C
 * goes on on that stack; its RTL then returns through a frame no compiled caller pushed, so the helper hands the ROM's
 * own RTL the return (leave_by_rom_return), as generated code's non-local return would take it. */
void soe_tcs(uint32_t at, soe_regs r) {
    if (!s_run) { fprintf(stderr, "soe_bindings: TCS from C outside the generic helper (SOE_LEAVES)\n"); abort(); }
    soe_cost_tcs((uint16_t)at, r->a);
    if (g_soe_bind_check) soe_bind_check_moved(r->a);
}
/* TXS, and the asm's stack past the routine's own pushes (soe.h). */
static void stack_c(void) {
    if (!s_run) { fprintf(stderr, "soe_bindings: the asm's stack from C outside the generic helper (SOE_LEAVES)\n"); abort(); }
}
void soe_txs(uint32_t at, soe_regs r) { stack_c(); soe_cost_txs(at, r->x); if (g_soe_bind_check) soe_bind_check_moved(r->x); }
static uint16_t pull_c(uint32_t at, unsigned bytes) {
    stack_c();
    const uint16_t v = soe_cost_stack(at, true), s = soe_cost_s(at);
    if (g_soe_bind_check) soe_bind_check_pulled(s, (uint16_t)(s + bytes));
    return v;
}
uint8_t soe_pull8(uint32_t at) { return (uint8_t)pull_c(at, 1); }
uint16_t soe_pull16(uint32_t at) { return pull_c(at, 2); }
uint8_t soe_stack8(uint32_t at) { stack_c(); return (uint8_t)soe_cost_stack(at, false); }
uint16_t soe_stack16(uint32_t at) { stack_c(); return soe_cost_stack(at, false); }
uint16_t soe_s(uint32_t at) { stack_c(); return soe_cost_s(at); }
void soe_own_return(soe_regs r) { (void)r; stack_c(); soe_cost_own_return(); }
/* The C's return handed to the ROM: its path up to the routine's own RTL/RTS is charged, then the ROM code runs that
 * return, as generated code takes a return it cannot pair with its host caller (leave_rtl_paired). */
static void leave_by_rom_return(CRun *run, const soe_regs_t *r, const char *why) {
    CpuState *cpu = run->cpu;
    const uint32_t pc = soe_cost_to_return();
    cpu->PB = (uint8_t)(pc >> 16);
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    segment_end(run);                         /* the stretch up to this return counts against the bound like any other */
    take_regs(cpu, r);
    cpu->D = r->d; cpu->DB = r->db;
    cpu->S = t.s;
    if (g_soe_bind_check) soe_bind_check_leave(cpu, (uint32_t)cpu->PB << 16 | (pc & 0xFFFF));
    if (!interp_bridge_in_lle_scheduler()) {
        fprintf(stderr, "soe_bindings: %s: %s outside the scheduler\n", s_bind[run->which].name, why);
        abort();
    }
    run_log(run->which, why);
    c_leave(interp_bridge_lle_yield_unwind(cpu, (uint32_t)cpu->PB << 16 | (pc & 0xFFFF)));
}
/* SOE_AT_LOOP from C (soe.h): a loop head where the C may stop. The path so far is charged and a new stretch starts
 * (the row's bound is one pass); when the next pass might not fit before the slice's deadline, the ROM code goes on
 * from the loop head with the C's registers, as it goes on behind a call that left no time. The walk's PC names the
 * bank: the loop may be in a C another C called. */
void soe_at_loop(uint16_t pc, void *regs) {
    soe_at(pc);
    CRun *run = s_run;
    if (run && !run->in_call) soe_cost_know(((const soe_regs_t *)regs)->a, ((const soe_regs_t *)regs)->x, ((const soe_regs_t *)regs)->y);
    if (run && g_soe_bind_check == 2 && g_soe_bind_check_leave && !--g_soe_bind_check_leave) {   /* the check: as if the time ended here */
        const soe_regs_t *q = regs;
        SoeCostTrace at;
        soe_cost_take(&at);
        const Cost cost = { at.cycles, at.fetches, at.data };
        charge(run->cpu, &cost);
        take_regs(run->cpu, q);
        run->cpu->D = q->d; run->cpu->DB = q->db; run->cpu->S = at.s;
        soe_bind_check_leave(run->cpu, at.pc & 0xFFFFFFu);
    }
    if (!run || run->in_call || (!interp_bridge_in_lle_scheduler() && g_soe_bind_check != 2)) return;
    CpuState *cpu = run->cpu;
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    segment_end(run);
    run->seg_start = cpu->master_cycles;
    const bool halts = check_halts(run);
    if (!halts && (measuring() || goes_on(run))) return;
    const soe_regs_t *r = regs;
    take_regs(cpu, r);
    cpu->D = r->d; cpu->DB = r->db;
    cpu->S = t.s;
    if (halts) soe_bind_check_leave(cpu, t.pc & 0xFFFFFFu);
    run_log(run->which, "no time at a loop head");
    c_leave(interp_bridge_lle_yield_unwind(cpu, t.pc & 0xFFFFFFu));
}
soe_regs soe_pass(soe_regs r) { soe_cost_pass(r->a, r->x, r->y, r->p); return r; }
void soe_call_rtl(uint32_t target, soe_regs r) { call_rom(target, r); }
void soe_call_rts(uint32_t target, soe_regs r) { call_rom(target, r); }

/* An I/O register from C, timed as compiled code times it: the walk stops at the asm's instruction for it, the path
 * before is charged, then the instruction as region-paced code runs it (fetch, cycles, the paced bus access). */
static uint8_t s_io_pb;                      /* the row's bank: the access is reported where the asm has it, maybe in a C it called */
static uint32_t io_begin(uint16_t addr, unsigned *bytes) {
    if (!s_run) { fprintf(stderr, "soe_bindings: I/O $%04X from C outside the generic helper (SOE_LEAVES)\n", (unsigned)addr); abort(); }
    CpuState *cpu = s_run->cpu;
    uint32_t pc; unsigned cycles, len;
    soe_cost_io(addr, &pc, &cycles, &len, bytes);
    SoeCostTrace t;
    soe_cost_take(&t);
    const Cost c = { t.cycles, t.fetches, t.data };
    charge(cpu, &c);
    s_io_pb = cpu->PB;
    cpu->PB = (uint8_t)(pc >> 16);
    soe_frame_driver_settle_refresh();     /* the access (a DMA's 8-clock alignment) at the absolute clock the asm's has */
    uint32_t fetch = 0;
    for (unsigned i = 0; i < len; i++) fetch += cpu_region_speed((pc & 0xFF0000u) | (uint16_t)(pc + i));
    if (!interp_bridge_aot_io_begin(cpu, fetch, len)) {
        fprintf(stderr, "soe_bindings: %s: I/O $%04X outside the bridge\n", s_bind[s_run->which].name, (unsigned)addr);
        abort();
    }
    cpu_aot_insn_begin(cpu, (uint16_t)pc);
    cpu->open_bus = soe_bus_rom8(((pc & 0xFF0000u) | (uint16_t)(pc + len - 1)));   /* the last byte fetched: what an address nothing drives reads ($30:4F29) */
    cpu->cycles += cycles;
    /* internal cycles beyond the fetches and the data bytes: 6 master clocks each */
    const unsigned internal = cycles > len + *bytes ? cycles - len - *bytes : 0;
    cpu_add_aot_master_cycles(cpu, fetch + 6u * internal);
    soe_cost_skip(len);
    return pc;
}
/* The end of an I/O instruction. A write to $420B only asks for its DMA: the framework starts it at the CPU's next bus
 * cycle, which compiled code reports at its next opcode fetch. The C has no such fetch, so a transfer would start only at
 * its next register access, with the registers already set for the one after (replay 01, NMI 38): start it here, on the
 * clock the next instruction starts at. */
static void io_end(void) {
    interp_bridge_aot_io_end(s_run->cpu);
    if (g_cpu_dma_pending) {
        soe_frame_driver_settle_refresh();
        g_snes->grantDma(g_snes);
    }
    s_run->cpu->PB = s_io_pb;
}
uint8_t soe_io_read8(uint32_t addr) {
    unsigned bytes; io_begin((uint16_t)addr, &bytes);
    const uint8_t v = cpu_read8_paced(s_run->cpu, 0x00, (uint16_t)addr);
    io_end();
    return v;
}
uint16_t soe_io_read16(uint32_t addr) {
    unsigned bytes; io_begin((uint16_t)addr, &bytes);
    const uint16_t v = cpu_read16_paced(s_run->cpu, 0x00, (uint16_t)addr);
    io_end();
    return v;
}
void soe_io_write8(uint32_t addr, uint8_t v) {
    unsigned bytes; io_begin((uint16_t)addr, &bytes);
    cpu_write8_paced(s_run->cpu, 0x00, (uint16_t)addr, v);
    io_end();
}
void soe_io_write16(uint32_t addr, uint16_t v) {
    unsigned bytes; io_begin((uint16_t)addr, &bytes);
    cpu_write16_paced(s_run->cpu, 0x00, (uint16_t)addr, v);
    io_end();
}
#endif

/*
 * The generic binding (SOE_LEAVES rows; it also serves routines that call ROM code, push registers or touch I/O through
 * soe_io_*). The C runs when the entry has the A and X widths the CDL recorded, binary mode, the direct page in
 * low WRAM, DB in WRAM when the row says so (wdb) or in a system bank when its asm names I/O registers through DB
 * (sdb), and the bound fits before the slice's deadline; it is charged from its SOE_AT marks, the walk writing what
 * the asm's pushes leave below S. Otherwise the scheduler yields at the entry and
 * the ROM code runs there. The mutation control (SOE_HLE_MUTATE=<name>) drops every WRAM write of the C outside the
 * stack page below S and flips A's low bit: a replay that stays in sync with it cannot tell this routine apart.
 */
/* A row whose C declares SOE_DB_GATE(name) (everscript-vscode soe.h): its own proof, from the entry registers, that a DB
 * outside $7E/$7F keeps its DB-relative accesses in WRAM, ROM or save RAM (soe_bus serves all three). */
#ifdef SOE_RECONSTRUCTED_C
#define GATE_PROTO(id, name) bool name##_db_gate(soe_regs r);
SOE_DB_GATES(GATE_PROTO)
#endif
static bool db_gate(int which, const CpuState *cpu) {
#ifdef SOE_RECONSTRUCTED_C
    soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
    switch (which) {
#define GATE_CASE(id, name) case id: return name##_db_gate(&r);
    SOE_DB_GATES(GATE_CASE)
    default: break;
    }
#endif
    (void)which; (void)cpu;
    return false;
}

/* A row whose ROM code sets both widths itself first (REP #$30, the interrupt handlers): any entry widths will do. */
static bool any_widths(int which) {
#ifdef SOE_RECONSTRUCTED_C
    switch (which) {
#define ANY_CASE(id, name) case id:
    SOE_ANY_WIDTHS(ANY_CASE)
        return true;
    default: break;
    }
#endif
    (void)which;
    return false;
}

static RecompReturn hle_leaf(CpuState *cpu, int which, const Leaf *leaf, void (*bind)(soe_regs)) {
    stats_init();
#ifdef SOE_RECONSTRUCTED_C
    Leaf own = *leaf;
    own.bound = leaf_bound(which, leaf->bound);
    const Leaf *l = &own;
    cpu_mirrors_to_p(cpu);
    /* why a call is declined (SOE_HLE_STATS: "declined: ..."), the first reason that holds */
    if (!cpu->emulation && any_widths(which)) { own.m8 = cpu->m_flag; own.x8 = cpu->x_flag; }
    const int why = (bool)cpu->m_flag != l->m8 ? 0 : (cpu->emulation || (bool)cpu->x_flag != l->x8) ? 1 : cpu->D > 0x1F00 ? 2
        : (cpu->P & CPU_P_D) ? 3 : (l->sdb ? (cpu->DB & 0x40) != 0 : l->wdb && (cpu->DB & 0xFE) != 0x7E && !y_pointer_low(cpu, l->yspan)
                                     && !db_gate(which, cpu)) ? 4 : -1;
    const bool on = leaf_on(which);
    {   /* SOE_HLE_LOG=2: every entry of a generic row, admitted or not, with the master clock (to find where two runs part) */
        static int all = -1;
        if (all < 0) all = getenv("SOE_HLE_LOG") && getenv("SOE_HLE_LOG")[0] == '2';
        if (all && log_from()) fprintf(stderr, "[hleall] %u %s %llu A=%04X X=%04X Y=%04X S=%04X P=%02X DB=%02X\n", (unsigned)(g_ram[0x100] | g_ram[0x101] << 8),
                         s_bind[which].name, (unsigned long long)cpu->master_cycles, cpu->A, cpu->X, cpu->Y, cpu->S, cpu->P, cpu->DB);
    }
    if (why >= 0 && on) s_bind[which].why[why]++;
    const bool admit = why < 0 && on && (measuring() || fits(cpu, l->bound, which));
    if (why < 0 && on && !admit) s_bind[which].why[5]++;
    if (g_soe_bind_check == 2 && !g_soe_bind_check_admitted) g_soe_bind_check_admitted = admit ? 1 : 2 + (why < 0 ? 5 : why);
    if (admit) {
        CRun run = { .cpu = cpu, .which = which, .bound = l->bound, .rtl = l->rtl };
        const uint8_t entry_pb = cpu->PB;         /* a call from another bank's C leaves cpu->PB there */
        const uint16_t entry_s = cpu->S;          /* a call leaves cpu->S where the C's pushes put it: S at the RTL is this */
        CRun *outer = s_run;
        soe_regs_t r = { cpu->A, cpu->X, cpu->Y, cpu->D, cpu->DB, cpu->P };
        run.regs = &r;
        SoeCostTrace t;
        soe_cost_begin((uint32_t)cpu->PB << 16 | l->entry, cpu->D, cpu->DB, !l->m8, !l->x8, cpu->S);
        soe_cost_regs(cpu->A, cpu->X, cpu->Y, cpu->P);
        run_log(which, "enter");
        s_run = &run;
        if (setjmp(run.jb)) {                 /* left at a call: the ROM code goes on behind it */
            s_run = outer;
            segment_stat(&run);
            s_bind[which].abandoned++;
            run_log(which, "left at a call");
            return run.ret;
        }
        /* on the master clock: the walk's own count restarts at every I/O access and call (soe_cost_take) */
        run.seg_start = cpu->master_cycles;
        static uint8_t *snap;                     /* the mutation control: the C's WRAM writes are dropped */
        if (s_bind[which].mutate) { if (!snap) snap = malloc(0x20000); memcpy(snap, g_ram, 0x20000); }
        bind(&r);
        cpu->PB = entry_pb;
        soe_cost_save(&t);
        if (t.own_return && !t.done) {
            const uint32_t at = soe_cost_to_return();
            soe_cost_save(&t);
            const uint8_t op = soe_bus_rom8(at);
            t.moved_s |= t.s != entry_s || (op == 0x6B) != l->rtl;
        }
        if (t.moved_s) leave_by_rom_return(&run, &r, "return on a moved stack");   /* does not return */
        if (!t.done && !return_paired(cpu, entry_s, l->rtl, l->entry)) leave_by_rom_return(&run, &r, "return not to its host caller");
        soe_cost_end(&t);
        s_run = outer;
        if (s_bind[which].mutate) {               /* keep the stack page below S: what the asm's pushes leave there */
            const uint16_t keep = (uint16_t)(entry_s - 0x100);
            memcpy(g_ram, snap, keep);
            memcpy(g_ram + entry_s + 1, snap + entry_s + 1, 0x20000 - entry_s - 1);
        }
        const Cost c = { t.cycles, t.fetches, t.data };
        if (t.unknown_pushes) s_bind[which].unknown_push++;
        if (t.s != (uint16_t)(entry_s + (l->rtl ? 3 : 2))) {
            fprintf(stderr, "soe_bindings: %s: the walk left S $%04X, the RTL from $%04X wants $%04X (a push or pull the C and the marks disagree on)\n",
                    s_bind[which].name, t.s, entry_s, (uint16_t)(entry_s + (l->rtl ? 3 : 2)));
            abort();
        }
        take_regs(cpu, &r);
        cpu->D = r.d; cpu->DB = r.db;
        cpu->S = entry_s;
        charge(cpu, &c);
        segment_end(&run);
        segment_stat(&run);
        if (s_bind[which].mutate) cpu->A ^= 1;
        s_bind[which].c++;
        run_log(which, "done");
        return l->rtl ? leave_rtl(cpu) : leave_rts(cpu);
    }
#else
    (void)bind;
    const Leaf *l = leaf;
#endif
    return run_rom_bytes_frame(cpu, which, l->entry, l->body, NULL, l->rtl ? 3 : 2);
}
#ifdef SOE_RECONSTRUCTED_C
#define LEAF_BIND(name) name##_bind
#define LEAF_PROTO(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) void name##_bind(soe_regs r);
SOE_LEAVES(LEAF_PROTO)
#else
#define LEAF_BIND(name) NULL
#endif
#define LEAF_HELPER(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) \
    RecompReturn HleLeaf_##name(CpuState *cpu) { \
        static const Leaf l = { entry, body, rtl, m8, x8, wdb, sdb, yspan, bound }; \
        return hle_leaf(cpu, id, &l, LEAF_BIND(name)); \
    }
SOE_LEAVES(LEAF_HELPER)

#define LEAF_ROW(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) { #name, HleLeaf_##name, entry, rtl, m8, x8, wdb, sdb },
bool soe_bind_row(unsigned i, SoeBindRow *row) {
    static const SoeBindRow rows[] = { SOE_LEAVES(LEAF_ROW) };
    if (i >= sizeof rows / sizeof *rows) return false;
    *row = rows[i];
    return true;
}
#define LEAF_WHICH(id, name, entry, body, rtl, m8, x8, wdb, sdb, yspan, bound) id,
uint64_t soe_bind_longest(unsigned i) {
    static const int which[] = { SOE_LEAVES(LEAF_WHICH) };
    return i < sizeof which / sizeof *which ? s_bind[which[i]].max : 0;
}
