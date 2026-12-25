/*
 * $8E:B19B mode7_vehicle_landing_touchdown_stepper, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 vehicle landing final touchdown descent to ground baseline.
 *
 * Executes the final ground touchdown phase for the Windwalker flying machine on the Mode 7 overworld map: 1. Lowers
 * camera altitude `$7E:0619` directly to ground baseline `$0015` (21 units). 2. Tilts horizon vanishing pitch line down
 * by $-4\text{px}$ (`$7E:061B -= 4`). 3. Executes one complete synchronous frame coordination tick (minimap radar,
 * flight heading, dual entity physics passes, cockpit occupants overlay sprites, OAM list compilation, and VBLANK
 * interrupt sync). Full disassembly and clean C reconstruction: `docs/disassembly/engine-core/mode7-landing.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(mode7_vehicle_landing_touchdown_stepper, 0x9080D2, 0x8EB33D, 0x80858C)

SOE_BIND(mode7_vehicle_landing_touchdown_stepper, 0x8EB19B, RTL)
{
    SOE_AT(0xB19B);
    ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) = 0x0015u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABS16(r, FLIGHT_HEADING_ANGLE_ADDR), 4u);
    ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) = r->a;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xB1B3);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->y = 0x0DDBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xB1C1);
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
}
