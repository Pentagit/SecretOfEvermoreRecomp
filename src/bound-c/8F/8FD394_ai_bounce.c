/*
 * $8F:D394 ai_bounce, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $14 BOUNCE — keep walking, turn at obstacles; never attacks.
 *
 * Rimsala drifts around the room. Its damage comes from the contact bits of its walk (`mode $4000`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */

SOE_ENTRY_DB(ai_bounce, 0x90824B)

SOE_BIND(ai_bounce, 0x8FD394, RTL)
{
    uint16_t saved_a;

    SOE_AT(0xD394);
    r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 3u);
    if ((r->a & 3u) == 0) {
        SOE_AT(0xD3D8);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD39C);
    soe_carry(r, (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) & 1u) != 0);
    ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) >>= 1;
    soe_nz16(r, ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR));
    if (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) == 0) {
        SOE_AT(0xD3A1);
        saved_a = r->a;
        SOE_PUSH(0xD3A1, saved_a);
        random_number_generator_bind(soe_pass(r));
        soe_carry(r, true);
        r->a = soe_ror16(r, r->a);
        ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) = r->a;
        r->a = saved_a;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xD3AC);
    if (r->p & SOE_C) {
        SOE_AT(0xD3CE);
        random_number_generator_bind(soe_pass(r));
        r->a &= 0x000Eu;
        ABSI16(r, 0x0022u, r->y) = r->a;
        soe_nz16(r, r->a);
        SOE_AT(0xD3D8);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD3AE);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x001Au, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x04u) = r->a;
    soe_call_rtl(0x80ADF0u, r);   /* face_8 */
    ABSI16(r, 0x0022u, r->y) = r->a;
    entity_anim_set_walk_bind(soe_pass(r));
}
