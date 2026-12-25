/*
 * $8C:DB25 freeze_boy_and_dog (knowledge/routines/freeze_boy_and_dog.md), RTS, 16-bit A, X, Y.
 *
 * Loads $0003 into A (selecting both the boy and dog bits) and falls into the shared
 * party-freeze body at $8C:DB31, which calls $8F:CD78 (entity_freeze_immobilize) on
 * the boy ($4E89) and dog ($4F37) entities and returns with carry set.
 */

#include "soe.h"

void entity_freeze_immobilize_bind(soe_regs r);   /* $8F:CD78 */

SOE_ENTRY_DB(freeze_characters, 0x8FCD78)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(freeze_characters, 0x8CDB31, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;

    SOE_AT(0xDB31);
    if ((r->a & 8u) != 0) {
        SOE_AT(0xDB36);
        r->x = DP16(r, 0x7Eu);
        r->y = ABSI16(r, 0x000Du, r->x);
        soe_nz16(r, r->y);
        if (r->y != 0) {
            SOE_AT(0xDB3D);
            saved_a = r->a;
            SOE_PUSH(0xDB3D, saved_a);
            DP16(r, 0x4Cu) = r->y;
            entity_freeze_immobilize_bind(soe_pass(r));
            r->a = saved_a;
            soe_nz16(r, r->a);
        }
    }
    SOE_AT(0xDB45);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xDB4A);
        saved_a_2 = r->a;
        SOE_PUSH(0xDB4A, saved_a_2);
        DP16(r, 0x4Cu) = 0x4E89u;
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        entity_freeze_immobilize_bind(soe_pass(r));
        r->a = saved_a_2;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xDB55);
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) == 0) {
        SOE_AT(0xDB65);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xDB5A);
    saved_a_3 = r->a;
    SOE_PUSH(0xDB5A, saved_a_3);
    DP16(r, 0x4Cu) = 0x4F37u;
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    entity_freeze_immobilize_bind(soe_pass(r));
    r->a = saved_a_3;
    soe_nz16(r, r->a);
    SOE_AT(0xDB65);
    soe_carry(r, true);
}

SOE_BIND(freeze_boy_and_dog, 0x8CDB25, RTS)
{
    SOE_AT(0xDB25);
    r->a = 0x0003;
    freeze_characters_bind(r);
}
