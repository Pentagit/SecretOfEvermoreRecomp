/*
 * $90:82A8 party_run_step, RTL, 16-bit A, 16-bit X and Y.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts.
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void sub_908279_bind(soe_regs r);   /* $90:8279 */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */

SOE_WRAM_DB(party_run_step)

SOE_ENTRY_DB(party_run_step, 0x908279, 0x90824B)

SOE_BIND(party_run_step, 0x9082A8, RTL)
{
    uint16_t before;

    SOE_AT(0x82A8);
    r->a = ABS16(r, CHARM_FLAGS_ADDR + 1u);
    r->y = DP16(r, 0x4Cu);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) == 0) {
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x82B2);
    r->a = ABSI16(r, 0x0016u, r->y);
    if ((r->a & 8u) != 0) {
        SOE_AT(0x82C1);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x002Eu, r->y), 0xFFFCu);
    } else {
        SOE_AT(0x82BA);
        r->a = ABSI16(r, 0x002Eu, r->y);
        before = r->a;
        r->a = (uint16_t)((before >> 1) - 1u);
        soe_nz16(r, r->a);
        soe_carry(r, (before & 1u) != 0);
    }
    SOE_AT(0x82C8);
    if (!(r->p & SOE_N)) {
        SOE_AT(0x82D2);
        ABSI16(r, 0x002Eu, r->y) = r->a;
        sub_908279_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x82CA);
    r->a = ABS16(r, RUN_BUTTON_ADDR);
    soe_nz16(r, r->a);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0x82D2);
    ABSI16(r, 0x002Eu, r->y) = r->a;
    sub_908279_bind(soe_pass(r));
}
