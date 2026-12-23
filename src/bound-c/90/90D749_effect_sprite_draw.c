/*
 * $90:D749 effect_sprite_draw (knowledge/routines/effect_sprite_draw.md),
 * RTL, 16-bit A, X, Y on entry and exit (8-bit A inside).
 *
 * Draws a multi-frame effect sprite strip from a projectile active slot (Y = slot offset).
 * Computes the starting screen X/Y from the slot's target entity (+$0ECC,y), frame count (+$0ECE,y),
 * and spacing (+$0ECF,y), then loops over the remaining frames calling direct_sprite_draw_oam ($80:9033).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   effect_sprite_draw ($90D749) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  66 instructions (130 bytes)
 * - Compiled C ASM:   360 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   5.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      bce131bc048c00e6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SCREEN_X       0x02
#define DP_SCREEN_Y       0x04
#define DP_OAM_PRIORITY   0x06
#define DP_SPRITE_PTR_LO  0x26
#define DP_SPRITE_PTR_HI  0x28
#define DP_CAMERA_X       0x59
#define DP_CAMERA_Y       0x5B

#define REG_WRMPYA        0x004202u
#define REG_WRMPYB        0x004203u
#define REG_RDMPYL        0x004216u

#define TBL_EFFECT_FRAMES 0x90D61Du

SOE_BIND(effect_sprite_draw, 0x90D749, RTL)
{
    SOE_AT(0xD749);
    DP16(r, DP_SPRITE_PTR_HI) = 0x00CCu;
    uint16_t slot_y = r->y;
    uint8_t count = ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 6u, slot_y); /* $0ECE,y */
    SOE_PUSH(0xD754, count);
    SOE_PUSH(0xD755, slot_y);

    soe_io_write8(REG_WRMPYA, (uint8_t)(count - 1u));
    uint8_t spacing = ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, slot_y); /* $0ECF,y */
    soe_io_write8(REG_WRMPYB, spacing);

    uint16_t ent = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 4u, slot_y); /* $0ECC,y */
    uint16_t prod = soe_io_read16(REG_RDMPYL);
    uint16_t half_span = (uint16_t)(prod >> 1);
    uint16_t ent_x = LONG16(0x7E001Au + ent);
    uint16_t screen_x = (uint16_t)((ent_x - half_span) - DP16(r, DP_CAMERA_X));
    DP16(r, DP_SCREEN_X) = screen_x;

    uint16_t ent_y = LONG16(0x7E001Cu + ent);
    SOE_PUSH(0xD77A, ent_y); /* STA $04,s, over the $00CC pushed at $D74E */
    DP16(r, DP_OAM_PRIORITY) = 0x0036u;

    uint16_t cur_x = slot_y;
    for (;;) {
        SOE_AT(0xD782);
        uint16_t frame_off = (uint16_t)((ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, cur_x) & 0x00FFu) >> 2); /* $0ED0,x */
        uint16_t screen_y = (uint16_t)(ent_y - frame_off - DP16(r, DP_CAMERA_Y) + 0x000Fu);
        DP16(r, DP_SCREEN_Y) = screen_y;

        uint16_t idx = (uint16_t)((ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 18u, cur_x) & 0x00FFu) << 1); /* $0EDA,x */
        DP16(r, DP_SPRITE_PTR_LO) = LONG16(TBL_EFFECT_FRAMES + idx);

        SOE_PUSH(0xD79A, cur_x);
        SOE_PUSH(0xD79B, slot_y);
        r->a = DP16(r, DP_SPRITE_PTR_LO);
        r->x = idx;
        r->y = slot_y;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        soe_call_rtl(0x809033u, r);

        count--;
        if (count == 0u) {
            SOE_AT(0xD7C7);
            break;
        }
        SOE_PUSH(0xD7B6, count);
        uint16_t step = (uint16_t)ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, slot_y);
        screen_x = (uint16_t)(DP16(r, DP_SCREEN_X) + step);
        DP16(r, DP_SCREEN_X) = screen_x;
        cur_x++;
    }

    r->a = ent_y;
    r->x = cur_x;
    r->y = slot_y;
    soe_nz16(r, ent_y);
}
