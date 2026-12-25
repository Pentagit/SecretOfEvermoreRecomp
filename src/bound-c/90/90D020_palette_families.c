/**
 * Routine: $90:D020 (load_up_to_7_tile_families_from_map_palette)
 * Bank: $90 (ROM Offset: $10D020)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define WMADDH      0x2183u
#define WMADDL      0x2181u
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

#define MAX_PALETTE_FAMILIES_PER_PASS 7u
#define TILE_FAMILY_BYTES             0x0020u
#define TILE_FAMILY_ROM_BASE          0xC322u
#define TILE_FAMILY_ROM_BANK          0x9Cu
#define TILE_FAMILY_WRAM_ADDR         0x61A7u
#define TILE_FAMILY_WRAM_BANK         0x7Eu
#define CGRAM_UPLOAD_WORDS            0x0010u
#define ROOM_HEADER_PTR_DP            0x8Bu


/**
 * Loads up to 7 palette families (32 bytes each from $9C:C322) into WRAM
 * $7E:61A7 via DMA ch1, and schedules the CGRAM palette upload via $80:85FA.
 */
SOE_ENTRY_DB(load_up_to_7_tile_families_from_map_palette, 0x8085FA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(load_up_to_7_tile_families_from_map_palette, 0x90D020, RTL)
{
    uint16_t before;
    uint16_t saved_y;

    SOE_AT(0xD020);
    ABS16(r, LOADED_PALETTE_TAG_ADDR) = RAM16(MAP_PALETTE_INDEX_ADDR);
    r->y = ABS16(r, ROOM_PALETTES_STREAM_PTR_ADDR);
    SOE_LOAD(0xD027, r->y);
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu, ABS16(r, LOADED_PALETTE_TAG_ADDR));
    if (r->p & SOE_Z) {
        SOE_AT(0xD0A3);
        return;
    }
    SOE_AT(0xD035);
    if (r->p & SOE_N) {
        SOE_AT(0xD0A3);
        return;
    }
    SOE_AT(0xD037);
    if ((int16_t)(r->a - 8u) >= 0) {
        SOE_AT(0xD03C);
        r->a = 7u;
    }
    SOE_AT(0xD03F);
    soe_carry(r, true);
    r->x = r->a;
    r->a = soe_adc16(r, (uint16_t)(ABS16(r, LOADED_PALETTE_TAG_ADDR) << 1), ABS16(r, ROOM_PALETTES_STREAM_PTR_ADDR));
    r->y = r->a;
    SOE_LOAD(0xD048, r->y);
    soe_db_write16(r, WMADDL, 0x61A7u);
    DP16(r, 0x26u) = 0x61A7u;
    r->a = 0x61A7u;
    r->p |= SOE_M;
    soe_db_write8(r, WMADDH, 0x7Eu);
    DP8(r, 0x28u) = 0x7Eu;
    soe_set_a8(r, 0x7Eu);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    do {
        SOE_AT_LOOP(0xD05C, r);
        r->a = (uint16_t)(LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) << 4);
        before = r->a;
        soe_carry(r, (before & 0x8000u) != 0);
        r->a = soe_adc16(r, (uint16_t)(before << 1), 0xC322u);
        soe_db_write16(r, 0x4312u, r->a);
        soe_db_write16(r, 0x4315u, 0x0020u);
        soe_db_write16(r, 0x4310u, 0x8000u);
        r->a = 0x8000u;
        r->p |= SOE_M;
        soe_db_write8(r, 0x4314u, 0x9Cu);
        soe_db_write8(r, MDMAEN, 2u);
        soe_set_a8(r, 2u);
        r->p &= (uint8_t)~SOE_M;
        r->x--;
        r->y += 2u;
        soe_nz16(r, r->x);
    } while (r->x != 0);
    SOE_AT(0xD088);
    saved_y = r->y;
    SOE_PUSH(0xD088, saved_y);
    r->y = ABS16(r, ROOM_PALETTES_STREAM_PTR_ADDR);
    SOE_LOAD(0xD089, r->y);
    r->y = (uint16_t)((LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu) << 4);
    DP16(r, 0x2Eu) = 0x0010u;
    r->a = 0x0010u;
    r->x = (uint16_t)(r->y << 1);
    soe_nz16(r, r->a);
    soe_carry(r, (r->y & 0x8000u) != 0);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->y = saved_y;
    soe_nz16(r, r->y);
    SOE_AT(0xD0A3);
}
