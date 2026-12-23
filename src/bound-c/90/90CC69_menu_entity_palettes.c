/*
 * $90:CC69 entities_sync_palette_slots_and_refresh_chr, $90:CCB5 entities_apply_menu_dimming_palette, $90:CCEC
 * palette_staging_buffer_flags_clear_direct and $90:CFF0 dim_cgram_palette_buffer_by_half (knowledge entries of those names), RTL,
 * 16-bit A, X, Y: what a ring menu does to the colours, and how it gives them back.
 *
 *   $CFF0  halves the 111 colours of the buffer $7E:61A9 (5 bits each: shift, then mask the neighbour's bit) and sends them;
 *   $CCB5  puts every one of the 30 entity records that is in use into the dimmed palette 4 (slot byte 8);
 *   $CC69  puts the backdrop colour back ($0F50), sends 127 colours from $7E:6289 and gives each record its own slot
 *          (record + $74) again;
 *   $CCEC  forgets the three cached sprite tile sets ($1288..$128D).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entities_sync_palette_slots_and_refresh_chr ($90CC69) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  25 instructions (59 bytes)
 * - Compiled C ASM:   486 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   19.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      71880a27873bac0b
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SOURCE        0x26       /* 24-bit */
#define DP_FIRST_COLOUR  0x2E

#define ENTITIES         0x3DE5u    /* 30 records */
#define ENTITIES_END     0x4E89u
#define ENTITY_BYTES     0x008Eu
#define ENTITY_OWN_SLOT  0x74u      /* the palette slot it has outside the menus */
#define SLOT_BITS        0x000Eu
#define IN_USE           0x0300u    /* of its flags */

#define COLOURS          0x6289u    /* $7E: the sprite and backdrop colours as sent */
#define BACKDROP         0x6303u
#define DIMMED           0x61A9u
#define DIMMED_COLOURS   0x006Fu
#define HALVED_BITS      0x3DEFu    /* 0 01111 01111 01111 */
#define DIMMED_PALETTE   0x0008u
#define DIMMED_TILES     0xA8EBu

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA: X bytes to colour DP $2E */
void sprite_tile_vram_dma_enqueue_bind(soe_regs r);             /* $90:CFB8 */

SOE_BIND(entities_sync_palette_slots_and_refresh_chr, 0x90CC69, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0xCC69);
    r->db = 0x90;                                           /* PHB; PHK; PLB */
    RAM16(BACKDROP) = ABS16(r, PROJECTILE_CLUSTER_HEADING_ADDR);
    DP16(r, DP_SOURCE) = COLOURS;
    DP16(r, DP_SOURCE + 2) = 0x007E;
    DP16(r, DP_FIRST_COLOUR) = 0x0081;
    r->a = 0x0081;
    r->x = 0x00FE;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(r);

    r->x = ENTITIES;
    do {
        SOE_AT(0xCC8C);
        RAM16(ENTITY_RECORD_PALETTE_SLOT_OFF + r->x) = RAM16(ENTITY_OWN_SLOT + r->x) & SLOT_BITS;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, ENTITY_BYTES);
        r->x = r->a;
    } while (r->x != ENTITIES_END);
    SOE_AT(0xCCA2);
    soe_carry(r, true);                                     /* CPX, equal */
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}

SOE_BIND(entities_apply_menu_dimming_palette, 0x90CCB5, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0xCCB5);
    r->db = 0x7E;                                           /* PHB; PEA $7E7E; PLB; PLB */
    r->a = DIMMED_TILES;
    r->x = DIMMED_PALETTE;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(r);

    r->y = ENTITIES;
    do {
        SOE_AT(0xCCC8);
        if (RAM16(ENTITY_RECORD_FLAGS_OFF + r->y) & IN_USE) {
            SOE_AT(0xCCD0);
            RAM16(ENTITY_RECORD_PALETTE_SLOT_OFF + r->y) = DIMMED_PALETTE;
        } else {
            SOE_AT(0xCCD6);
        }
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, ENTITY_BYTES);
        r->y = r->a;
    } while (r->y != ENTITIES_END);
    SOE_AT(0xCCE1);
    soe_carry(r, true);                                     /* CPY, equal */
    RAM16(SPRITE_VRAM_CACHE_ADDR) = 0;
    RAM16(SPRITE_VRAM_CACHE_ADDR + 2u) = 0;
    RAM16(SPRITE_VRAM_CACHE_ADDR + 4u) = 0;
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}

SOE_BIND(palette_staging_buffer_flags_clear_direct, 0x90CCEC, RTL)
{
    SOE_AT(0xCCEC);
    ABS16(r, SPRITE_VRAM_CACHE_ADDR) = 0;
    ABS16(r, SPRITE_VRAM_CACHE_ADDR + 2u) = 0;
    ABS16(r, SPRITE_VRAM_CACHE_ADDR + 4u) = 0;
}

SOE_BIND(dim_cgram_palette_buffer_by_half, 0x90CFF0, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t colour;

    SOE_AT(0xCFF0);
    r->db = 0x90;                                           /* PHB; PHK; PLB */
    DP16(r, DP_SOURCE) = DIMMED;
    r->x = DIMMED;
    r->y = DIMMED_COLOURS;
    do {
        SOE_AT(0xCFFC);
        colour = RAM16(r->x);
        soe_carry(r, (colour & 1) != 0);
        RAM16(r->x) = (uint16_t)(colour >> 1) & HALVED_BITS;
        r->x = (uint16_t)(r->x + 2u);
        r->y--;
    } while (r->y != 0);
    SOE_AT(0xD00D);
    DP16(r, DP_SOURCE + 2) = 0x007E;
    DP16(r, DP_FIRST_COLOUR) = 0x0011;
    r->a = 0x0011;
    r->x = DIMMED_COLOURS * 2u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(r);
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
