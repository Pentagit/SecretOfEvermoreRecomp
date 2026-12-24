/*
 * Alchemy effect slots ($7E:3364, 8 of 64 bytes), 16-bit A, X, Y: small routines and opcodes that keep one going (knowledge
 * entries of these names). A slot's word + $14 is its script position in bank $91, 0 = free; + $12 where the script started.
 *   $91:973E alchemy_effect_slot_set_timer, RTL    starts effect X in slot Y: both words from the table $91:80A6;
 *   $91:9759 alloc_anim_alchemy_slot, RTL          Y = the first free slot, 0 when all are taken;
 *   $91:9B5C alchemy_effect_slot_deactivate, RTS   the opcode that ends an effect: position 0, C = 0 (no next opcode now).
 */

#include "soe.h"

#define SLOTS          0x3364u
#define SLOTS_END      0x3564u
#define SLOT_BYTES     0x0040u
#define SLOT_START     0x12u
#define SLOT_POSITION  0x14u
#define EFFECT_SCRIPTS 0x9180A6u

SOE_OWN_DB(alchemy_effect_slot_set_timer)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(alchemy_effect_slot_set_timer, 0x91973E, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x973E);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = ROM16(0x9180A6u + r->x);
    RAM16(0x0012u + r->y) = r->a;
    RAM16(0x0014u + r->y) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}

SOE_OWN_DB(alloc_anim_alchemy_slot)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(alloc_anim_alchemy_slot, 0x919759, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x9759);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = 0x3364u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9762, r);
        r->a = RAM16(0x0014u + r->y);
        if (r->a == 0) {
            SOE_AT(0x9775);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0x9767);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0040u);
        r->y = r->a;
        soe_cmp16(r, r->a, 0x3564u);
        if ((int16_t)(r->a - 0x3564u) >= 0) {
            break;
        }
    }
    SOE_AT(0x9772);
    r->y = 0u;
    SOE_AT(0x9775);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}

SOE_BIND(alchemy_effect_slot_deactivate, 0x919B5C, RTS)
{
    SOE_AT(0x9B5C);
    r->a = r->d;                                            /* TDC: 0 */
    soe_nz16(r, r->a);
    ABSI16(r, SLOT_POSITION, r->y) = r->a;
    soe_carry(r, false);
}
