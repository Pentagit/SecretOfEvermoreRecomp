/*
 * $80:C763 mode7_flight_cloud_layer_and_wind_stream_tick, RTS, 16-bit A, 16-bit X and Y.
 * Animates drifting cloud layers and wind speed streams during Mode 7 flight sequences.
 *
 * Low confidence — Animates drifting cloud layers and wind speed streams during Mode 7 flight sequences.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_OWN_DB(mode7_flight_cloud_layer_and_wind_stream_tick)

SOE_BIND(mode7_flight_cloud_layer_and_wind_stream_tick, 0x80C763, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xC763);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = RAM16(MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 0x0014u);
    if ((int16_t)(r->a - 0x0014u) < 0) {
        SOE_AT(0xC771);
        soe_cmp16(r, r->a, 0x000Au);
        if ((int16_t)(r->a - 0x000Au) >= 0) {
            SOE_AT(0xC7BA);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
    }
    SOE_AT(0xC776);
    r->a = RAM16(INTRO_CREDITS_LINE_MODE_ADDR);
    if (r->a != 0) {
        SOE_AT(0xC7A6);
        r->x = 0x5436u;
        r->y = 0x681Du;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
        r->x = 0x543Eu;
        r->y = 0x682Du;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
        SOE_AT(0xC7BA);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC77C);
    r->a = 0xC8ABu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->x = 0x56D2u;
    r->y = 0x681Du;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    r->x = 0x56D6u;
    r->y = 0x682Du;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    r->x = 0x56DAu;
    r->y = 0x683Du;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    SOE_AT(0xC7BA);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
