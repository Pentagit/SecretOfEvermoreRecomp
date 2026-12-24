/*
 * $91:A841 alchemy_cutscene_script_enqueue_with_anim_check, RTS, 16-bit A, 16-bit X and Y.
 * Validate entity animation state and enqueue alchemy cutscene script.
 *
 * Validates entity `$4E89` animation script `$5836` via `func_908139`. Sets cutscene script pointer to `$91:A867` in
 * `<$22..$24>`, enqueues execution via `cutscene_script_enqueue` (`$8C:C521`), and advances bytecode PC `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_check_script_ref_matches_bind(soe_regs r);   /* $90:8139 */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_ENTRY_DB(alchemy_cutscene_script_enqueue_with_anim_check, 0x908139)

SOE_BIND(alchemy_cutscene_script_enqueue_with_anim_check, 0x91A841, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA841);
    saved_y = r->y;
    DP16(r, 0x6Cu) = r->y;
    r->x = 0x5836u;
    r->y = 0x4E89u;
    soe_nz16(r, r->x);
    anim_record_check_script_ref_matches_bind(soe_pass(r));
    DP16(r, 0x22u) = 0xA867u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
