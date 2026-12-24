/*
 * $91:C5AE alchemy_vfx_spawn_particle_with_palette, RTS, 16-bit A, 16-bit X and Y.
 * Spawn alchemy particle emitter with bound CGRAM palette index.
 *
 * Advances script PC `+$14,Y` by 8 bytes. Reads 3 particle coordinate/velocity words from `$91:0002,X..$91:0006,X` into
 * `<$04..$08>`, sets palette index `<$02>` from `+$0C,Y`, and calls particle emitter `func_90D506` (`$90:D506`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_spawn_particle_with_palette, 0x91C5AE, RTS)
{
    SOE_AT(0xC5AE);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xC5B1, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 8u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    DP16(r, 0x04u) = LONG16(0x910002u + r->x);
    DP16(r, 0x06u) = LONG16(0x910004u + r->x);
    DP16(r, 0x08u) = LONG16(0x910006u + r->x);
    r->a = ABSI16(r, 0x000Cu, r->y);
    DP16(r, 0x02u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90D506u, r);   /* particle_emitter_bind_flags_and_launch */
    soe_carry(r, false);
}
