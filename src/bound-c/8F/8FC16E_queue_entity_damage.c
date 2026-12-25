/*
 * $8F:C16E queue_entity_damage, RTL, 16-bit A, 16-bit X and Y.
 * Add an amount to an entity's pending damage.
 *
 * Adds the amount in A to the entity's pending-damage field at `+$76`, then sets bits `$0018` in the entity state field
 * at `+$12`. It does not itself subtract HP or create a damage-number sprite; the later damage-processing path consumes
 * the pending amount and handles those effects.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(queue_entity_damage, 0x8FC16E, RTL)
{
    SOE_AT(0xC16E);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0076u, r->y));
    ABSI16(r, 0x0076u, r->y) = r->a;
    r->a = ABSI16(r, 0x0012u, r->y) | 0x0018u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
}
