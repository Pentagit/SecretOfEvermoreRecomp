/*
 * $91:9A94 spell_projectile_spawn_and_velocity_init, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy spell projectile spawn and initial velocity vector init.
 *
 * Initializes a newly cast alchemy spell projectile, assigning launch origin coordinates, initial velocity vectors,
 * trajectory jitter, and lifetime duration.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(spell_projectile_spawn_and_velocity_init, 0x9197BD, 0x8EDF85, 0x8EDF9F)

SOE_BIND(spell_projectile_spawn_and_velocity_init, 0x919A94, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;

    SOE_AT(0x9A94);
    ABSI16(r, 0x0054u, r->y) = 0xFFFFu;
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x9A9D, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x000Cu);
    ABSI16(r, 0x0014u, r->y) = r->a;
    ABSI16(r, 0x0040u, r->y) = LONG16(0x910002u + r->x);
    saved_a = LONG16(0x910004u + r->x);
    SOE_PUSH(0x9AB0, saved_a);
    saved_a_2 = LONG16(0x910006u + r->x);
    SOE_PUSH(0x9AB5, saved_a_2);
    saved_a_3 = LONG16(0x910008u + r->x);
    SOE_PUSH(0x9ABA, saved_a_3);
    r->a = LONG16(0x91000Au + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9197BDu, r);   /* alchemy_projectile_slot_init */
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0x9AC4, r->x);
    ABSI16(r, 0x0048u, r->y) = ABSI16(r, 0x001Au, r->x);
    r->a = ABSI16(r, 0x001Cu, r->x);
    ABSI16(r, 0x004Au, r->y) = r->a;
    soe_nz16(r, r->a);
    random_number_generator_bind(soe_pass(r));
    r->a &= 0x00FFu;
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x9ADE);
        r->a |= 0xFF00u;
    }
    SOE_AT(0x9AE1);
    ABSI16(r, 0x0042u, r->y) = r->a;
    r->x = ABSI16(r, 0x002Eu, r->y);
    SOE_LOAD(0x9AE4, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0048u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x004Au, r->y));
    DP16(r, 0x04u) = r->a;
    soe_call_rtl(0x80AEACu, r);   /* math_vector_2d_angle_and_distance_calc */
    ABSI16(r, 0x0046u, r->y) = r->a;
    soe_call_rtl(0x8EDF85u, r);   /* entity_pool_check_any_active_entities */
    ABSI16(r, 0x004Cu, r->y) = r->x;
    r->a = ABSI16(r, 0x0042u, r->y);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EDF9Fu, r);   /* entity_init_bounding_box_and_active_flag */
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0042u, r->y), ABSI16(r, 0x0046u, r->y));
    ABSI16(r, 0x0044u, r->y) = r->a;
    ABSI16(r, 0x0004u, r->x) = saved_a_3;
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = saved_a_2;
    ABSI16(r, 0x0002u, r->x) = saved_a;
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
