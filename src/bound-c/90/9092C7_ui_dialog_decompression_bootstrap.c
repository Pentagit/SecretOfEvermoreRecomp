/*
 * $90:92C7 ui_dialog_decompression_bootstrap, RTL, 16-bit A, 16-bit X and Y.
 * UI dialog graphics and font decompression bootstrap.
 *
 * Common decompression bootstrap for full-screen UI windows, including the alchemy menu (opcode 0x63), name entry
 * (0x7F), save menu (0x8C), and shop interfaces. Configures PPU main/sub screen layers and tile decompression.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define CGADSUB     0x2131u
#define CGWSEL      0x2130u
#define TM          0x212Cu
#define TS          0x212Du

SOE_OWN_DB(ui_dialog_decompression_bootstrap)

SOE_BIND(ui_dialog_decompression_bootstrap, 0x9092C7, RTL)
{
    uint8_t caller_db;
    uint16_t before;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_x;

    SOE_AT(0x92C7);
    caller_db = r->db;
    r->db = 0x90u;
    RAM16(VRAM_DMA_LOCK_ADDR)++;
    RAM16(CGRAM_DMA_LOCK_ADDR)++;
    soe_io_write8(TM, RAM8(MAP_TM_MIRROR_ADDR));
    soe_io_write8(TS, RAM8(MAP_TS_MIRROR_ADDR));
    soe_io_write8(CGADSUB, RAM8(MAP_CGADSUB_MIRROR_ADDR));
    soe_set_a8(r, RAM8(MAP_CGWSEL_MIRROR_ADDR));
    soe_io_write8(CGWSEL, SOE_A8(r));
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x90D020u, r);   /* load_up_to_7_tile_families_from_map_palette */
    r->y = RAM16(ROOM_TILE_GRAPHICS_STREAM_PTR_ADDR);
    DP16(r, 0x37u) = DP16(r, 0x8Cu);
    r->a = soe_adc16(r, r->y, DP16(r, 0x8Bu));
    DP16(r, 0x36u) = r->a;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    before = r->a;
    saved_a = before >> 1;
    SOE_PUSH(0x9300, saved_a);
    DP16(r, 0x3Bu) = 0x7FC3u;
    DP16(r, 0x3Au) = 0xC300u;
    r->a = 0xC300u;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    saved_a_2 = saved_a;
    SOE_PUSH(0x9310, saved_a_2);
    saved_x = r->x;
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_call_rts(0x908E80u, r);   /* room_header_reader_entry_stub */
    DP16(r, 0x27u) = 0x7FC3u;
    DP16(r, 0x26u) = 0xC300u;
    DP16(r, 0x2Eu) = 0x2000u;
    r->a = saved_a_2;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90934Bu, r);   /* vram_stream_16x16_tile_column_batch */
    soe_call_rtl(0x90A141u, r);   /* raster_scanline_gradient_vram_dma_stream */
    soe_call_rtl(0x90CC69u, r);   /* entities_sync_palette_slots_and_refresh_chr */
    RAM16(VRAM_DMA_LOCK_ADDR)--;
    RAM16(CGRAM_DMA_LOCK_ADDR)--;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0xBFu), 0x0080u);
    r->x = r->a;
    r->a = soe_adc16(r, DP16(r, 0xC1u), 0x0070u);
    r->y = r->a;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9094CDu, r);   /* camera_viewport_bounds_clamp_and_seam_check */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
