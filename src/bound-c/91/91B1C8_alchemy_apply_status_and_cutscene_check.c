/*
 * $91:B1C8 alchemy_apply_status_and_cutscene_check, RTS, 16-bit A, 16-bit X and Y.
 * Apply status effect and enqueue cutscene event script.
 *
 * Applies status effect `$40` via `func_91B9A7`. Checks lock flag `$15D2`; if clear, enqueues cutscene event script
 * `$91:B1FC` via `cutscene_script_enqueue` (`$8C:C521`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_BIND(alchemy_apply_status_and_cutscene_check, 0x91B1C8, RTS)
{
    SOE_AT(0xB1C8);
    r->x = 0x0040u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xB1E3);
        return;
    }
    SOE_AT(0xB1D5);
    DP16(r, 0x22u) = 0xB1FCu;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    SOE_AT(0xB1E3);
}
