/*
 * $8C:E5A1 switch_active_character, RTS, 16-bit A, 16-bit X and Y.
 * Switch the active character when requested.
 *
 * Handler of script opcode 0x98. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/98.md`, served at `soe://rom/assets/scripts/opcodes/98.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(switch_active_character, 0x8CEA43, 0x8CF1A7)

SOE_BIND(switch_active_character, 0x8CE5A1, RTS)
{
    SOE_AT(0xE5A1);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    soe_cmp16(r, r->a, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
    if (r->a == ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0xE5AE);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE5AA);
    soe_call_rtl(0x8CF1A7u, r);   /* character_swap_palette_flash_and_camera_retarget */
    SOE_AT(0xE5AE);
    soe_carry(r, true);
}
