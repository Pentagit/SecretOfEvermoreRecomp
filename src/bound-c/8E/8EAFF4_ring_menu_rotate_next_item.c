/*
 * $8E:AFF4 ring_menu_rotate_next_item, RTL, 16-bit A, 16-bit X and Y.
 * Rotate ring menu clockwise to select the next item.
 *
 * Increments the selected item index in the active ring menu category (`DP $95`): 1. Increments `category->active_index`
 * (`+$02`); wraps around to `0` if `>= item_count`. 2. Calculates new target angle using SNES hardware division:
 * `target_angle = ((item_index << 8) | 0x80) * 2 / item_count` 3. Stores target angle into `$7E:061D`. 4. Enters the
 * clockwise rotation loop at `$8E:B02C`.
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

SOE_ENTRY_DB(ring_menu_rotate_next_item, 0x9080D2, 0x8EB520, 0x8EB33D, 0x80858C)

SOE_BIND(ring_menu_rotate_next_item, 0x8EAFF4, RTL)
{
    bool kept;
    bool kept_2;

    SOE_AT(0xAFF4);
    r->y = DP16(r, 0x95u);
    r->a = (uint16_t)(ABSI16(r, 0x0002u, r->y) + 1u);
    if ((int16_t)(r->a - ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y)) >= 0) {
        SOE_AT(0xAFFF);
        r->a = 0u;
    }
    SOE_AT(0xB002);
    ABSI16(r, 0x0002u, r->y) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | 0x0080u));
    SOE_AT(0xB00E);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    kept = (r->a & 0x8000u) != 0;
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, kept);
    SOE_AT(0xB022);
    SOE_AT(0xB025);
    r->a = soe_db_read16(r, RDDIVL);
    ABS16(r, FLIGHT_PITCH_ANGLE_ADDR) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xB02C, r);
        r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) != 0) {
            SOE_AT(0xB034);
            r->y = 0x0DEBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            r->y = 0x0DDBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        }
        SOE_AT(0xB042);
        mode7_flight_sprite_render_bind(soe_pass(r));
        soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        r->a = (ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) + 4u) & 0x00FFu;
        DP16(r, 0x12u) = r->a;
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, ABS16(r, FLIGHT_PITCH_ANGLE_ADDR));
        r->a &= 0x00FFu;
        soe_cmp16(r, r->a, 4u);
        if ((int16_t)(r->a - 4u) < 0) {
            SOE_AT(0xB076);
            r->a = 3u;
            soe_nz16(r, r->a);
            play_sound_bind(soe_pass(r));
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            if ((r->a & 0x0200u) == 0) {
                SOE_AT(0xB0C8);
                r->a = ABS16(r, FLIGHT_PITCH_ANGLE_ADDR);
                ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xB085);
            r->y = DP16(r, 0x95u);
            r->a = (uint16_t)(ABSI16(r, 0x0002u, r->y) + 1u);
            if ((int16_t)(r->a - ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y)) >= 0) {
                SOE_AT(0xB090);
                r->a = 0u;
            }
            SOE_AT(0xB093);
            ABSI16(r, 0x0002u, r->y) = r->a;
            soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | 0x0080u));
            SOE_AT(0xB09F);
            r->a = soe_db_read16(r, RDMPYL);
            soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
            r->p |= SOE_M;
            soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
            kept_2 = (r->a & 0x8000u) != 0;
            soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
            r->p &= (uint8_t)~SOE_M;
            soe_carry(r, kept_2);
            SOE_AT(0xB0B3);
            SOE_AT(0xB0B6);
            r->a = soe_db_read16(r, RDDIVL);
            ABS16(r, FLIGHT_PITCH_ANGLE_ADDR) = r->a & 0x00FFu;
        }
        SOE_AT(0xB0C0);
        r->a = DP16(r, 0x12u);
        ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
        soe_nz16(r, r->a);
    }
}
