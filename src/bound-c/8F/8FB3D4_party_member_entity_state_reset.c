/*
 * $8F:B3D4 party_member_entity_state_reset (knowledge/routines/party_member_entity_state_reset.md), RTS, 16-bit A, X, Y.
 *
 * Resets motion, combat impulse, and navigation state for a party member entity (Y = $4E89 Boy or $4F37 Dog):
 * 1. Attaches animation script descriptor X via $90:817B.
 * 2. Masks status flags +$10: (& $AFBE) | $0020.
 * 3. Masks status flags +$12: & $2886.
 * 4. Masks status flags +$14: & $F6DF.
 * 5. Clears motion/impulse/knockback fields: +$24, +$80, +$36, +$38, +$88, +$8A, +$68, +$1E, +$20, +$76.
 * 6. Sets target slot +$66 = $FFFF.
 * 7. If waypoint node +$6A >= 0, releases it via $8F:9916 and saves return ($FFFF).
 * 8. If waypoint node +$6C >= 0, releases it via $8F:9916 and saves return ($FFFF).
 */

#include "soe.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */
void waypoint_node_release_bind(soe_regs r);   /* $8F:9916 */

SOE_ENTRY_DB(party_member_entity_state_reset, 0x90817B, 0x8F9916)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(party_member_entity_state_reset, 0x8FB3D4, RTS)
{
    SOE_AT(0xB3D4);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABSI16(r, 0x0010u, r->y) = (ABSI16(r, 0x0010u, r->y) & 0xAFBEu) | 0x0020u;
    ABSI16(r, 0x0012u, r->y) &= 0x2886u;
    ABSI16(r, 0x0014u, r->y) &= 0xF6DFu;
    ABSI16(r, 0x0024u, r->y) = r->d;
    ABSI16(r, 0x0080u, r->y) = r->d;
    ABSI16(r, 0x0036u, r->y) = r->d;
    ABSI16(r, 0x0038u, r->y) = r->d;
    ABSI16(r, 0x0088u, r->y) = r->d;
    ABSI16(r, 0x008Au, r->y) = r->d;
    ABSI16(r, 0x0068u, r->y) = r->d;
    ABSI16(r, 0x001Eu, r->y) = r->d;
    ABSI16(r, 0x0020u, r->y) = r->d;
    ABSI16(r, 0x0076u, r->y) = r->d;
    ABSI16(r, 0x0066u, r->y) = 0xFFFFu;
    r->a = 0xFFFFu;
    r->x = ABSI16(r, 0x006Au, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0xB420);
        waypoint_node_release_bind(soe_pass(r));
        ABSI16(r, 0x006Au, r->y) = r->a;
    }
    SOE_AT(0xB427);
    r->x = ABSI16(r, 0x006Cu, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xB433);
        return;
    }
    SOE_AT(0xB42C);
    waypoint_node_release_bind(soe_pass(r));
    ABSI16(r, 0x006Cu, r->y) = r->a;
    SOE_AT(0xB433);
}
