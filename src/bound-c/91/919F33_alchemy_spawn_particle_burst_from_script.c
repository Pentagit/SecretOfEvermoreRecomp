/*
 * $91:9F33 alchemy_spawn_particle_burst_from_script, RTS, 16-bit A, 16-bit X and Y.
 * Spawn multi-particle burst configured by script parameters.
 *
 * Advances effect script PC `+$14,Y` by 10 bytes. Reads 5 configuration words from `$91:0002,X..$91:0008,X` into
 * parameters `<$02..$0A>`, and spawns particle burst via `func_90D408` (`$90:D408`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_spawn_particle_burst_from_script, 0x919F33, RTS)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0x9F33);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x9F36, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x000Au);
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    DP16(r, 0x02u) = LONG16(0x910002u + r->x);
    DP16(r, 0x04u) = 0x0090u;
    DP16(r, 0x06u) = LONG16(0x910004u + r->x);
    DP16(r, 0x08u) = LONG16(0x910006u + r->x);
    saved_a = DP16(r, 0x0Au);
    SOE_PUSH(0x9F58, saved_a);
    r->a = LONG16(0x910008u + r->x);
    DP16(r, 0x0Au) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90D408u, r);   /* fog_particle_emitter_config */
    DP16(r, 0x0Au) = saved_a;
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, false);
}
