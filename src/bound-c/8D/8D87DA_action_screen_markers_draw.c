/*
 * $8D:87DA action_screen_markers_draw, RTL, 16-bit A, 16-bit X and Y.
 * Action screen: the four markers.
 *
 * Draws where each of the four settings stands: the Boy and the Dog on their rows, a frame on each row's level. The
 * chosen one blinks.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(action_screen_markers_draw, 0x809033, 0x9080D2, 0x9081BD)

SOE_BIND(action_screen_markers_draw, 0x8D87DA, RTL)
{
    uint16_t io_value;
    uint16_t io_value_2;

    SOE_AT(0x87DA);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    if (r->a == 0) {
        SOE_AT(0x87E2);
        r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
        if ((r->a & 8u) == 0) {
            goto at_8813;
        }
    }
    SOE_AT(0x87EA);
    DP16(r, 0x04u) = 0x0059u;
    r->a = (uint16_t)(ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR) << 3);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
    r->a = soe_adc16(r, r->a, 0x0023u);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x06u) = 0x003Cu;
    DP16(r, 0x26u) = ABS16(r, RING_MENU_WEAPON_CURSOR_SPRITE_OFFSET_ADDR);
    r->a = ABS16(r, RING_MENU_WEAPON_CURSOR_SPRITE_BANK_ADDR);
    DP16(r, 0x28u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
at_8813:
    SOE_AT(0x8813);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    if (r->a == 2u) {
        SOE_AT(0x881B);
        r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
        if ((r->a & 8u) == 0) {
            goto at_884C;
        }
    }
    SOE_AT(0x8823);
    DP16(r, 0x04u) = 0x008Bu;
    r->a = (uint16_t)(ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR) << 3);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
    r->a = soe_adc16(r, r->a, 0x0023u);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x06u) = 0x003Eu;
    DP16(r, 0x26u) = ABS16(r, DOG_SPRITE_ANIM_RECORD_ADDR);
    r->a = ABS16(r, DOG_SPRITE_ANIM_BANK_ADDR);
    DP16(r, 0x28u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
at_884C:
    SOE_AT(0x884C);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    if (r->a == 4u) {
        SOE_AT(0x8854);
        r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
        if ((r->a & 8u) == 0) {
            goto at_8884;
        }
    }
    SOE_AT(0x885C);
    DP16(r, 0x02u) = 0x00E1u;
    soe_db_write16(r, WRMPYA, (ABS16(r, ROOM_STEP_TRIGGER_ADDR) >> 1) | 0x0D00u);
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x0028u, io_value);
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x0030u;
    r->a = 0x0030u;
    r->y = 0x0868u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
at_8884:
    SOE_AT(0x8884);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, 6u);
    if (r->a == 6u) {
        SOE_AT(0x888C);
        r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 8u);
        if ((r->a & 8u) == 0) {
            SOE_AT(0x88BC);
            return;
        }
    }
    SOE_AT(0x8894);
    DP16(r, 0x02u) = 0x00E1u;
    soe_db_write16(r, WRMPYA, (ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR) >> 1) | 0x0D00u);
    io_value_2 = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x0070u, io_value_2);
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x0030u;
    r->a = 0x0030u;
    r->y = 0x0868u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    SOE_AT(0x88BC);
}
