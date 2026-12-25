/*
 * $8D:8DFF ring_menu_boy_stats_line_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Boy character stats line and weapon name formatter.
 *
 * Formats the Boy protagonist status line for the boy ring menu, converting current hit points, attack power, and
 * equipped weapon name into decimal text strings.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(ring_menu_boy_stats_line_formatter, 0x8C9E03)

SOE_BIND(ring_menu_boy_stats_line_formatter, 0x8D8DFF, RTL)
{
    SOE_AT(0x8DFF);
    DP16(r, 0x22u) = 0x8FD1u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0020u) != 0) {
        SOE_AT(0x8E19);
        DP16(r, 0x22u) = 0x610Au;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x0379u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_BONE_CRUSHER_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_BONE_CRUSHER_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8E64);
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
    SOE_AT(0x8E80);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0040u) != 0) {
        SOE_AT(0x8E89);
        DP16(r, 0x22u) = 0x6118u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03A5u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_BRONZE_AXE_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_BRONZE_AXE_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8ED4);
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
    SOE_AT(0x8EF0);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x8EF9);
        DP16(r, 0x22u) = 0x6123u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_KNIGHT_BASHER_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_KNIGHT_BASHER_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8F44);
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
    SOE_AT(0x8F60);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0x8FD0);
        return;
    }
    SOE_AT(0x8F69);
    DP16(r, 0x22u) = 0x6131u;
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_ATOM_SMASHER_ADDR + 1u) & 0x00FFu, 0x0030u);
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
    DP16(r, 0x22u) = 0x2FF6u;
    DP16(r, 0x24u) = 0x007Eu;
    soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_ATOM_SMASHER_ADDR) & 0x00FFu) | 0x6400u);
    SOE_AT(0x8FB4);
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
    SOE_AT(0x8FD0);
}
