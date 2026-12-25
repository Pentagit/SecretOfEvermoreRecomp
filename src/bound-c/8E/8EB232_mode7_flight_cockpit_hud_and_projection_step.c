/*
 * $8E:B232 mode7_flight_cockpit_hud_and_projection_step, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 flight cockpit HUD projection and compass step.
 *
 * Per-frame projection and HUD rendering step during Mode 7 overworld flight. Calculates perspective coordinate
 * transformations, animates vehicle cockpit overlays, and updates compass heading in the HUD.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(mode7_flight_cockpit_hud_and_projection_step, 0x9080D2, 0x8EB33D, 0x80858C)

SOE_BIND(mode7_flight_cockpit_hud_and_projection_step, 0x8EB232, RTL)
{
    bool kept;

    SOE_AT(0xB232);
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x0015u;
    r->y = DP16(r, 0x95u);
    soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0002u, r->y) << 8 | ABSI16(r, 0x0002u, r->y) >> 8) | 0x0080u));
    SOE_AT(0xB246);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    SOE_AT(0xB25A);
    SOE_AT(0xB25D);
    r->a = soe_db_read16(r, RDDIVL);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, 4u);
    ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xB270);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->y = 0x0DDBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xB27E);
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x002Au;
    r->y = DP16(r, 0x95u);
    soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0002u, r->y) << 8 | ABSI16(r, 0x0002u, r->y) >> 8) | 0x0080u));
    SOE_AT(0xB2AE);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    kept = (r->a & 0x8000u) != 0;
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    soe_carry(r, kept);
    SOE_AT(0xB2C2);
    SOE_AT(0xB2C5);
    r->a = soe_db_read16(r, RDDIVL);
    ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xB2D4);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->y = 0x0DDBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xB2E2);
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x002Cu;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xB30C);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->y = 0x0DDBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xB31A);
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x002Au;
    r->a = 0x002Au;
    soe_nz16(r, r->a);
}
