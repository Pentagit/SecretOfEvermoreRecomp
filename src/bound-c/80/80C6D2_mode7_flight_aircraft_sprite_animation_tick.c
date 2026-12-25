/*
 * $80:C6D2 mode7_flight_aircraft_sprite_animation_tick, RTS, 16-bit A, 16-bit X and Y.
 * Ticks Windwalker aircraft sprite animation bytecode and schedules updated banking tiles for VRAM DMA.
 *
 * Ticks Windwalker aircraft sprite animation bytecode and schedules updated banking tiles for VRAM DMA during Mode 7
 * flight. Evaluates aircraft banking angle and heading, dispatches animation script VM handlers at `$90:80CE`, restores
 * caller data bank (`PLB`), and returns via `RTS`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_OWN_DB(mode7_flight_aircraft_sprite_animation_tick)

SOE_BIND(mode7_flight_aircraft_sprite_animation_tick, 0x80C6D2, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xC6D2);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = RAM16(MODE7_FLIGHT_STATE_ADDR);
    if (r->a != 4u) {
        SOE_AT(0xC6E0);
        if (r->a != 5u) {
            SOE_AT(0xC6E5);
            soe_cmp16(r, r->a, 2u);
            if ((int16_t)(r->a - 2u) < 0) {
                SOE_AT(0xC713);
                r->a = RAM16(INTRO_CREDITS_LINE_MODE_ADDR);
                if (r->a == 0) {
                    SOE_AT(0xC719);
                    r->x = 0x544Au;
                    r->y = 0x681Du;
                    soe_nz16(r, r->x);
                    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
                    r->a = 0xBB6Bu;
                    r->x = 0u;
                    soe_nz16(r, r->x);
                    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
                    SOE_AT(0xC761);
                    r->db = caller_db;
                    soe_nz8(r, caller_db);
                    return;
                }
            } else {
                SOE_AT(0xC6EA);
                r->x = 0x41BEu;
                r->y = 0x683Du;
                soe_nz16(r, r->x);
                soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
                r->x = RAM16(DOG_FORM_INDEX_ADDR);
                SOE_LOAD(0xC6F8, r->x);
                r->a = ROM16(0x80C707u + r->x);
                r->x = r->a;
                r->y = 0x682Du;
                soe_nz16(r, r->y);
                soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
                r->db = caller_db;
                soe_nz8(r, caller_db);
                return;
            }
        }
    }
    SOE_AT(0xC72F);
    r->a = RAM16(MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 4u);
    if (r->a != 4u) {
        SOE_AT(0xC74D);
        r->x = 0x543Au;
        r->y = 0x681Du;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
        r->x = 0x5442u;
        r->y = 0x682Du;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
        SOE_AT(0xC761);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC737);
    r->x = 0x5436u;
    r->y = 0x681Du;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    r->x = 0x543Eu;
    r->y = 0x682Du;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    SOE_AT(0xC761);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
