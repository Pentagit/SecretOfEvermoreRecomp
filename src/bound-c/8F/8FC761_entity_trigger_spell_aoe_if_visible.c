/*
 * $8F:C761 entity_trigger_spell_aoe_if_visible, RTS, 16-bit A, 16-bit X and Y.
 * Trigger spell multi-target AoE if target entity is visible.
 *
 * Checks entity visibility and sprite depth via `entity_sprite_depth` (`$8F:C773`). If non-zero, loads spell target slot
 * `+$86,Y` into X and invokes `spell_multi_target_aoe_dispatcher` (`$8F:C86C`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_sprite_depth_bind(soe_regs r);   /* $8F:C773 */

SOE_ENTRY_DB(entity_trigger_spell_aoe_if_visible, 0x8FC773, 0x8FC86C)

SOE_BIND(entity_trigger_spell_aoe_if_visible, 0x8FC761, RTS)
{
    SOE_AT(0xC761);
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    entity_sprite_depth_bind(soe_pass(r));
    if (r->p & SOE_Z) {
        SOE_AT(0xC772);
        return;
    }
    SOE_AT(0xC769);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0086u, r->y);
    soe_nz16(r, r->x);
    soe_call_rtl(0x8FC86Cu, r);   /* spell_multi_target_aoe_dispatcher */
    SOE_AT(0xC772);
}
