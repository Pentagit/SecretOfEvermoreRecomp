/*
 * $91:B621 entity_apply_strike_if_not_moving, RTS, 16-bit A, 16-bit X and Y.
 * Grounded entity strike and status proc applicator.
 *
 * Applies strike damage or status effect buildup to entity `Y` only if the entity is not actively moving along a
 * waypoint path (flag bit `$0020` on `+$10,Y` is clear). Forwards amount `$12` to
 * `entity_add_pending_damage_or_status_proc` (`$8F:C143`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_add_pending_damage_or_status_proc_bind(soe_regs r);   /* $8F:C143 */

SOE_ENTRY_DB(entity_apply_strike_if_not_moving, 0x8FC143)

SOE_BIND(entity_apply_strike_if_not_moving, 0x91B621, RTS)
{
    SOE_AT(0xB621);
    DP16(r, 0x12u) = r->a;
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0020u);
    if ((r->a & 0x0020u) != 0) {
        SOE_AT(0xB631);
        return;
    }
    SOE_AT(0xB62B);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    entity_add_pending_damage_or_status_proc_bind(soe_pass(r));
    SOE_AT(0xB631);
}
