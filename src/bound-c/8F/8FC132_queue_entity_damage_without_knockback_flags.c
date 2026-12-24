/*
 * $8F:C132 queue_entity_damage_without_knockback_flags, RTL, 16-bit A, 16-bit X and Y.
 * Accumulate queued entity damage and assert minor hit reaction flag $08.
 *
 * Adds damage value in A to queued entity damage accumulator `+$76,Y` and sets minor hit reaction flag `$08` into status
 * byte `+$12,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(queue_entity_damage_without_knockback_flags, 0x8FC132, RTL)
{
    SOE_AT(0xC132);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0076u, r->y));
    ABSI16(r, 0x0076u, r->y) = r->a;
    r->a = ABSI16(r, 0x0012u, r->y) | 8u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
}
