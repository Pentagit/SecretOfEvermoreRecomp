/*
 * $8E:B1DA mode7_flight_ascent_step, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 flight altitude ascent step handler.
 *
 * Handles vehicle altitude increase (climb/ascent) during Mode 7 overworld flight, updating elevation in $0619 and pitch
 * in $061B with climb audio feedback.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(mode7_flight_ascent_step, 0x9080D2, 0x8EB33D, 0x80858C)

SOE_BIND(mode7_flight_ascent_step, 0x8EB1DA, RTL)
{
    SOE_AT(0xB1DA);
    r->a = 2u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xB1E1, r);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, FLIGHT_CRUISE_SPEED_ADDR), 0x000Au);
        soe_cmp16(r, r->a, 0x00FFu);
        if ((int16_t)(r->a - 0x00FFu) >= 0) {
            SOE_AT(0xB231);
            return;
        }
        SOE_AT(0xB1ED);
        ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, FLIGHT_HEADING_ANGLE_ADDR), 4u);
        ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a & 0x00FFu;
        r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) != 0) {
            SOE_AT(0xB205);
            r->y = 0x0DEBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            r->y = 0x0DDBu;
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        }
        SOE_AT(0xB213);
        soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
        soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    }
}
