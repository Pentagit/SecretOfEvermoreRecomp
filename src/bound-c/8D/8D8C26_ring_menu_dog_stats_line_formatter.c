/*
 * $8D:8C26 ring_menu_dog_stats_line_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Dog companion stats line and collar description formatter.
 *
 * Formats the Dog companion status line for the dog ring menu, converting dog hit points, attack power, and collar
 * attributes into decimal text strings.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(ring_menu_dog_stats_line_formatter, 0x8C9E03)

SOE_BIND(ring_menu_dog_stats_line_formatter, 0x8D8C26, RTL)
{
    SOE_AT(0x8C26);
    DP16(r, 0x22u) = 0x8DF8u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 2u) != 0) {
        SOE_AT(0x8C40);
        DP16(r, 0x22u) = 0x60FDu;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x0379u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_BONE_CLUB_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_BONE_CLUB_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8C8B);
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
    SOE_AT(0x8CA7);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 4u) != 0) {
        SOE_AT(0x8CB0);
        DP16(r, 0x22u) = 0x60D0u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03A5u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_SPIDER_CLAW_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_SPIDER_CLAW_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8CFB);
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
    SOE_AT(0x8D17);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 8u) != 0) {
        SOE_AT(0x8D20);
        DP16(r, 0x22u) = 0x60E0u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
        ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_GLADIATOR_SWD_ADDR + 1u) & 0x00FFu, 0x0030u);
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_GLADIATOR_SWD_ADDR) & 0x00FFu) | 0x6400u);
        SOE_AT(0x8D6B);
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
    SOE_AT(0x8D87);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        SOE_AT(0x8DF7);
        return;
    }
    SOE_AT(0x8D90);
    DP16(r, 0x22u) = 0x60EFu;
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, WEAPON_SKILL_CRUSADER_SWD_ADDR + 1u) & 0x00FFu, 0x0030u);
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = r->a;
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x003Au;
    DP16(r, 0x22u) = 0x2FF6u;
    DP16(r, 0x24u) = 0x007Eu;
    soe_db_write16(r, WRMPYA, (ABS16(r, WEAPON_SKILL_CRUSADER_SWD_ADDR) & 0x00FFu) | 0x6400u);
    SOE_AT(0x8DDB);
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
    SOE_AT(0x8DF7);
}
