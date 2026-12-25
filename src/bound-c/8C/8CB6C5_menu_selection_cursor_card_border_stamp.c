/*
 * $8C:B6C5 menu_selection_cursor_card_border_stamp, RTL, 16-bit A, 16-bit X and Y.
 * Renders rounded rectangular border tiles for selection cards and menus into the UI tilemap buffer.
 *
 * Low confidence — Renders rounded rectangular border tiles for selection cards and menus into the UI tilemap buffer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_BIND(menu_selection_cursor_card_border_stamp, 0x8CB6C5, RTL)
{
    uint16_t io_value;
    bool kept;

    SOE_AT(0xB6C5);
    soe_db_write16(r, WRMPYA, DP16(r, 0x04u) | 0x2000u);
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x02u), io_value);
    kept = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    r->x = r->a;
    SOE_LOAD(0xB6D4, r->x);
    DP16(r, 0x12u) = r->a;
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF7u;
    r->a = 0xCBF6u;
    r->x += 2u;
    r->y = (uint16_t)(DP16(r, 0x06u) - 2u);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    do {
        SOE_AT_LOOP(0xB6E7, r);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
        r->x += 2u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xB6F0);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF5u;
    r->a = 0xCBF5u;
    r->y = (uint16_t)(DP16(r, 0x08u) - 2u);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB714, r);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x12u), 0x0040u);
        DP16(r, 0x12u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xB71C, r->x);
        r->y--;
        if ((int16_t)r->y < 0) {
            break;
        }
        SOE_AT(0xB6FD);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF4u;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, DP16(r, 0x06u));
        r->a = soe_adc16(r, r->a, DP16(r, 0x06u));
        r->x = (uint16_t)(r->a - 2u);
        SOE_LOAD(0xB70C, r->x);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF3u;
        r->a = 0xCBF3u;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xB720);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF2u;
    r->a = 0xCBF1u;
    r->x += 2u;
    r->y = (uint16_t)(DP16(r, 0x06u) - 2u);
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xB732, r);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
        r->x += 2u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xB73B);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xCBF0u;
    r->a = 0xCBF0u;
    soe_nz16(r, r->a);
}
