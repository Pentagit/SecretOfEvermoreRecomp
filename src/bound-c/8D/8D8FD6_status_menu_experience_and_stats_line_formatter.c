/*
 * $8D:8FD6 status_menu_experience_and_stats_line_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Formats experience points, remaining EXP to next level, and combat parameters for the Status Menu screen.
 *
 * Low confidence — Formats experience points, remaining EXP to next level, and combat parameters for the Status Menu
 * screen.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(status_menu_experience_and_stats_line_formatter, 0x8C9E03)

SOE_BIND(status_menu_experience_and_stats_line_formatter, 0x8D8FD6, RTL)
{
    SOE_AT(0x8FD6);
    DP16(r, 0x22u) = 0x91A8u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 2u) != 0) {
        SOE_AT(0x8FF0);
        DP16(r, 0x22u) = 0x613Eu;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x0379u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_HORN_SPEAR_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_HORN_SPEAR_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x903B);
        r->a = soe_db_read16(r, RDMPYL);
        r->a = r->a >> 8;
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        DP16(r, 0x22u) = 0x2FF4u;
        r->a = 0x2FF4u;
        r->y = 0x0379u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0x9057);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 4u) != 0) {
        SOE_AT(0x9060);
        DP16(r, 0x22u) = 0x6149u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03A5u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_BRONZE_SPEAR_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_BRONZE_SPEAR_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x90AB);
        r->a = soe_db_read16(r, RDMPYL);
        r->a = r->a >> 8;
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        DP16(r, 0x22u) = 0x2FF4u;
        r->a = 0x2FF4u;
        r->y = 0x03A5u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0x90C7);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 8u) != 0) {
        SOE_AT(0x90D0);
        DP16(r, 0x22u) = 0x6156u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_LANCE_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_LANCE_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x911B);
        r->a = soe_db_read16(r, RDMPYL);
        r->a = r->a >> 8;
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        DP16(r, 0x22u) = 0x2FF4u;
        r->a = 0x2FF4u;
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0x9137);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        SOE_AT(0x91A7);
        return;
    }
    SOE_AT(0x9140);
    DP16(r, 0x22u) = 0x615Cu;
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_LASER_LANCE_ADDR + 1u) & 0x00FFu, 0x0030u);
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
    DP16(r, 0x22u) = 0x2FF6u;
    DP16(r, 0x24u) = 0x007Eu;
    soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_LASER_LANCE_ADDR) & 0x00FFu) | 0x6400u);
    SOE_AT(0x918B);
    r->a = soe_db_read16(r, RDMPYL);
    r->a = r->a >> 8;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    SOE_AT(0x91A7);
}
