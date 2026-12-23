/*
 * Rules of MesenCE that snesrecomp's main lacks, applied from outside through its hooks. Each has a ticket with the
 * framework's fix (docs/snesrecomp-bugs/), and goes when the framework has the rule itself:
 * - the master clock rate of the sound CPU's timeline (apu-clock-rate.md);
 * - the display turned off part way through a line leaves the rest of that line dark (midline-display-off.md);
 * - a DMA the start of line 0 delays stops a later CPU cycle, whose length its end wait fits (dma-end-cycle-at-line-0.md);
 * - a DMA in the first cycle of an interpreted instruction does not make that instruction end earlier (nmi-after-interpreted-dma.md).
 * SOE_MESEN_RULES=<letters> keeps only the named ones, for measuring: r(ate), b(lank), d(ma), n(mi); "-" for none.
 */
#include "soe_mesen_rules.h"
#include "soe_frame_driver.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "common_rtl.h"
#include "cpu_state.h"
#include "snes/apu.h"
#include "snes/last_cycle.h"
#include "snes/ppu.h"
#include "snes/snes.h"

extern CpuState g_cpu;
extern Ppu *g_ppu;
extern Snes *g_snes;

static bool rule_on(char letter) {
    const char *only = getenv("SOE_MESEN_RULES");
    return !only || strchr(only, letter);
}

/*
 * The sound CPU's half-cycles per master clock. The framework counts 2,050,560 half-cycles in 21,477,272 clocks (bsnes),
 * MesenCE in 21,477,270. The hook gives the clock of a CPU access to a sound port; it returns the first clock whose
 * half-cycle at the framework's rate is the one MesenCE has at the true clock, so the conversion comes out exact.
 * The framework adds the access's refresh stall after the hook: it is part of the true clock and taken off again.
 */
#define HALF_CYCLES 2050560ull
#define FRAMEWORK_CLOCKS 21477272ull
#define MESEN_CLOCKS 21477270ull

static uint64_t access_clock_at_mesen_rate(uint64_t start, uint32_t lead) {
    const uint64_t stall = snes_refresh_stall(g_snes, start, lead);
    const uint64_t clock = start + lead + stall;
    const uint64_t half = clock / MESEN_CLOCKS * HALF_CYCLES + clock % MESEN_CLOCKS * HALF_CYCLES / MESEN_CLOCKS;
    const uint64_t same = half / HALF_CYCLES * FRAMEWORK_CLOCKS
                        + (half % HALF_CYCLES * FRAMEWORK_CLOCKS + HALF_CYCLES - 1) / HALF_CYCLES;
    return same - stall;
}

/*
 * Picture only. The framework replays register writes by whole lines, so a line during which the CPU turned the display
 * off was drawn to its end. The write is the instruction's last bus cycle: its end is the clock the next instruction
 * starts at. Pixel x leaves at H = 88 + 4x; MesenCE draws up to the pixel at the end of the write's cycle.
 */
#define FIRST_PIXEL_H 84u
#define PICTURE_LINES 224u

static bool s_blank_rule, s_was_blank;
static uint16_t s_dark_from[PICTURE_LINES + 1]; /* by line, 1 to 224: the first dark pixel, 0 for none */

static void note_blank(void) {
    const bool blank = PPU_forcedBlank(g_ppu);
    if (blank == s_was_blank) return;
    s_was_blank = blank;
    unsigned line, h;
    soe_frame_driver_beam_at(g_cpu.master_cycles, &line, &h);
    if (line < 1 || line > PICTURE_LINES) return;
    if (!blank) { s_dark_from[line] = 0; return; }
    if (h >= FIRST_PIXEL_H + 4u && h < FIRST_PIXEL_H + 4u * 256u) s_dark_from[line] = (uint16_t)((h - FIRST_PIXEL_H) / 4u);
}

void soe_mesen_rules_picture_drawn(void) {
    if (!s_blank_rule || !g_ppu->renderBuffer) return;
    const size_t width = 256u + g_ppu->extraLeftRight * 2u;
    for (unsigned line = 1; line <= PICTURE_LINES; line++) {
        if (!s_dark_from[line]) continue;
        const size_t from = (size_t)g_ppu->extraFrameLeft + s_dark_from[line];
        if (from < width) memset(g_ppu->renderBuffer + (size_t)(line - 1) * g_ppu->renderPitch + from * 4u, 0, (width - from) * 4u);
    }
}

void soe_mesen_rules_frame_start(void) { memset(s_dark_from, 0, sizeof s_dark_from); }

/*
 * A DMA waits one CPU cycle after its $420B write and stops the second. MesenCE's HDMA set-up event at the start of line 0
 * holds it back one or two cycles more; the framework moves the start by 6 clocks each, but fits the end wait to the cycle
 * the DMA would have stopped without the event. The game's code is fetched from FastROM, 6 clocks a cycle, as an
 * internal cycle is: only a data access can be longer, and in the cycles that can matter (the next instruction's third and
 * fourth) that is a direct page or stack access, or an absolute one.
 */
#define FAST_CYCLE 6u

static bool s_dma_rule;
static uint32_t s_pc, s_pc_before;
static struct { bool changed; uint64_t tail; } s_dma;

static uint8_t code(uint32_t pc24, unsigned i) { return snes_read(g_snes, (pc24 & 0xFF0000u) | (uint16_t)(pc24 + i)); }
static bool in_rom(uint32_t pc24) { return (pc24 & 0x400000u) || (pc24 & 0x8000u); }

/* The bytes of an instruction that stores to $420B, 0 for any other. */
static unsigned dma_store_length(uint32_t pc24) {
    if (!in_rom(pc24)) return 0;
    const uint8_t op = code(pc24, 0);
    if (op != 0x8C && op != 0x8D && op != 0x8E && op != 0x8F && op != 0x9C) return 0;
    return code(pc24, 1) == 0x0B && code(pc24, 2) == 0x42 ? (op == 0x8F ? 4u : 3u) : 0u;
}

/* The instruction after the write: the driver's hook has named it already, or still the store itself. */
static uint32_t instruction_after_write(void) {
    const unsigned before = dma_store_length(s_pc_before), now = dma_store_length(s_pc);
    if (before && s_pc == s_pc_before + before) return s_pc;
    return now ? s_pc + now : 0;
}

/* The length of cycle `n` (0: the opcode fetch; up to 3) of the instruction at pc24, before it runs. */
static unsigned cycle_clocks(uint32_t pc24, unsigned n) {
    const uint8_t op = code(pc24, 0), low = op & 0x0F;
    const bool indexed = op & 0x10, page_aligned = !(g_cpu.D & 0xFF);
    switch (op) {
        case 0x08: case 0x0B: case 0x48: case 0x4B: case 0x5A: case 0x8B: case 0xDA: /* pushes */
            return n == 2 ? 8u : FAST_CYCLE;
        case 0x28: case 0x2B: case 0x68: case 0x6B: case 0x60: case 0x7A: case 0xAB: case 0xFA: /* pulls, returns */
            return n == 3 ? 8u : FAST_CYCLE;
        case 0x20: case 0x22: case 0x4C: case 0x5C: case 0x54: case 0x44: case 0x80: case 0x82: /* no data in the first four */
            return FAST_CYCLE;
    }
    if (low >= 0x0C && !indexed && n == 3 && low != 0x0F) /* absolute */
        return snes_last_cycle_clocks(pc24, pc24);
    if (low >= 0x04 && low <= 0x07 && !indexed) { /* direct page: an internal cycle first when D is not page aligned */
        if (n == (page_aligned ? 2u : 3u)) return 8u;
        const bool changes_memory = low == 0x06 && (op < 0x80 || op >= 0xC0);
        const bool wide = low == 0x04 || op == 0x86 || op == 0xA6 ? !g_cpu.x_flag : !g_cpu.m_flag;
        if (n == 3 && page_aligned && (wide || low == 0x07) && (!changes_memory || wide)) return 8u;
    }
    return FAST_CYCLE;
}

uint64_t soe_mesen_rules_dma_start(Snes *snes, uint64_t clocks) {
    s_dma.changed = false;
    if (!s_dma_rule || clocks != snes->dmaStartup) return clocks;
    const uint64_t next = g_cpu.master_cycles; /* where the instruction after the write starts */
    const uint64_t delay = snes->dmaGrantClock - next - FAST_CYCLE;
    if (delay != FAST_CYCLE && delay != 2u * FAST_CYCLE) return clocks;
    const uint32_t pc = instruction_after_write();
    if (!pc || !in_rom(pc)) return clocks;
    const unsigned stopped = 1u + (unsigned)(delay / FAST_CYCLE);
    uint64_t start = next;
    for (unsigned i = 0; i < stopped; i++) start += cycle_clocks(pc, i);
    const uint64_t body = snes->dmaMaster - snes->dmaStartup - snes->dmaTail;
    uint64_t startup;
    (void)snes_dma_halt_clocks(start, body, cycle_clocks(pc, stopped), &startup, &s_dma.tail);
    s_dma.changed = true;
    g_snes_dma_charged += startup - clocks;
    return startup;
}

uint64_t soe_mesen_rules_dma_tail(uint64_t clocks) {
    if (!s_dma.changed) return clocks;
    s_dma.changed = false;
    g_snes_dma_charged += s_dma.tail - clocks;
    return s_dma.tail;
}

/*
 * The driver takes the NMI (or IRQ) after the last instruction only when that one's last cycle started late enough, and
 * takes off the clocks of a DMA charged since the instruction was reported, as those of its own $420B write. The
 * interpreter reports an instruction before its opcode fetch, and a DMA still pending then runs in that fetch: it comes
 * before the instruction's last cycle, so nothing may be taken off. Compiled code reports after the fetch, and bound C runs
 * a DMA inside its write: neither has one pending here.
 */
static bool s_nmi_rule, s_dma_was_pending;
static uint64_t s_dma_charged_before;

void soe_mesen_rules_slice_end(void) {
    if (s_nmi_rule && s_dma_was_pending) g_snes_dma_charged = s_dma_charged_before;
    s_dma_was_pending = false;
}

void soe_mesen_rules_instruction(uint32_t pc24) {
    s_pc_before = s_pc;
    s_pc = pc24;
    s_dma_was_pending = g_cpu_dma_pending != 0;
    s_dma_charged_before = g_snes_dma_charged;
    if (s_blank_rule) note_blank();
}

void soe_mesen_rules_install(void) {
    static bool s_installed;
    if (s_installed) return;
    s_installed = true;
    s_blank_rule = rule_on('b');
    s_dma_rule = rule_on('d');
    s_nmi_rule = rule_on('n');
    s_was_blank = PPU_forcedBlank(g_ppu);
    if (rule_on('r') && apu_reference_mesen()) RtlSetCpuAccessClockHook(access_clock_at_mesen_rate);
}
