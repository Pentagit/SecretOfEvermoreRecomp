/*
 * $8E:AE85 ring_menu_close_and_restore_screen, RTL, 16-bit A, 16-bit X and Y.
 * Close ring menu, free VRAM window buffers, and restore display layers.
 *
 * Executes complete teardown and screen restoration when closing the ring menu: 1. Deallocates dynamic circular window
 * mask buffers (`0x0DEB`, `0x0DDB`) in VRAM via `$90:80D2`. 2. Restores screen HDMA color window registers via
 * `$90:9876`. 3. Resets audio frequency filters and resumes standard BGM processing via `$8E:B520`. 4. Restores sprite
 * OAM allocations via `$8E:B33D`. 5. Unpauses world entity physics and resumes position integration via `$8F:C61E`. 6.
 * Flushes DMA queues and waits for VBlank sync via `$80:858C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void mode7_flight_sprite_render_bind(soe_regs r);   /* $8E:B520 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(ring_menu_close_and_restore_screen, 0x9080D2, 0x8EB520, 0x8EB33D, 0x80858C)

SOE_BIND(ring_menu_close_and_restore_screen, 0x8EAE85, RTL)
{
    SOE_AT(0xAE85);
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xAE8D);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->y = 0x0DDBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xAE9B);
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    mode7_flight_sprite_render_bind(soe_pass(r));
    soe_call_rtl(0x8EB33Du, r);   /* ring_draw_items */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
}
