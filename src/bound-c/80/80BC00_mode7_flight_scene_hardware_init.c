/*
 * $80:BC00 mode7_flight_scene_hardware_init, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 flight overworld hardware and palette initializer.
 *
 * Hardware preparation routine launched by script opcode 0x99 for Mode 7 vehicle flight (Windwalker / Escape Pod).
 * Configures PPU registers, streams flight palettes into CGRAM, and initializes Mode 7 DMA channels.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define BG3HOFS     0x2111u
#define BG3VOFS     0x2112u
#define HDMAEN      0x420Cu
#define INIDISP     0x2100u
#define MDMAEN      0x420Bu
#define VMADDL      0x2116u

void enable_nmi_auto_joypad_bind(soe_regs r);   /* $80:8507 */

SOE_OWN_DB(mode7_flight_scene_hardware_init)

SOE_BIND(mode7_flight_scene_hardware_init, 0x80BC00, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xBC00);
    caller_db = r->db;
    r->db = 0x80u;
    r->p &= (uint8_t)~SOE_I;
    soe_nz8(r, 0x80u);
    enable_nmi_auto_joypad_bind(soe_pass(r));
    soe_call_rtl(0x90CBC8u, r);   /* cgram_dma_commit_15_palettes */
    soe_call_rts(0x80BC7Au, r);   /* mode7_flight_scene_bootstrap_and_audio_init */
    soe_call_rts(0x80BE30u, r);   /* mode7_flight_scene_load_assets_and_dma_init */
    soe_call_rts(0x80C0B5u, r);   /* scene_transition_decompress_pattern_data */
    soe_call_rts(0x80C192u, r);   /* camera_update_mode_dispatch */
    soe_io_write8(HDMAEN, 0u);
    DP8(r, 0x72u) = 0u;
    enable_nmi_auto_joypad_bind(soe_pass(r));
    RAM8(JOYPAD1_TRIGGERED_ADDR) = 0x80u;
    soe_io_write8(INIDISP, 0x80u);
    soe_set_a8(r, 0x80u);
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x808E9Au, r);   /* map_decompression_terrain_collision_words_dma */
    soe_call_rtl(0x90CBC8u, r);   /* cgram_dma_commit_15_palettes */
    soe_io_write8(BG3VOFS, 0xFFu);
    soe_io_write8(BG3VOFS, 0xFFu);
    soe_io_write8(BG3HOFS, 0xFFu);
    soe_io_write8(BG3HOFS, 0xFFu);
    soe_set_a8(r, 0xFFu);
    soe_io_write16(0x4315u, 0u);
    soe_io_write16(0x4310u, 0x1809u);
    soe_io_write16(0x4312u, 0x8000u);
    soe_io_write8(0x4314u, 0x80u);
    soe_io_write16(VMADDL, 0u);
    soe_io_write8(MDMAEN, 2u);
    r->db = caller_db;
    r->a = 0x8000u;
    r->x = 2u;
    r->y &= 0x00FFu;
    soe_nz8(r, caller_db);
}
