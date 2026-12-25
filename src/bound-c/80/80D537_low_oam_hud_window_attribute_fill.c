/*
 * $80:D537 low_oam_hud_window_attribute_fill, RTS, 16-bit A, 16-bit X and Y.
 * Fill Low OAM attribute buffer for HUD window border sprites.
 *
 * Populates Low OAM attribute buffer for HUD window border sprites. Sets data bank to `$7E`. Fills 32 sprite attribute
 * words at `$ACC1` with `$36`, next 32 words with `$38`, and sets high-table size bits to `$AAAA` (all large 16x16
 * sprites) across 8 words at `$ABDE + $20E`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(low_oam_hud_window_attribute_fill)

SOE_BIND(low_oam_hud_window_attribute_fill, 0x80D537, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD537);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x06u) = 0xACC1u;
    r->a = 0xACC1u;
    r->p |= SOE_M;
    soe_set_a8(r, 0x36u);
    r->x = 0xABDEu;
    r->y = 0u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xD54C, r);
        RAM8(DP16(r, 0x06u) + r->y) = SOE_A8(r);
        r->y += 4u;
        soe_cmp16(r, r->y, 0x0080u);
    } while (r->y < 0x0080u);
    SOE_AT(0xD557);
    soe_set_a8(r, 0x38u);
    soe_nz8(r, SOE_A8(r));
    do {
        SOE_AT_LOOP(0xD559, r);
        RAM8(DP16(r, 0x06u) + r->y) = SOE_A8(r);
        r->y += 4u;
        soe_cmp16(r, r->y, 0x0100u);
    } while (r->y < 0x0100u);
    SOE_AT(0xD564);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 0x020Eu);
    RAM16(r->a) = 0xAAAAu;
    RAM16(0x0002u + r->a) = 0xAAAAu;
    RAM16(0x0004u + r->a) = 0xAAAAu;
    RAM16(0x0006u + r->a) = 0xAAAAu;
    RAM16(0x0008u + r->a) = 0xAAAAu;
    RAM16(0x000Au + r->a) = 0xAAAAu;
    RAM16(0x000Cu + r->a) = 0xAAAAu;
    RAM16(0x000Eu + r->a) = 0xAAAAu;
    r->db = caller_db;
    r->y = r->a;
    r->a = 0xAAAAu;
    soe_nz8(r, caller_db);
}
