/*
 * $8C:B647 window_box_frame_render, RTL, 16-bit A, 16-bit X and Y.
 * Render 9-slice rectangular dialogue and choice window border into shadow tilemap RAM.
 *
 * Blits an arbitrary rectangular 9-slice window frame into shadow tilemap RAM at `$7F:C800`: - Computes tilemap row
 * offsets using SNES hardware multiplier registers `$4202` / `$4216` ($Y \times 32$ tiles). - Writes top-left corner
 * (`0x0BF0`), top horizontal edges (`0x0BF1`), and top-right corner (`0x0BF2`). - Renders vertical left (`0x0BF3`) and
 * right (`0x0BF4`) border edges for intermediate scanline rows. - Writes bottom-left corner (`0x0BF5`), bottom
 * horizontal edges (`0x0BF6`), and bottom-right corner (`0x0BF7`). Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/dialogue-choice-box.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_BIND(window_box_frame_render, 0x8CB647, RTL)
{
    uint16_t io_value;
    bool kept;

    SOE_AT(0xB647);
    soe_db_write16(r, WRMPYA, DP16(r, 0x04u) | 0x2000u);
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x02u), io_value);
    kept = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    r->x = r->a;
    SOE_LOAD(0xB656, r->x);
    DP16(r, 0x12u) = r->a;
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF0u;
    r->a = 0x0BF1u;
    r->x += 2u;
    r->y = (uint16_t)(DP16(r, 0x06u) - 2u);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    do {
        SOE_AT_LOOP(0xB669, r);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
        r->x += 2u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xB672);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF2u;
    r->a = 0x0BF2u;
    r->y = (uint16_t)(DP16(r, 0x08u) - 2u);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB696, r);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x12u), 0x0040u);
        DP16(r, 0x12u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xB69E, r->x);
        r->y--;
        if ((int16_t)r->y < 0) {
            break;
        }
        SOE_AT(0xB67F);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF3u;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, DP16(r, 0x06u));
        r->a = soe_adc16(r, r->a, DP16(r, 0x06u));
        r->x = (uint16_t)(r->a - 2u);
        SOE_LOAD(0xB68E, r->x);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF4u;
        r->a = 0x0BF4u;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xB6A2);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF5u;
    r->a = 0x0BF6u;
    r->x += 2u;
    r->y = (uint16_t)(DP16(r, 0x06u) - 2u);
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xB6B4, r);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
        r->x += 2u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xB6BD);
    RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x0BF7u;
    r->a = 0x0BF7u;
    soe_nz16(r, r->a);
}
