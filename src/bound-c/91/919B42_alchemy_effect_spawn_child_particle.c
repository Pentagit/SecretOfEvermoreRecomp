/*
 * $91:9B42 alchemy_effect_spawn_child_particle, RTS, 16-bit A, 16-bit X and Y.
 * Spawn child particle emitter from effect bytecode script.
 *
 * Advances script PC `+$14,Y` by 4 bytes. Reads child particle configuration index from `$91:0002,X` into X and
 * initializes child particle emitter via `func_9197BD` (`$91:97BD`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_effect_spawn_child_particle, 0x9197BD)

SOE_BIND(alchemy_effect_spawn_child_particle, 0x919B42, RTS)
{
    SOE_AT(0x9B42);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x9B45, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->a = LONG16(0x910002u + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9197BDu, r);   /* alchemy_projectile_slot_init */
    soe_carry(r, false);
}
