/*
 * $90:C9FC cgram_dynamic_palette_frame_upload, RTL, 16-bit A, 16-bit X and Y.
 * Dynamic CGRAM palette cycle frame DMA upload.
 *
 * Uploads animated palette cycle colors (lava glow, waterfall shimmer, acid reflection) directly into SNES CGRAM during
 * VBlank each frame.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(cgram_dynamic_palette_frame_upload, 0x90CA9B, 0x8085FA)

SOE_BIND(cgram_dynamic_palette_frame_upload, 0x90C9FC, RTL)
{
    SOE_AT(0xC9FC);
    r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xCA05);
        DP16(r, 0x1Au) = 0u;
        r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
        r->a = ABSI16(r, 0x009Au, r->y);
        if (r->a != 0) {
            SOE_AT(0xCA0F);
            r->x = ABS16(r, BOY_STATS_ADDR + 9u);
            SOE_LOAD(0xCA0F, r->x);
            r->y = 0u;
            soe_nz16(r, r->y);
            do {
                SOE_AT_LOOP(0xCA15, r);
                r->a = LONG16(0x900000u + r->x);
                ABSI16(r, BOY_PALETTE_BUFFER_ADDR, r->y) = r->a;
                r->y += 2u;
                r->x += 2u;
                soe_cmp16(r, r->y, 0x0020u);
            } while (r->y != 0x0020u);
            SOE_AT(0xCA25);
            r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
            soe_nz16(r, r->x);
            soe_call_rts(0x90CA9Bu, r);   /* cgram_dynamic_palette_animation_bitfield_scan */
            DP16(r, 0x1Au) = 1u;
        }
        SOE_AT(0xCA30);
        r->y = ABS16(r, ENTITY_PTR_DOG_ADDR);
        r->a = ABSI16(r, 0x009Au, r->y);
        if (r->a != 0) {
            SOE_AT(0xCA38);
            r->x = ABS16(r, DOG_STATS_ADDR + 9u);
            SOE_LOAD(0xCA38, r->x);
            r->y = 0u;
            soe_nz16(r, r->y);
            do {
                SOE_AT_LOOP(0xCA3E, r);
                r->a = LONG16(0x900000u + r->x);
                ABSI16(r, DOG_PALETTE_BUFFER_ADDR, r->y) = r->a;
                r->y += 2u;
                r->x += 2u;
                soe_cmp16(r, r->y, 0x0020u);
            } while (r->y != 0x0020u);
            SOE_AT(0xCA4E);
            r->x = ABS16(r, ENTITY_PTR_DOG_ADDR);
            soe_nz16(r, r->x);
            soe_call_rts(0x90CA9Bu, r);   /* cgram_dynamic_palette_animation_bitfield_scan */
            DP16(r, 0x1Au) |= 2u;
        }
        SOE_AT(0xCA5B);
        r->a = DP16(r, 0x1Au);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xCA9A);
            return;
        }
        SOE_AT(0xCA5F);
        soe_cmp16(r, r->a, 2u);
        if (r->a == 2u) {
            SOE_AT(0xCA84);
            DP16(r, 0x26u) = 0x08AAu;
            DP16(r, 0x2Eu) = 0x00F0u;
            r->x = 0x0020u;
        } else {
            SOE_AT(0xCA64);
            if (!(r->p & SOE_C)) {
                SOE_AT(0xCA75);
                DP16(r, 0x2Eu) = 0x00E0u;
                DP16(r, 0x26u) = 0x088Au;
                r->x = 0x0020u;
            } else {
                SOE_AT(0xCA66);
                DP16(r, 0x2Eu) = 0x00E0u;
                DP16(r, 0x26u) = 0x088Au;
                r->x = 0x0040u;
            }
        }
        SOE_AT(0xCA91);
        DP16(r, 0x28u) = 0u;
        r->a = 0u;
        soe_nz16(r, r->a);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        SOE_AT(0xCA9A);
        return;
    }
    SOE_AT(0xCA04);
}
