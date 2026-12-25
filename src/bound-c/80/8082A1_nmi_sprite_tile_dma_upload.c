/*
 * $80:82A1 nmi_sprite_tile_dma_upload, RTS, 16-bit A, 8-bit X and Y.
 * NMI 16x16 Sprite Tile Upload to VRAM.
 *
 * Part of the NMI VBLANK transfer pipeline: - Uploads 128-byte 16×16 sprite graphic tiles into SNES VRAM OBJ character
 * memory. - Places bytes 0–63 on the upper row and bytes 64–127 one row below (top-left, top-right, bottom-left,
 * bottom-right).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define BG1HOFS     0x210Du
#define BG1VOFS     0x210Eu
#define BG2HOFS     0x210Fu
#define BG2VOFS     0x2110u
#define BG3HOFS     0x2111u
#define BG3VOFS     0x2112u
#define BG4HOFS     0x2113u
#define BG4VOFS     0x2114u
#define CGADD       0x2121u
#define HDMAEN      0x420Cu
#define HTIMEL      0x4207u
#define HVBJOY      0x4212u
#define JOY1L       0x4218u
#define JOY2L       0x421Au
#define MDMAEN      0x420Bu
#define OAMADDL     0x2102u
#define VMADDL      0x2116u
#define VMAIN       0x2115u
#define VMDATAL     0x2118u
#define VTIMEL      0x4209u
#define W12SEL      0x2123u
#define W34SEL      0x2124u
#define WOBJSEL     0x2125u

SOE_BIND(nmi_sprite_tile_dma_upload, 0x8082A1, RTS)
{
    uint8_t io_value;

    SOE_AT(0x82A1);
    r->a = ABS16(r, VRAM_TILE_DMA_QUEUE_ADDR);
    if (r->a != 0) {
        SOE_AT(0x82A6);
        soe_db_write16(r, VMADDL, r->a);
        soe_db_write16(r, 0x4302u, 0x72D1u);
        soe_db_write8(r, 0x4304u, 0x7Eu);
        soe_db_write8(r, VMAIN, 0x80u);
        soe_db_write8(r, 0x4301u, 0x18u);
        soe_db_write8(r, 0x4300u, 1u);
        r->a = 0x72D1u;
        r->x = 0u;
        r->y = 1u;
        soe_nz8(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0x82CA, r);
            soe_db_write16(r, 0x4305u, 0x0040u);
            soe_db_write8(r, MDMAEN, (uint8_t)r->y);
            soe_db_write16(r, 0x4305u, 0x0040u);
            soe_db_write16(r, VMADDL, ABSI16(r, VRAM_TILE_DMA_QUEUE_ADDR, r->x) | 0x0100u);
            soe_db_write8(r, MDMAEN, (uint8_t)r->y);
            r->x = (uint8_t)(r->x + 2u);
            r->a = ABSI16(r, VRAM_TILE_DMA_QUEUE_ADDR, r->x);
            soe_nz16(r, r->a);
            if (r->a == 0) {
                break;
            }
            SOE_AT(0x82C7);
            soe_db_write16(r, VMADDL, r->a);
        }
    }
    SOE_AT(0x82E9);
    soe_db_write16(r, OAMADDL, 0u);
    soe_db_write8(r, 0x4301u, 4u);
    soe_db_write16(r, 0x4305u, 0x0220u);
    soe_db_write16(r, 0x4302u, 0xABDEu);
    soe_db_write8(r, 0x4304u, 0x7Eu);
    soe_db_write8(r, 0x4300u, 0u);
    soe_db_write8(r, MDMAEN, 1u);
    r->p &= (uint8_t)~SOE_X;
    soe_db_write16(r, VTIMEL, ABS16(r, PPU_SHADOW_VTIMEL_ADDR));
    r->a = ABS16(r, PPU_SHADOW_HTIMEL_ADDR);
    soe_db_write16(r, HTIMEL, r->a);
    r->p |= SOE_M;
    soe_db_write8(r, BG4HOFS, ABS8(r, PPU_SHADOW_BG4HOFS_ADDR));
    soe_db_write8(r, BG4HOFS, ABS8(r, PPU_SHADOW_BG4HOFS_ADDR + 1u));
    soe_db_write8(r, BG4VOFS, ABS8(r, PPU_SHADOW_BG4VOFS_ADDR));
    soe_db_write8(r, BG4VOFS, ABS8(r, PPU_SHADOW_BG4VOFS_ADDR + 1u));
    soe_db_write8(r, BG3HOFS, ABS8(r, PPU_SHADOW_BG3HOFS_ADDR));
    soe_db_write8(r, BG3HOFS, ABS8(r, PPU_SHADOW_BG3HOFS_ADDR + 1u));
    soe_db_write8(r, BG3VOFS, ABS8(r, PPU_SHADOW_BG3VOFS_ADDR));
    soe_db_write8(r, BG3VOFS, ABS8(r, PPU_SHADOW_BG3VOFS_ADDR + 1u));
    soe_db_write8(r, BG2HOFS, ABS8(r, PPU_SHADOW_BG2HOFS_ADDR));
    soe_db_write8(r, BG2HOFS, ABS8(r, PPU_SHADOW_BG2HOFS_ADDR + 1u));
    soe_db_write8(r, BG2VOFS, ABS8(r, PPU_SHADOW_BG2VOFS_ADDR));
    soe_db_write8(r, BG2VOFS, ABS8(r, PPU_SHADOW_BG2VOFS_ADDR + 1u));
    soe_db_write8(r, BG1HOFS, ABS8(r, PPU_SHADOW_BG1HOFS_ADDR));
    soe_db_write8(r, BG1HOFS, ABS8(r, PPU_SHADOW_BG1HOFS_ADDR + 1u));
    soe_db_write8(r, BG1VOFS, ABS8(r, PPU_SHADOW_BG1VOFS_ADDR));
    soe_db_write8(r, BG1VOFS, ABS8(r, PPU_SHADOW_BG1VOFS_ADDR + 1u));
    soe_db_write8(r, W12SEL, ABS8(r, PPU_SHADOW_W12SEL_ADDR));
    soe_db_write8(r, W34SEL, ABS8(r, PPU_SHADOW_W34SEL_ADDR));
    soe_db_write8(r, WOBJSEL, ABS8(r, PPU_SHADOW_WOBJSEL_ADDR));
    soe_set_a8(r, ABS8(r, CGRAM_DMA_LOCK_ADDR));
    r->x = 1u;
    if (SOE_A8(r) == 0) {
        SOE_AT(0x8393);
        r->x = ABS16(r, TILE_FAMILY_ANIM_TIMER_ADDR);
        soe_cmp16(r, r->x, ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR));
        if (r->x != ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR)) {
            do {
                SOE_AT_LOOP(0x839B, r);
                soe_db_write8(r, CGADD, ABSI8(r, CGRAM_DMA_QUEUE_ADDR + 3u, r->x));
                soe_db_write8(r, 0x4304u, ABSI8(r, CGRAM_DMA_QUEUE_ADDR + 2u, r->x));
                soe_db_write16(r, 0x4302u, ABSI16(r, CGRAM_DMA_QUEUE_ADDR, r->x));
                soe_db_write16(r, 0x4305u, ABSI16(r, CGRAM_DMA_QUEUE_ADDR + 5u, r->x));
                soe_db_write16(r, 0x4300u, 0x2200u);
                soe_db_write8(r, MDMAEN, 1u);
                soe_set_a8(r, 1u);
                r->p &= (uint8_t)~SOE_M;
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, 7u);
                r->y = 0x2200u;
                if ((int16_t)(r->a - 0x00E0u) >= 0) {
                    SOE_AT(0x83C9);
                    r->a = r->d;
                }
                SOE_AT(0x83CA);
                r->p |= SOE_M;
                r->x = r->a;
                soe_cmp16(r, r->a, ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR));
            } while (r->a != ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR));
            SOE_AT(0x83D2);
            ABS16(r, TILE_FAMILY_ANIM_TIMER_ADDR) = r->x;
        }
    }
    SOE_AT(0x83D5);
    soe_set_a8(r, ABS8(r, VRAM_DMA_LOCK_ADDR));
    if (SOE_A8(r) == 0) {
        SOE_AT(0x83DD);
        r->x = ABS16(r, VRAM_DMA_QUEUE_TAIL_ADDR);
        soe_cmp16(r, r->x, ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR));
        if (r->x != ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR)) {
            do {
                SOE_AT_LOOP(0x83E5, r);
                soe_db_write16(r, 0x4302u, ABSI16(r, VRAM_DMA_QUEUE_ADDR + 1u, r->x));
                soe_db_write16(r, VMADDL, ABSI16(r, VRAM_DMA_QUEUE_ADDR + 4u, r->x));
                soe_db_write16(r, 0x4305u, ABSI16(r, VRAM_DMA_QUEUE_ADDR + 6u, r->x));
                soe_db_write16(r, 0x4300u, 0x1801u);
                soe_db_write8(r, VMAIN, ABSI8(r, VRAM_DMA_QUEUE_ADDR, r->x));
                soe_db_write8(r, 0x4304u, ABSI8(r, VRAM_DMA_QUEUE_ADDR + 3u, r->x));
                soe_db_write8(r, MDMAEN, 1u);
                soe_set_a8(r, 1u);
                r->p &= (uint8_t)~SOE_M;
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, 8u);
                r->a &= 0x01FFu;
                r->p |= SOE_M;
                r->x = r->a;
                r->y = 0x1801u;
                soe_cmp16(r, r->a, ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR));
            } while (r->a != ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR));
            SOE_AT(0x841F);
            ABS16(r, VRAM_DMA_QUEUE_TAIL_ADDR) = r->x;
        }
        SOE_AT(0x8422);
        soe_db_write8(r, VMAIN, 0x80u);
        ABS16(r, VRAM_SINGLE_TILE_RATE_LIMIT_ADDR) = 0x000Au;
        r->y = ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR);
        soe_cmp16(r, r->y, ABS16(r, VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR));
        if (r->y != ABS16(r, VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR)) {
            SOE_AT(0x8435);
            ABSI8(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR + 1u, r->y) = 0xFFu;
            r->y = ABS16(r, VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR);
            soe_set_a8(r, 0xFFu);
            r->x = ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y);
            soe_nz16(r, r->x);
            for (;;) {
                SOE_AT_LOOP(0x8440, r);
                soe_db_write16(r, VMADDL, r->x);
                soe_db_write16(r, VMDATAL, ABSI16(r, VRAM_SINGLE_TILE_DATA_QUEUE_ADDR, r->y));
                r->y += 2u;
                r->x = ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y);
                soe_nz16(r, r->x);
                if ((int16_t)r->x < 0) {
                    SOE_AT(0x8450);
                    soe_cmp16(r, r->y, 0x0080u);
                    if (r->y < 0x0080u) {
                        break;
                    }
                    SOE_AT(0x8455);
                    r->x = ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, 0u);
                    r->y = 0u;
                    soe_nz16(r, r->x);
                    if ((int16_t)r->x < 0) {
                        break;
                    }
                }
            }
            SOE_AT(0x845D);
            ABS16(r, VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR) = r->y;
        }
    } else {
        SOE_AT(0x83DA);
    }
    SOE_AT(0x8460);
    r->p &= (uint8_t)~SOE_M;
    ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR)++;
    if (ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR) == 0) {
        SOE_AT(0x8467);
        ABS16(r, PPU_FRAME_COUNTER_HIGH_ADDR)++;
    }
    SOE_AT(0x846A);
    r->p |= SOE_M;
    soe_set_a8(r, DP8(r, 0x72u));
    soe_db_write8(r, HDMAEN, SOE_A8(r));
    soe_set_a8(r, 1u);
    soe_nz8(r, SOE_A8(r));
    do {
        SOE_AT_LOOP(0x8473, r);
        io_value = soe_db_read8(r, HVBJOY);
        soe_bit8(r, SOE_A8(r), io_value);
    } while (!(r->p & SOE_Z));
    SOE_AT(0x8478);
    r->p &= (uint8_t)~SOE_M;
    ABS16(r, JOYPAD1_HELD_ADDR) = ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR) ^ ABS16(r, JOYPAD1_HELD_ADDR) ^ 0xFFFFu;
    r->a = soe_db_read16(r, 0x4016u);
    r->x = r->a;
    if ((r->a & 1u) == 0) {
        SOE_AT(0x8494);
        if ((r->x & 0x0100u) == 0) {
            SOE_AT(0x849F);
            r->a = r->d;
        } else {
            SOE_AT(0x849A);
            r->a = soe_db_read16(r, JOY2L);
        }
    } else {
        SOE_AT(0x848F);
        r->a = soe_db_read16(r, JOY1L);
    }
    SOE_AT(0x84A0);
    ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR) = r->a;
    ABS16(r, JOYPAD1_HELD_ADDR) = r->a & ABS16(r, JOYPAD1_HELD_ADDR);
    r->a = ABS16(r, NMI_USER_HOOK_FAR_PTR_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x84BA);
        soe_call_rtl(0x8084BEu, r);   /* the jump through RAM: the ROM code goes on there */
        return;
    }
    SOE_AT(0x84AE);
    ABS16(r, VBLANK_CALLBACK_PTR_ADDR) = r->a;
    r->a = ABS16(r, NMI_USER_HOOK_FAR_PTR_ADDR + 1u);
    ABS16(r, VBLANK_CALLBACK_PTR_ADDR + 1u) = r->a;
    ABS16(r, NMI_USER_HOOK_FAR_PTR_ADDR) = 0u;
    soe_nz16(r, r->a);
    SOE_AT(0x84BA);
    soe_call_rtl(0x8084BEu, r);   /* the jump through RAM: the ROM code goes on there */
}
