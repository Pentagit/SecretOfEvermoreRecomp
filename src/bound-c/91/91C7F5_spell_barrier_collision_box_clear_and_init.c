/*
 * $91:C7F5 spell_barrier_collision_box_clear_and_init, RTL, 16-bit A, 16-bit X and Y.
 * Clears spatial collision buffers and initializes coordinate boundary masks for active barrier spells.
 *
 * Low confidence — Clears spatial collision buffers and initializes coordinate boundary masks for active barrier spells.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define TMW         0x212Eu

SOE_OWN_DB(spell_barrier_collision_box_clear_and_init)

SOE_BIND(spell_barrier_collision_box_clear_and_init, 0x91C7F5, RTL)
{
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0xC7F5);
    caller_db = r->db;
    r->db = 0x91u;
    if (!(r->p & SOE_C)) {
        SOE_AT(0xC802);
        RAM16(BARRIER_WINDOW_MODE_ADDR) = 0u;
    } else {
        SOE_AT(0xC7FA);
        RAM16(BARRIER_WINDOW_MODE_ADDR) = 1u;
    }
    SOE_AT(0xC805);
    r->a = RAM16(BARRIER_SCANLINE_OFFSET_ADDR);
    before = r->a;
    RAM16(BARRIER_SCANLINE_OFFSET_ADDR) = (uint16_t)(before << 1);
    RAM16(PPU_WINDOW_LOGIC_FLAG_ADDR) = 0u;
    r->a = 1u;
    r->x = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    do {
        SOE_AT_LOOP(0xC815, r);
        RAM16(HDMA_WINDOW_MASK_BUFFER_A_ADDR + r->x) = r->a;
        RAM16(HDMA_WINDOW_MASK_BUFFER_B_ADDR + r->x) = r->a;
        r->x += 2u;
        soe_cmp16(r, r->x, 0x0200u);
    } while (r->x != 0x0200u);
    SOE_AT(0xC824);
    RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR) = 0x6869u;
    RAM16(HDMA_WINDOW_BUFFER_XOR_MASK_ADDR) = 0x0214u;
    r->a = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR);
    RAM16(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 1u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x00FEu);
    RAM16(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 4u) = r->a;
    r->p |= SOE_M;
    RAM8(HDMA_WINDOW_INDIRECT_TABLE_ADDR) = 0xFFu;
    RAM8(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 3u) = 0xE1u;
    RAM8(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 6u) = (uint8_t)r->d;
    RAM8(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 7u) = (uint8_t)r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    soe_call_rtl(0x91C899u, r);   /* collision_tilemap_spatial_raycast_and_barrier_test */
    soe_set_a8(r, RAM8(PPU_WINDOW_LOGIC_FLAG_ADDR) ^ 0x33u);
    RAM8(PPU_WINDOW_LOGIC_FLAG_ADDR) = SOE_A8(r);
    RAM8(PPU_SHADOW_W12SEL_ADDR) = SOE_A8(r);
    RAM8(PPU_SHADOW_W34SEL_ADDR) = SOE_A8(r);
    RAM8(PPU_SHADOW_WOBJSEL_ADDR) = SOE_A8(r) & 0x0Fu;
    soe_io_write8(0x4350u, 0x41u);
    soe_io_write16(0x4352u, 0x684Du);
    soe_io_write8(0x4354u, 0x7Eu);
    soe_io_write8(0x4351u, 0x26u);
    soe_io_write8(0x4357u, 0x7Eu);
    DP8(r, 0x72u) |= 0x20u;
    soe_set_a8(r, DP8(r, 0x72u) | 0x20u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(TMW, 0x1F1Fu);
    r->db = caller_db;
    r->a = 0x1F1Fu;
    r->x = 0x684Du;
    soe_nz8(r, caller_db);
}
