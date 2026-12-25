/*
 * $8F:D380 ai_pursue_player, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $18 PURSUE_PLAYER — walk at the controlled character when charged, away otherwise.
 *
 * Hurts only by contact (its walk's `mode $8004`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void particle_emitter_bind_entity_coordinates_bind(soe_regs r);   /* $8F:A78A */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_regs r);   /* $8F:AB92 */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */
void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(ai_pursue_player, 0x8F9877, 0x8FA78A, 0x8F9C24, 0x90824B, 0x8FAB92, 0x90811B, 0x8F98FE, 0x8F9DBD)

SOE_BIND(ai_pursue_player, 0x8FD380, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xD380);
    ABSI16(r, 0x0024u, r->y) = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    soe_cmp16(r, ABSI16(r, 0x002Eu, r->y), 0x0400u);
    if (ABSI16(r, 0x002Eu, r->y) < 0x0400u) {
        SOE_AT(0xD391);
        SOE_AT(0xDBCC);
        r->a = ABSI16(r, 0x0078u, r->y);
        soe_cmp16(r, r->a, 3u);
        if (r->a == 3u) {
            SOE_AT(0xDBD4);
            r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 1u);
            if ((r->a & 1u) == 0) {
                SOE_AT(0xDBDC);
                r->x = ABSI16(r, 0x0060u, r->y);
                SOE_LOAD(0xDBDC, r->x);
                r->a = LONG16(0x8E0034u + r->x);
                r->x = r->a;
                soe_nz16(r, r->x);
                entity_set_flag_0040_bind(soe_pass(r));
                return;
            }
        }
        SOE_AT(0xDBE8);
        multipart_child_free_primary_bind(soe_pass(r));
        ABSI16(r, 0x0078u, r->y) = 3u;
        r->x = ABSI16(r, 0x0024u, r->y);
        SOE_LOAD(0xDBF2, r->x);
        r->a = ABSI16(r, 0x001Cu, r->x);
        r->x = ABSI16(r, 0x001Au, r->x);
        r->y = DP16(r, 0x4Cu);
        soe_nz16(r, r->y);
        entity_cardinal_facing_direction_resolve_bind(soe_pass(r));
        random_number_generator_bind(soe_pass(r));
        r->x = r->a & 0x003Eu;
        SOE_LOAD(0xDC08, r->x);
        r->a = soe_adc16(r, ROM16(0x8FDB4Cu + r->x), ABSI16(r, 0x0022u, r->y));
        r->a = (r->a ^ 8u) & 0x000Eu;
        ABSI16(r, 0x0022u, r->y) = r->a;
        soe_nz16(r, r->a);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD38E);
    SOE_AT(0xDA6D);
    ABSI16(r, 0x0078u, r->y) = 8u;
    r->x = ABSI16(r, 0x0024u, r->y);
    saved_x = r->x;
    SOE_PUSH(0xDA76, saved_x);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0400u);
    if ((r->a & 0x0400u) == 0) {
        SOE_AT(0xDA7F);
        multipart_child_get_or_create_primary_bind(soe_pass(r));
        if (!(r->p & SOE_N)) {
            SOE_AT(0xDA85);
            r->y = saved_x;
            soe_nz16(r, r->y);
            particle_emitter_bind_entity_coordinates_bind(soe_pass(r));
            soe_call_rtl(0x8F9C24u, r);   /* companion_waypoint_prune_and_steer */
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xDA92);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, saved_x);
    r->a = ABSI16(r, 0x001Cu, saved_x);
    DP16(r, 0x48u) = r->a;
    r->x = saved_x;
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->a);
    companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_pass(r));
    entity_anim_set_walk_bind(soe_pass(r));
}
