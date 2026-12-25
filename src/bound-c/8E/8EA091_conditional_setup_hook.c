/*
 * $8E:A091 conditional_setup_hook, RTL, 16-bit A, 16-bit X and Y.
 * Conditional setup hook.
 *
 * This hook is called from `$8E:E520` and `$8E:E53F`. It returns when `$0106` bit `$0080` is set, when the 16-bit
 * compare against `$0008` takes the negative branch, or when `$05A9` bit `$0001` is set. Otherwise it calls `$8C:C543`,
 * `$8E:A0B3`, and `$8C:C55D` in that order. Clean C reconstruction: `reconstructed-c/8E/8EA091_conditional_setup.c`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */

SOE_ENTRY_DB(conditional_setup_hook, 0x8EA0B3)

SOE_BIND(conditional_setup_hook, 0x8EA091, RTL)
{
    SOE_AT(0xA091);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xA0B2);
        return;
    }
    SOE_AT(0xA099);
    soe_cmp16(r, r->a, 8u);
    if ((int16_t)(r->a - 8u) < 0) {
        SOE_AT(0xA0B2);
        return;
    }
    SOE_AT(0xA09E);
    r->a = ABS16(r, RING_MENU_STATUS_FLAGS_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xA0B2);
        return;
    }
    SOE_AT(0xA0A6);
    cutscene_pause_activate_bind(soe_pass(r));
    soe_call_rtl(0x8EA0B3u, r);   /* shopkeeper_dialogue_window_init */
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    SOE_AT(0xA0B2);
}
