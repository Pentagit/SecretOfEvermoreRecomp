/*
 * $90:DCA4 spawn_projectile, RTL, 16-bit A, 16-bit X and Y.
 * Spawn projectile.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spawn_projectile, 0x90DC35)

SOE_BIND(spawn_projectile, 0x90DCA4, RTL)
{
    SOE_AT(0xDCA4);
    soe_call_rts(0x90DC35u, r);   /* projectile_entity_slot_allocate_and_init */
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDCA7, r->x);
    ABSI16(r, 0x001Eu, r->y) = LONG16(0x900010u + r->x);
    ABSI16(r, 0x0026u, r->y) = LONG16(0x90000Cu + r->x);
    r->a = LONG16(0x900008u + r->x);
    r->x = r->a;
    SOE_LOAD(0xDCBB, r->x);
    soe_nz16(r, r->x);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0xD967u + r->x)), r);
}
