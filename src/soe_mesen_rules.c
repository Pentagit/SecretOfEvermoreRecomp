/*
 * Rules of MesenCE that snesrecomp's main lacks, applied from outside through its hooks. Each has a ticket with the
 * framework's fix (docs/snesrecomp-bugs/), and goes when the framework has the rule itself:
 * - the master clock rate of the sound CPU's timeline (apu-clock-rate.md);
 * - the display turned off part way through a line leaves the rest of that line dark (midline-display-off.md).
 * SOE_MESEN_RULES=<letters> keeps only the named ones, for measuring: r(ate), b(lank); "-" for none.
 */
#include "soe_mesen_rules.h"
#include "soe_frame_driver.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "common_rtl.h"
#include "cpu_state.h"
#include "snes/apu.h"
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

void soe_mesen_rules_instruction(void) {
    if (s_blank_rule) note_blank();
}

void soe_mesen_rules_install(void) {
    static bool s_installed;
    if (s_installed) return;
    s_installed = true;
    s_blank_rule = rule_on('b');
    s_was_blank = PPU_forcedBlank(g_ppu);
    if (rule_on('r') && apu_reference_mesen()) RtlSetCpuAccessClockHook(access_clock_at_mesen_rate);
}
