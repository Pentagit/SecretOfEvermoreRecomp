/*
 * $8E:B0CF mode7_flight_descent_step, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 flight altitude descent step handler.
 *
 * Handles vehicle altitude decrease (descent) during Mode 7 overworld flight. Plays engine sound, adjusts camera pitch
 * and flight elevation in $0619, and recalculates perspective projection math.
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

void play_sound_bind(soe_regs r);   /* $8C:82DC */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(mode7_flight_descent_step, 0x8EB33D, 0x80858C)

SOE_BIND(mode7_flight_descent_step, 0x8EB0CF, RTL)
{
    bool kept;

    SOE_AT(0xB0CF);
    r->a = 1u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x00FCu;
    r->y = DP16(r, 0x95u);
    soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0002u, r->y) << 8 | ABSI16(r, 0x0002u, r->y) >> 8) | 0x0080u));
    SOE_AT(0xB0EA);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->p &= (uint8_t)~SOE_M;
    SOE_AT(0xB0FE);
    SOE_AT(0xB101);
    r->a = soe_db_read16(r, RDDIVL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x0054u);
    ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xB10C, r);
        soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
        soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, FLIGHT_CRUISE_SPEED_ADDR), 0x000Au);
        if ((int16_t)(r->a - 0x002Au) < 0) {
            break;
        }
        SOE_AT(0xB134);
        ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = r->a;
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, FLIGHT_HEADING_ANGLE_ADDR), 4u);
        r->a &= 0x00FFu;
        ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xB146);
    r->y = DP16(r, 0x95u);
    soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0002u, r->y) << 8 | ABSI16(r, 0x0002u, r->y) >> 8) | 0x0080u));
    SOE_AT(0xB154);
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    kept = (r->a & 0x8000u) != 0;
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, kept);
    SOE_AT(0xB168);
    SOE_AT(0xB16B);
    r->a = soe_db_read16(r, RDDIVL);
    ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x0028u;
    r->a = 0x0028u;
    soe_nz16(r, r->a);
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
