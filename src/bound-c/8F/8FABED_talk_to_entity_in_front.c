/*
 * $8F:ABED talk_to_entity_in_front, RTS, 16-bit A, 16-bit X and Y.
 * Talk: find the talkable entity in front of the acting character and start its script.
 *
 * The talk search, run for the acting character (`ENTITY`): a point a little in front of it (by its facing) is tested
 * against every entity in the list from `$3DDF`; the first one flagged talkable (bit `$0040` of `+$68`), less than 33 px
 * from that point and on the same level, gets its position copied to the words the step-on code also fills
 * (`$2421`..`$2427`) and its event script started. Returns carry clear when it started one, carry set when nobody is
 * there.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(talk_to_entity_in_front)

SOE_ENTRY_DB(talk_to_entity_in_front, 0x8CCE4D)

SOE_BIND(talk_to_entity_in_front, 0x8FABED, RTS)
{
    uint16_t before;

    SOE_AT(0xABED);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0022u, r->y);
    SOE_LOAD(0xABEF, r->x);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + ROM16(0x8FAC63u + r->x));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), ROM16(0x8FAC73u + r->x));
    DP16(r, 0x48u) = r->a;
    r->a = ABSI16(r, 0x0018u, r->y);
    DP16(r, 0x44u) = r->a;
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xAC0E, r);
        r->a = ABSI16(r, 0x0068u, r->y);
        if ((r->a & 0x0040u) != 0) {
            SOE_AT(0xAC16);
            soe_carry(r, true);
            r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x48u));
            soe_cmp16(r, r->a, 0x0021u);
            if (r->a < 0x0021u) {
                SOE_AT(0xAC21);
                soe_carry(r, true);
                r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x46u));
                soe_cmp16(r, r->a, 0x0021u);
                if (r->a < 0x0021u) {
                    SOE_AT(0xAC2C);
                    r->a = ABSI16(r, 0x0018u, r->y);
                    soe_cmp16(r, r->a, DP16(r, 0x44u));
                    if (r->a == DP16(r, 0x44u)) {
                        break;
                    }
                }
            }
        }
        SOE_AT(0xAC33);
        r->a = ABSI16(r, 0x005Eu, r->y);
        r->y = r->a;
        soe_nz16(r, r->y);
        if (r->y == 0) {
            goto at_AC39;
        }
    }
    SOE_AT(0xAC3B);
    ABS16(r, ENGINE_CONTEXT_SCRATCH_21_ADDR) = ABSI16(r, 0x001Au, r->y);
    ABS16(r, ENGINE_CONTEXT_SCRATCH_23_ADDR) = ABSI16(r, 0x001Cu, r->y);
    r->a = (ABSI16(r, 0x0018u, r->y) & 0x0030u) >> 3;
    before = r->a;
    ABS16(r, TRIGGER_INTERACTION_FACING_ADDR) = before >> 1;
    r->a = ABSI16(r, 0x0018u, r->y) & 0x0040u;
    ABS16(r, TRIGGER_INTERACTION_FLAGS_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    soe_call_rtl(0x8CCE4Du, r);   /* script_start_entity_event_script */
    soe_carry(r, false);
    return;
at_AC39:
    SOE_AT(0xAC39);
    soe_carry(r, true);
}
