/*
 * $80:B283 format_decimal_digits_to_ui_tilemap_words, RTL, 16-bit A, 16-bit X and Y.
 * Converts unpacked BCD numeric digits into 16-bit UI font tilemap words with palette attributes.
 *
 * Low confidence — Converts unpacked BCD numeric digits into 16-bit UI font tilemap words with palette attributes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(format_decimal_digits_to_ui_tilemap_words)

SOE_BIND(format_decimal_digits_to_ui_tilemap_words, 0x80B283, RTL)
{
    uint8_t saved_p;
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_a_2;
    bool kept;
    bool kept_2;

    SOE_AT(0xB283);
    saved_p = r->p;
    SOE_PUSH(0xB283, saved_p);
    caller_db = r->db;
    r->db = 0x80u;
    r->p |= SOE_D;
    DP16(r, 0x06u) = 0u;
    DP16(r, 0x08u) = 0u;
    DP16(r, 0x0Au) = 0u;
    r->a = DP16(r, 0x04u);
    r->x = 0xFFFEu;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xB293, r);
        if (r->p & SOE_Z) {
            break;
        }
        SOE_AT(0xB295);
        r->x += 2u;
        kept = (r->a & 0x8000u) != 0;
        r->a = (uint16_t)(r->a << 1);
        soe_nz16(r, r->a);
        soe_carry(r, kept);
        if (kept) {
            SOE_AT(0xB29A);
            saved_a = r->a;
            SOE_PUSH(0xB29A, saved_a);
            soe_carry(r, false);
            r->a = soe_adc16_decimal(r, ROM16(0x80B33Au + r->x), DP16(r, 0x06u));
            DP16(r, 0x06u) = r->a;
            r->a = soe_adc16_decimal(r, ROM16(0x80B2FAu + r->x), DP16(r, 0x08u));
            DP16(r, 0x08u) = r->a;
            r->a = soe_adc16_decimal(r, ROM16(0x80B2DAu + r->x), DP16(r, 0x0Au));
            DP16(r, 0x0Au) = r->a;
            r->a = saved_a;
            soe_nz16(r, r->a);
            if (r->a == 0) {
                break;
            }
        }
    }
    SOE_AT(0xB2B4);
    r->a = DP16(r, 0x02u);
    r->x = 0x001Eu;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xB2B9, r);
        if (r->p & SOE_Z) {
            SOE_AT(0xB2D7);
            r->db = caller_db;
            r->p = saved_p;
            return;
        }
        SOE_AT(0xB2BB);
        r->x += 2u;
        kept_2 = (r->a & 0x8000u) != 0;
        r->a = (uint16_t)(r->a << 1);
        soe_nz16(r, r->a);
        soe_carry(r, kept_2);
        if (kept_2) {
            SOE_AT(0xB2C0);
            saved_a_2 = r->a;
            SOE_PUSH(0xB2C0, saved_a_2);
            soe_carry(r, false);
            r->a = soe_adc16_decimal(r, ROM16(0x80B33Au + r->x), DP16(r, 0x06u));
            DP16(r, 0x06u) = r->a;
            r->a = soe_adc16_decimal(r, ROM16(0x80B2FAu + r->x), DP16(r, 0x08u));
            DP16(r, 0x08u) = r->a;
            if (r->p & SOE_C) {
                SOE_AT(0xB2D2);
                DP16(r, 0x0Au)++;
            }
            SOE_AT(0xB2D4);
            r->a = saved_a_2;
            soe_nz16(r, r->a);
            if (r->a == 0) {
                SOE_AT(0xB2D7);
                r->db = caller_db;
                r->p = saved_p;
                return;
            }
        }
    }
}
