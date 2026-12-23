/*
 * The generated code's tables without generated code: the small pack's build (CMake: SOE_INTERPRETER_ONLY,
 * docs/small-pack.md). src/gen/dispatch_v2.c normally defines them.
 *
 * The interpreter runs the game's code from the player's ROM. Where it reaches an address our C is bound to
 * (src/soe_bindings.c, listed by tools/bindings.mts in soe_entries.inc), it enters the helper through these tables, as
 * it enters compiled code:
 *  - a call finds it in g_dispatch_table; the helper's RTS/RTL returns to the interpreter as a paired call;
 *  - any other way there (a jump, a loop's branch, a slice that starts there) finds it in g_aot_resume_table. No caller
 *    waits then, so the address the helper's RTS/RTL popped is handed back for the interpreter to go on at.
 *
 * The framework takes a build without its generated ROM certificate for one that must interpret everything, and selects
 * empty tables. soe_no_generated_code_select puts these back, under the same rule the certificate stands for: only while
 * the loaded ROM image is the verified one, byte for byte. With an image a mod patched, everything is interpreted.
 */
#include "no_generated_code.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "cpu_state.h"
#include "program_sources.h"
#include "sha256.h"
#include "snes/cart.h"
#include "snes/interp_bridge.h"
#include "snes/snes.h"
#include "snesrecomp_rom_identity.h"
#include "soe_entries.inc"

extern const char *g_last_recomp_func;

/* What a generated hle stub does around its helper. */
static RecompReturn run_helper(CpuState *cpu, RecompReturn (*helper)(CpuState *), const char *name) {
    g_last_recomp_func = name;
    RecompStackPush(name);
    cpu_take_tailcall_return_context(NULL, NULL);
    WatchdogCheck();
    const RecompReturn r = helper(cpu);
    RecompStackPop();
    return r;
}

static RecompReturn run_helper_jumped_to(CpuState *cpu, RecompReturn (*helper)(CpuState *), const char *name) {
    const uint16_t s = cpu->S;
    const RecompReturn r = run_helper(cpu, helper, name);
    if (r != RECOMP_RETURN_NORMAL) return r;
    const bool rtl = (uint16_t)(cpu->S - s) == 3;
    const uint16_t last = (uint16_t)(g_ram[(uint16_t)(s + 1)] | g_ram[(uint16_t)(s + 2)] << 8);   /* the call's last byte */
    const uint8_t bank = rtl ? g_ram[(uint16_t)(s + 3)] : cpu->PB;
    return interp_bridge_lle_yield_unwind(cpu, (uint32_t)bank << 16 | (uint16_t)(last + 1u));
}

#define ENTRY_STUBS(pc24, helper) \
    RecompReturn helper(CpuState *cpu); \
    static RecompReturn called_##helper(CpuState *cpu) { return run_helper(cpu, helper, #helper); } \
    static RecompReturn reached_##helper(CpuState *cpu) { return run_helper_jumped_to(cpu, helper, #helper); }
SOE_HLE_ENTRIES(ENTRY_STUBS)

/* The helpers check the register widths themselves, so every width leads to them. */
#define DISPATCH_ROW(pc24, helper) \
    { pc24, { called_##helper, called_##helper, called_##helper, called_##helper }, 0 },
const DispatchEntry g_dispatch_table[] = { SOE_HLE_ENTRIES(DISPATCH_ROW) };
const unsigned g_dispatch_table_count = sizeof g_dispatch_table / sizeof *g_dispatch_table;

#define RESUME_ROWS(pc24, helper) \
    { pc24, 0, reached_##helper }, { pc24, 1, reached_##helper }, { pc24, 2, reached_##helper }, { pc24, 3, reached_##helper },
const AotResumeEntry g_aot_resume_table[] = { SOE_HLE_ENTRIES(RESUME_ROWS) };
const unsigned g_aot_resume_count = sizeof g_aot_resume_table / sizeof *g_aot_resume_table;

/* one sentinel row, as the generator writes for a game without RAM routines */
const RamRoutineGuard g_ram_routine_guards[] = { { 0xFFFFFFFFu, 0u, 0u } };
const unsigned g_ram_routine_guard_count = 1u;

static bool image_is_the_verified_rom(void) {
    uint8_t digest[32];
    char hex[65];
    sha256_compute(g_snes->cart->rom, g_snes->cart->romImageSize, digest);
    for (unsigned i = 0; i < 32; i++) snprintf(hex + 2 * i, 3, "%02x", digest[i]);
    return strcmp(hex, SNESRECOMP_ROM_EXPECTED_SHA256) == 0;
}

void soe_no_generated_code_select(void) {
    static uint64_t s_generation;
    static bool s_checked, s_verified;
    const uint64_t generation = snes_loaded_image_generation();
    if (s_checked && generation == s_generation && (!s_verified || cpu_aot_resume_count())) return;
    if (!s_checked || generation != s_generation) {
        s_checked = true;
        s_generation = generation;
        s_verified = image_is_the_verified_rom();
        if (!s_verified) fprintf(stderr, "soe: the ROM image is patched: its code runs interpreted, without our C\n");
    }
    if (!s_verified) { cpu_select_interpreted_program(); return; }
    cpu_select_program(g_dispatch_table, g_dispatch_table_count, g_ram_routine_guards, g_ram_routine_guard_count);
    cpu_select_program_resumes(g_aot_resume_table, g_aot_resume_count);
}
