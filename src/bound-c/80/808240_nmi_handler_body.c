/*
 * $80:8240 nmi_handler_body, RTS, 16-bit A, 16-bit X and Y.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts.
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
#define INIDISP     0x2100u
#define JOY1L       0x4218u
#define JOY2L       0x421Au
#define MDMAEN      0x420Bu
#define RDNMI       0x4210u
#define VMADDL      0x2116u
#define VMAIN       0x2115u
#define VMDATAL     0x2118u
#define VTIMEL      0x4209u
#define W12SEL      0x2123u
#define W34SEL      0x2124u
#define WOBJSEL     0x2125u

SOE_OWN_DB(nmi_handler_body)

SOE_BIND(nmi_handler_body, 0x808240, RTS)
{
    uint8_t io_value;

    SOE_AT(0x8240);
    r->db = 0x80u;
    r->d = 0u;
    r->p &= (uint8_t)~SOE_I;
    r->p |= SOE_X;
    r->x = soe_io_read8(RDNMI);
    soe_io_write8(HDMAEN, 0u);
    soe_io_write8(INIDISP, RAM8(JOYPAD1_TRIGGERED_ADDR));
    r->x = RAM8(VRAM_DMA_LOCK_ADDR);
    r->y &= 0x00FFu;
    if (r->x == 0) {
        SOE_AT(0x8261);
        if (DP16(r, 0xD9u) != 0) {
            SOE_AT(0x8268);
            r->a = RAM16(BG_TILEMAP_DMA_DEST_ADDR);
            soe_nz16(r, r->a);
            if (r->a == 0) {
                SOE_AT(0x82A1);
                soe_call_rts(0x8082A1u, r);   /* nmi_sprite_tile_dma_upload */
                return;
            }
            SOE_AT(0x826D);
            soe_io_write16(VMADDL, r->a);
            soe_io_write16(0x4302u, 0x6C91u);
            soe_io_write8(0x4304u, 0x7Eu);
            soe_io_write8(VMAIN, 0x80u);
            soe_io_write8(0x4301u, 0x18u);
            soe_io_write8(0x4300u, 1u);
            r->a = 0x6C91u;
            r->x = 0u;
            r->y = 1u;
            soe_nz8(r, r->x);
            for (;;) {
                SOE_AT_LOOP(0x8291, r);
                soe_io_write16(0x4305u, 0x0020u);
                soe_io_write8(MDMAEN, (uint8_t)r->y);
                r->x = (uint8_t)(r->x + 2u);
                r->a = LONG16(0x8015D6u + r->x);
                soe_nz16(r, r->a);
                if (r->a != 0) {
                    SOE_AT(0x828E);
                    soe_io_write16(VMADDL, r->a);
                } else {
                    SOE_AT(0x82A1);
                    soe_call_rts(0x8082A1u, r);   /* nmi_sprite_tile_dma_upload */
                    return;
                }
            }
        }
    }
    SOE_AT(0x8265);
    SOE_AT(0x830C);
    r->p &= (uint8_t)~SOE_X;
    soe_io_write16(VTIMEL, RAM16(PPU_SHADOW_VTIMEL_ADDR));
    r->a = RAM16(PPU_SHADOW_HTIMEL_ADDR);
    soe_io_write16(HTIMEL, r->a);
    r->p |= SOE_M;
    soe_io_write8(BG4HOFS, RAM8(PPU_SHADOW_BG4HOFS_ADDR));
    soe_io_write8(BG4HOFS, RAM8(PPU_SHADOW_BG4HOFS_ADDR + 1u));
    soe_io_write8(BG4VOFS, RAM8(PPU_SHADOW_BG4VOFS_ADDR));
    soe_io_write8(BG4VOFS, RAM8(PPU_SHADOW_BG4VOFS_ADDR + 1u));
    soe_io_write8(BG3HOFS, RAM8(PPU_SHADOW_BG3HOFS_ADDR));
    soe_io_write8(BG3HOFS, RAM8(PPU_SHADOW_BG3HOFS_ADDR + 1u));
    soe_io_write8(BG3VOFS, RAM8(PPU_SHADOW_BG3VOFS_ADDR));
    soe_io_write8(BG3VOFS, RAM8(PPU_SHADOW_BG3VOFS_ADDR + 1u));
    soe_io_write8(BG2HOFS, RAM8(PPU_SHADOW_BG2HOFS_ADDR));
    soe_io_write8(BG2HOFS, RAM8(PPU_SHADOW_BG2HOFS_ADDR + 1u));
    soe_io_write8(BG2VOFS, RAM8(PPU_SHADOW_BG2VOFS_ADDR));
    soe_io_write8(BG2VOFS, RAM8(PPU_SHADOW_BG2VOFS_ADDR + 1u));
    soe_io_write8(BG1HOFS, RAM8(PPU_SHADOW_BG1HOFS_ADDR));
    soe_io_write8(BG1HOFS, RAM8(PPU_SHADOW_BG1HOFS_ADDR + 1u));
    soe_io_write8(BG1VOFS, RAM8(PPU_SHADOW_BG1VOFS_ADDR));
    soe_io_write8(BG1VOFS, RAM8(PPU_SHADOW_BG1VOFS_ADDR + 1u));
    soe_io_write8(W12SEL, RAM8(PPU_SHADOW_W12SEL_ADDR));
    soe_io_write8(W34SEL, RAM8(PPU_SHADOW_W34SEL_ADDR));
    soe_io_write8(WOBJSEL, RAM8(PPU_SHADOW_WOBJSEL_ADDR));
    soe_set_a8(r, RAM8(CGRAM_DMA_LOCK_ADDR));
    if (SOE_A8(r) == 0) {
        SOE_AT(0x8393);
        r->x = RAM16(TILE_FAMILY_ANIM_TIMER_ADDR);
        SOE_LOAD(0x8393, r->x);
        soe_cmp16(r, r->x, RAM16(CGRAM_DMA_QUEUE_HEAD_ADDR));
        if (r->x != RAM16(CGRAM_DMA_QUEUE_HEAD_ADDR)) {
            do {
                SOE_AT_LOOP(0x839B, r);
                soe_io_write8(CGADD, LONG8(0x801295u + r->x));
                soe_io_write8(0x4304u, LONG8(0x801294u + r->x));
                soe_io_write16(0x4302u, LONG16(0x801292u + r->x));
                soe_io_write16(0x4305u, LONG16(0x801297u + r->x));
                soe_io_write16(0x4300u, 0x2200u);
                soe_io_write8(MDMAEN, 1u);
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
                r->x = r->a;
                SOE_LOAD(0x83CA, r->x);
                r->p |= SOE_M;
                soe_cmp16(r, r->x, RAM16(CGRAM_DMA_QUEUE_HEAD_ADDR));
            } while (r->x != RAM16(CGRAM_DMA_QUEUE_HEAD_ADDR));
            SOE_AT(0x83D2);
            RAM16(TILE_FAMILY_ANIM_TIMER_ADDR) = r->x;
        }
    }
    SOE_AT(0x83D5);
    soe_set_a8(r, RAM8(VRAM_DMA_LOCK_ADDR));
    if (SOE_A8(r) == 0) {
        SOE_AT(0x83DD);
        r->x = RAM16(VRAM_DMA_QUEUE_TAIL_ADDR);
        SOE_LOAD(0x83DD, r->x);
        soe_cmp16(r, r->x, RAM16(VRAM_DMA_QUEUE_CURSOR_ADDR));
        if (r->x != RAM16(VRAM_DMA_QUEUE_CURSOR_ADDR)) {
            do {
                SOE_AT_LOOP(0x83E5, r);
                soe_io_write16(0x4302u, LONG16(0x800140u + r->x));
                soe_io_write16(VMADDL, LONG16(0x800143u + r->x));
                soe_io_write16(0x4305u, LONG16(0x800145u + r->x));
                soe_io_write16(0x4300u, 0x1801u);
                soe_io_write8(VMAIN, LONG8(0x80013Fu + r->x));
                soe_io_write8(0x4304u, LONG8(0x800142u + r->x));
                soe_io_write8(MDMAEN, 1u);
                soe_set_a8(r, 1u);
                r->p &= (uint8_t)~SOE_M;
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, 8u);
                r->a &= 0x01FFu;
                r->x = r->a;
                SOE_LOAD(0x8417, r->x);
                r->p |= SOE_M;
                r->y = 0x1801u;
                soe_cmp16(r, r->x, RAM16(VRAM_DMA_QUEUE_CURSOR_ADDR));
            } while (r->x != RAM16(VRAM_DMA_QUEUE_CURSOR_ADDR));
            SOE_AT(0x841F);
            RAM16(VRAM_DMA_QUEUE_TAIL_ADDR) = r->x;
        }
        SOE_AT(0x8422);
        soe_io_write8(VMAIN, 0x80u);
        RAM16(VRAM_SINGLE_TILE_RATE_LIMIT_ADDR) = 0x000Au;
        r->y = RAM16(VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR);
        SOE_LOAD(0x842D, r->y);
        soe_cmp16(r, r->y, RAM16(VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR));
        if (r->y != RAM16(VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR)) {
            SOE_AT(0x8435);
            LONG8(0x8011F5u + r->y) = 0xFFu;
            r->y = RAM16(VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR);
            SOE_LOAD(0x843A, r->y);
            soe_set_a8(r, 0xFFu);
            r->x = LONG16(0x8011F4u + r->y);
            soe_nz16(r, r->x);
            for (;;) {
                SOE_AT_LOOP(0x8440, r);
                soe_io_write16(VMADDL, r->x);
                soe_io_write16(VMDATAL, LONG16(0x801174u + r->y));
                r->y += 2u;
                r->x = LONG16(0x8011F4u + r->y);
                soe_nz16(r, r->x);
                if ((int16_t)r->x < 0) {
                    SOE_AT(0x8450);
                    soe_cmp16(r, r->y, 0x0080u);
                    if (r->y < 0x0080u) {
                        break;
                    }
                    SOE_AT(0x8455);
                    r->x = LONG16(0x8011F4u + 0u);
                    r->y = 0u;
                    soe_nz16(r, r->x);
                    if ((int16_t)r->x < 0) {
                        break;
                    }
                }
            }
            SOE_AT(0x845D);
            RAM16(VRAM_SINGLE_TILE_QUEUE_HEAD_ADDR) = r->y;
        }
    } else {
        SOE_AT(0x83DA);
    }
    SOE_AT(0x8460);
    r->p &= (uint8_t)~SOE_M;
    RAM16(PPU_FRAME_COUNTER_LOW_ADDR)++;
    if (RAM16(PPU_FRAME_COUNTER_LOW_ADDR) == 0) {
        SOE_AT(0x8467);
        RAM16(PPU_FRAME_COUNTER_HIGH_ADDR)++;
    }
    SOE_AT(0x846A);
    r->p |= SOE_M;
    soe_set_a8(r, DP8(r, 0x72u));
    soe_io_write8(HDMAEN, SOE_A8(r));
    soe_set_a8(r, 1u);
    soe_nz8(r, SOE_A8(r));
    do {
        SOE_AT_LOOP(0x8473, r);
        io_value = soe_io_read8(HVBJOY);
        soe_bit8(r, SOE_A8(r), io_value);
    } while (!(r->p & SOE_Z));
    SOE_AT(0x8478);
    r->p &= (uint8_t)~SOE_M;
    RAM16(JOYPAD1_HELD_ADDR) = RAM16(INPUT_P1_HELD_BUTTONS_ADDR) ^ RAM16(JOYPAD1_HELD_ADDR) ^ 0xFFFFu;
    r->a = soe_io_read16(0x4016u);
    r->x = r->a;
    if ((r->a & 1u) == 0) {
        SOE_AT(0x8494);
        if ((r->x & 0x0100u) == 0) {
            SOE_AT(0x849F);
            r->a = r->d;
        } else {
            SOE_AT(0x849A);
            r->a = soe_io_read16(JOY2L);
        }
    } else {
        SOE_AT(0x848F);
        r->a = soe_io_read16(JOY1L);
    }
    SOE_AT(0x84A0);
    RAM16(INPUT_P1_HELD_BUTTONS_ADDR) = r->a;
    RAM16(JOYPAD1_HELD_ADDR) = r->a & RAM16(JOYPAD1_HELD_ADDR);
    r->a = RAM16(NMI_USER_HOOK_FAR_PTR_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x84BA);
        soe_call_rtl(0x8084BEu, r);   /* the jump through RAM: the ROM code goes on there */
        return;
    }
    SOE_AT(0x84AE);
    RAM16(VBLANK_CALLBACK_PTR_ADDR) = r->a;
    r->a = RAM16(NMI_USER_HOOK_FAR_PTR_ADDR + 1u);
    RAM16(VBLANK_CALLBACK_PTR_ADDR + 1u) = r->a;
    RAM16(NMI_USER_HOOK_FAR_PTR_ADDR) = 0u;
    soe_nz16(r, r->a);
    SOE_AT(0x84BA);
    soe_call_rtl(0x8084BEu, r);   /* the jump through RAM: the ROM code goes on there */
}
