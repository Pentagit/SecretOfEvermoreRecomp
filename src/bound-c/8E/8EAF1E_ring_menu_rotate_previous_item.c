/*
 * $8E:AF1E ring_menu_rotate_previous_item, RTL, 16-bit A, 16-bit X and Y.
 * Rotate ring menu counter-clockwise to select the previous item.
 *
 * Decrements the selected item index in the active ring menu category (`DP $95`): 1. Decrements `category->active_index`
 * (`+$02`); wraps around to `item_count - 1` if negative. 2. Calculates new target angle using SNES hardware division:
 * `target_angle = ((item_index << 8) | 0x80) * 2 / item_count` 3. Stores target angle into `$7E:061D`. 4. Enters the
 * counter-clockwise rotation loop at `$8E:AF54`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

void mode7_flight_sprite_render_bind(soe_regs r);   /* $8E:B520 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(ring_menu_rotate_previous_item, 0x9080D2, 0x8EB520, 0x8EB33D, 0x80858C)

SOE_BIND(ring_menu_rotate_previous_item, 0x8EAF1E, RTL)
{
    bool kept;
    bool kept_2;

    SOE_AT(0xAF1E);
    r->y = DP16(r, 0x95u);
    r->a = (uint16_t)(ABSI16(r, 0x0002u, r->y) - 1u);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xAF26);
        r->a = (uint16_t)(ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) - 1u);
    }
    SOE_AT(0xAF2A);
    ABSI16(r, 0x0002u, r->y) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | 0x0080u));
    SOE_AT(0xAF36);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    kept = (r->a & 0x8000u) != 0;
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, kept);
    SOE_AT(0xAF4A);
    SOE_AT(0xAF4D);
    r->a = soe_db_read16(r, RDDIVL);
    ABS16(r, FLIGHT_PITCH_ANGLE_ADDR) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xAF54, r);
        r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) != 0) {
            SOE_AT(0xAF5C);
            r->y = 0x0DEBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            r->y = 0x0DDBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        }
        SOE_AT(0xAF6A);
        mode7_flight_sprite_render_bind(soe_pass(r));
        soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        DP16(r, 0x12u) = (ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) - 4u) & 0x00FFu;
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, FLIGHT_PITCH_ANGLE_ADDR), DP16(r, 0x12u));
        r->a &= 0x00FFu;
        soe_cmp16(r, r->a, 4u);
        if ((int16_t)(r->a - 4u) < 0) {
            SOE_AT(0xAFA0);
            r->a = 3u;
            soe_nz16(r, r->a);
            play_sound_bind(soe_pass(r));
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            if ((r->a & 0x0100u) == 0) {
                SOE_AT(0xAFED);
                r->a = ABS16(r, FLIGHT_PITCH_ANGLE_ADDR);
                ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xAFAF);
            r->y = DP16(r, 0x95u);
            r->a = (uint16_t)(ABSI16(r, 0x0002u, r->y) - 1u);
            if ((int16_t)r->a < 0) {
                SOE_AT(0xAFB7);
                r->a = (uint16_t)(ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) - 1u);
            }
            SOE_AT(0xAFBB);
            ABSI16(r, 0x0002u, r->y) = r->a;
            soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | 0x0080u));
            SOE_AT(0xAFC7);
            r->a = soe_db_read16(r, RDMPYL);
            soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
            r->p |= SOE_M;
            soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
            kept_2 = (r->a & 0x8000u) != 0;
            soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
            r->p &= (uint8_t)~SOE_M;
            soe_carry(r, kept_2);
            SOE_AT(0xAFDB);
            SOE_AT(0xAFDE);
            r->a = soe_db_read16(r, RDDIVL);
            ABS16(r, FLIGHT_PITCH_ANGLE_ADDR) = r->a;
        }
        SOE_AT(0xAFE5);
        r->a = DP16(r, 0x12u);
        ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
        soe_nz16(r, r->a);
    }
}
