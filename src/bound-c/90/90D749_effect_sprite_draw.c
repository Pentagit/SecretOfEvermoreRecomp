/*
 * $90:D749 effect_sprite_draw (knowledge/routines/effect_sprite_draw.md),
 * RTL, 16-bit A, X, Y on entry and exit (8-bit A inside).
 *
 * Draws a multi-frame effect sprite strip from a projectile active slot (Y = slot offset).
 * Computes the starting screen X/Y from the slot's target entity (+$0ECC,y), frame count (+$0ECE,y),
 * and spacing (+$0ECF,y), then loops over the remaining frames calling direct_sprite_draw_oam ($80:9033).
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u
#define WRMPYB      0x4203u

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

SOE_ENTRY_DB(effect_sprite_draw, 0x809033)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(effect_sprite_draw, 0x90D749, RTL)
{
    uint16_t saved_a;
    uint8_t saved_a_2;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_y_2;
    uint16_t before;

    SOE_AT(0xD749);
    DP16(r, 0x28u) = 0x00CCu;
    saved_a = 0x00CCu;
    r->p |= SOE_M;
    soe_set_a8(r, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 6u, r->y));
    saved_a_2 = SOE_A8(r);
    SOE_PUSH(0xD754, saved_a_2);
    saved_y = r->y;
    soe_db_write8(r, WRMPYA, (uint8_t)(SOE_A8(r) - 1u));
    soe_db_write8(r, WRMPYB, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->y));
    soe_set_a8(r, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->y));
    r->p &= (uint8_t)~SOE_M;
    r->x = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 4u, r->y);
    SOE_LOAD(0xD762, r->x);
    r->a = soe_db_read16(r, RDMPYL);
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(((r->a >> 1) ^ 0xFFFFu) + RAM16(0x001Au + r->x) + 1u), DP16(r, 0x59u));
    DP16(r, 0x02u) = r->a;
    saved_a = RAM16(0x001Cu + r->x);
    SOE_PUSH(0xD77A, saved_a);
    DP16(r, 0x06u) = 0x0036u;
    r->a = 0x0036u;
    r->x = saved_y;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xD782, r);
        r->a = (uint16_t)(((((ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, r->x) & 0x00FFu) >> 2) - 1u) ^ 0xFFFFu) + saved_a);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(r->a - DP16(r, 0x5Bu)), 0x000Fu);
        DP16(r, 0x04u) = r->a;
        saved_x = r->x;
        SOE_PUSH(0xD79A, saved_x);
        saved_y_2 = r->y;
        SOE_PUSH(0xD79B, saved_y_2);
        r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x12u, r->x) & 0x00FFu;
        before = r->a;
        r->x = (uint16_t)(before << 1);
        SOE_LOAD(0xD7A3, r->x);
        r->a = ROM16(0x90D61Du + r->x);
        DP16(r, 0x26u) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        r->p |= SOE_M;
        soe_set_a8(r, (uint8_t)(saved_a_2 - 1u));
        r->x = saved_x;
        r->y = saved_y_2;
        if (SOE_A8(r) == 0) {
            SOE_AT(0xD7C7);
            r->p &= (uint8_t)~SOE_M;
            r->a = saved_a;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xD7B6);
        saved_a_2 = SOE_A8(r);
        SOE_PUSH(0xD7B6, saved_a_2);
        soe_set_a8(r, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->y));
        r->p &= (uint8_t)~SOE_M;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a & 0x00FFu, DP16(r, 0x02u));
        DP16(r, 0x02u) = r->a;
        r->x++;
        soe_nz16(r, r->x);
    }
}
