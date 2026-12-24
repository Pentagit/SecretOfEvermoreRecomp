/*
 * $91:AD6F item_effect_apply_to_party_member, RTL, 16-bit A, 16-bit X and Y.
 * Consumable item recovery effect applier to party member.
 *
 * Applies recovery item effects (Petals, Nectar, Biscuit) to the selected target character, restoring hit points and
 * clearing status ailments.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_OWN_DB(item_effect_apply_to_party_member)

SOE_BIND(item_effect_apply_to_party_member, 0x91AD6F, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_y_2;
    uint16_t saved_y_3;

    SOE_AT(0xAD6F);
    caller_db = r->db;
    r->db = 0x7Eu;
    saved_y = r->y;
    r->a = DP16(r, 0x4Cu);
    RAM16(0x0028u + r->y) = r->a;
    DP16(r, 0x42u) = 0u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xAD7D, r);
        r->a = RAM16(0x002Eu + r->y);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0xAD82);
        DP16(r, 0x42u)++;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0xAD88);
    soe_call_rtl(0x91ADD0u, r);   /* alchemy_buff_stat_scalar_read_from_rom */
    soe_io_write16(WRDIVL, (uint16_t)(r->a << 1));
    r->p |= SOE_M;
    soe_io_write8(WRDIVB, (uint8_t)(DP8(r, 0x42u) + 1u));
    soe_set_a8(r, (uint8_t)(DP8(r, 0x42u) + 1u));
    r->p &= (uint8_t)~SOE_M;
    r->y = saved_y;
    SOE_AT(0xAD9F);
    SOE_AT(0xADA2);
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x02u) = r->a >> 1;
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x12u), DP16(r, 0x02u));
    DP16(r, 0x12u) = r->a;
    saved_x = r->x;
    SOE_PUSH(0xADB3, saved_x);
    saved_y_2 = r->y;
    SOE_PUSH(0xADB4, saved_y_2);
    soe_call_rtl(0x80AD62u, r);   /* random_below */
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x12u));
    RAM16(0x002Au + saved_y_2) = r->a;
    r->p |= SOE_M;
    RAM8(ITEM_QTY_CALL_BEADS_ADDR)--;
    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    saved_y_3 = saved_y_2;
    SOE_PUSH(0xADC9, saved_y_3);
    r->x = saved_x;
    r->y = saved_y_2;
    soe_nz8(r, caller_db);
    soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
    r->y = saved_y_3;
    soe_nz16(r, r->y);
}
