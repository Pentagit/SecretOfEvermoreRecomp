/*
 * $8F:D715 ai_stationary_player, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $0E STATIONARY_PLAYER — engage test against the controlled character only.
 *
 * Never moves. Engages only the character the player controls, turned toward it in one of eight directions. The
 * submerging and lunging are its animation scripts.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */
void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */

SOE_ENTRY_DB(ai_stationary_player, 0x9082D8, 0x90824B)

SOE_BIND(ai_stationary_player, 0x8FD715, RTL)
{
    SOE_AT(0xD715);
    r->a = ABSI16(r, 0x002Eu, r->y);
    soe_cmp16(r, r->a, 0x0400u);
    if ((int16_t)(r->a - 0x0400u) < 0) {
        SOE_AT(0xD766);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD71D);
    r->x = ABSI16(r, 0x0060u, r->y);
    soe_nz16(r, r->x);
    random_number_generator_bind(soe_pass(r));
    r->a &= 0x00FFu;
    soe_cmp16(r, r->a, LONG16(0x8E0015u + r->x));
    if ((int16_t)(r->a - LONG16(0x8E0015u + r->x)) >= 0) {
        SOE_AT(0xD766);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD72D);
    DP16(r, 0x06u) = LONG16(0x8E0013u + r->x);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0xD733, r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->x), ABSI16(r, 0x001Au, r->y));
    DP16(r, 0x02u) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0xD741);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xD745);
    soe_cmp16(r, r->a, DP16(r, 0x06u));
    if (r->a >= DP16(r, 0x06u)) {
        SOE_AT(0xD766);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD749);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x04u) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0xD754);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xD758);
    soe_cmp16(r, r->a, DP16(r, 0x06u));
    if (r->a >= DP16(r, 0x06u)) {
        SOE_AT(0xD766);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD75C);
    soe_call_rtl(0x80ADF0u, r);   /* face_8 */
    ABSI16(r, 0x0022u, r->y) = r->a;
    SOE_AT(0xDC1D);
    ABSI16(r, 0x0024u, r->y) = r->x;
    if (ABSI16(r, 0x0080u, r->x) != 0) {
        SOE_AT(0xDC2A);
        ABSI16(r, 0x0078u, r->y) = 7u;
        r->a = 7u;
        soe_nz16(r, r->a);
        select_attack_level_by_stamina_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xDC26);
    ABSI16(r, 0x0080u, r->x) = r->y;
    SOE_AT(0xDC2A);
    ABSI16(r, 0x0078u, r->y) = 7u;
    r->a = 7u;
    soe_nz16(r, r->a);
    select_attack_level_by_stamina_bind(soe_pass(r));
}
