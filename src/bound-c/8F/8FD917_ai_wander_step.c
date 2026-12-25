/*
 * $8F:D917 ai_wander_step (RTL), 16-bit A and X; Y = the entity record (DB-relative).
 *
 * Releases the entity's waypoint node (rec[$6A], when not negative), then steps a two-state wander timer:
 * rec[$78] = 4 (pause) or 5 (walk), rec[$7A] = the frame ($0B19) the state ends. While the timer runs it returns
 * with the flags of CMP $0B19. When a pause ends: walk (state 5, a random direction & $0C into rec[$22], a time of
 * 30 + ($0134 & $3F) + carry) and the walk animation (JML $90:824B). When a walk ends: pause (state 4, 20 + rng & $7F
 * + carry) and the default action animation (JML $90:828E). Any other state starts a walk at once.
 */

#include "soe.h"
#include "soe_ram.h"

void waypoint_node_release_bind(soe_regs r);   /* $8F:9916 */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */

SOE_ENTRY_DB(ai_wander_step, 0x8F9916, 0x90828E, 0x90824B)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(ai_wander_step, 0x8FD917, RTL)
{
    SOE_AT(0xD917);
    r->x = ABSI16(r, 0x006Au, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0xD91C);
        waypoint_node_release_bind(soe_pass(r));
        ABSI16(r, 0x006Au, r->y) = r->a;
    }
    SOE_AT(0xD923);
    r->a = ABSI16(r, 0x0078u, r->y);
    if (r->a == 4u) {
        SOE_AT(0xD939);
        r->a = ABSI16(r, 0x007Au, r->y);
        soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
        if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) >= 0) {
            SOE_AT(0xD941);
            return;
        }
    } else {
        SOE_AT(0xD92B);
        soe_cmp16(r, r->a, 5u);
        if (r->a == 5u) {
            SOE_AT(0xD942);
            r->a = ABSI16(r, 0x007Au, r->y);
            soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
            if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) < 0) {
                SOE_AT(0xD94B);
                ABSI16(r, 0x0078u, r->y) = 4u;
                r->a = 4u;
                soe_nz16(r, r->a);
                random_number_generator_bind(soe_pass(r));
                r->a = soe_adc16(r, r->a & 0x007Fu, 0x0014u);
                r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                ABSI16(r, 0x007Au, r->y) = r->a;
                entity_start_default_action_anim_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xD94A);
            return;
        }
        SOE_AT(0xD930);
        ABSI16(r, 0x007Au, r->y) = 0u;
    }
    SOE_AT(0xD965);
    ABSI16(r, 0x0078u, r->y) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    random_number_generator_bind(soe_pass(r));
    ABSI16(r, 0x0022u, r->y) = r->a & 0x000Cu;
    r->a = soe_adc16(r, ABS16(r, RNG_SEED_0_ADDR + 1u) & 0x003Fu, 0x001Eu);
    r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
    ABSI16(r, 0x007Au, r->y) = r->a;
    entity_anim_set_walk_bind(soe_pass(r));
}
