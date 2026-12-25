/*
 * $91:A0B2 alchemy_particle_spawn_from_table_record, RTS, 16-bit A, 16-bit X and Y.
 * Spawn alchemy particle emitter from 14-byte table descriptor.
 *
 * Spawns particle emitter from 14-byte configuration table at `$91:0000,X`. Sets target link `+$2C,Y`, unpacks
 * trajectory vectors and lifetime parameters into `+$16,Y..+$1E,Y`, and calls initializer `func_9197BD` (`$91:97BD`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_particle_spawn_from_table_record, 0x9197BD)

SOE_BIND(alchemy_particle_spawn_from_table_record, 0x91A0B2, RTS)
{
    SOE_AT(0xA0B2);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xA0B5, r->x);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(r->a + 0x000Eu);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABSI16(r, 0x002Cu, r->y) = r->a;
    ABSI16(r, 0x0016u, r->y) = LONG16(0x910004u + r->x);
    ABSI16(r, 0x0018u, r->y) = LONG16(0x910006u + r->x);
    ABSI16(r, 0x001Au, r->y) = LONG16(0x910008u + r->x);
    ABSI16(r, 0x001Cu, r->y) = LONG16(0x91000Au + r->x);
    ABSI16(r, 0x001Eu, r->y) = LONG16(0x91000Cu + r->x);
    ABSI16(r, 0x0020u, r->y) = r->d;
    ABSI16(r, 0x0022u, r->y) = r->d;
    ABSI16(r, 0x0024u, r->y) = r->d;
    r->a = LONG16(0x910002u + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9197BDu, r);   /* alchemy_projectile_slot_init */
    soe_carry(r, false);
}
