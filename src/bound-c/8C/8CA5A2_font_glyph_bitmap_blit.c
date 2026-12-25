/*
 * $8C:A5A2 font_glyph_bitmap_blit, RTL, 16-bit A, 16-bit X and Y.
 * Unpack 1bpp font glyph into 2bpp/4bpp VRAM destination tile buffer.
 *
 * Rasterizes a 1bpp variable-width font glyph from ROM Bank `$C4` into the active 2bpp/4bpp tile buffer in WRAM/VRAM.
 * Calculates planar tile offsets using hardware multiplication (`$4202` / `$4216`), shifts pixel slices by the sub-pixel
 * X coordinate, and performs bitwise planar blending. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/dialogue-glyph-streamer.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_BIND(font_glyph_bitmap_blit, 0x8CA5A2, RTL)
{
    uint16_t io_value;
    uint16_t io_value_2;
    uint16_t before;
    uint16_t saved_x;

    SOE_AT(0xA5A2);
    r->a -= 0x0020u;
    DP16(r, 0x12u) = r->a;
    r->x = (uint16_t)(r->a + DP16(r, 0x92u));
    SOE_LOAD(0xA5AB, r->x);
    DP16(r, 0x08u) = ROM16(0xC40000u + r->x) & 0x00FFu;
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x12u) << 8 | DP16(r, 0x12u) >> 8) | ABS16(r, FONT_LINE_STRIDE_ADDR)));
    io_value = soe_db_read16(r, RDMPYL);
    r->x = (uint16_t)(ABS16(r, FONT_BUFFER_BASE_ADDR) + io_value);
    SOE_LOAD(0xA5C5, r->x);
    r->a = (uint16_t)(((DP16(r, 0x46u) & 0x00F8u) << 8 | (DP16(r, 0x46u) & 0x00F8u) >> 8) | ABSI16(r, 0x001Eu, r->y));
    soe_db_write16(r, WRMPYA, r->a);
    io_value_2 = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x48u), io_value_2);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x0Cu) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->y) + (r->p & SOE_C));
    DP16(r, 0x02u) = ABSI16(r, 0x0020u, r->y);
    DP16(r, 0x04u) = ABSI16(r, 0x0012u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x12u) << 1), ABSI16(r, 0x0018u, r->y));
    DP16(r, 0x0Au) = r->a;
    r->y = r->a;
    r->a = DP16(r, 0x46u) & 7u;
    before = r->a;
    DP16(r, 0x06u) = (uint16_t)(before << 1);
    DP16(r, 0x42u) = 8u;
    DP16(r, 0x32u) = ABS16(r, FONT_GLYPH_HEIGHT_ADDR);
    r->db = 0x7Fu;
    saved_x = r->x;
    SOE_PUSH(0xA610, saved_x);
    r->a = ROM16(0xC40000u + r->x);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xA611, r->x);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA619u + r->x)), r);   /* a jump: the handler returns for this routine */
}
