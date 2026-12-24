/*
 * $8E:AD67 ring_close (knowledge/routines/ring_close.md), RTL.
 *
 * Ring menu exit restoration and window closure routine:
 * - Clears submenu state $034B.
 * - Restores stack pointer from $0B1F and pulls previous Y.
 * - Tests and clears bit 15 of $05A9; if set, saves Y to $7E:0090,X (X = $05A7).
 * - Sets DP $02 = $0010, DP $04 = $00E0 and calls $90:D020 and $90:CC69.
 * - Clears camera follow latch $143A.
 * - Closes window $034D via $8C:ADE5.
 * - Tests and clears bit 0 of $05AB; if set, closes window $03DD via $8C:ADE5.
 * - Clears bit 14 of $0F84.
 * - Clears $0BFB, $0BFD, $95, and $05AB.
 *
 * G1-UNTESTABLE: no entry state (the no-input reference never closes a ring menu)
 * Proven in the recomp instead: 19 C runs on a recorded alchemy replay stay identical to MesenCE
 * (SecretOfEvermoreRecomp docs/progress-internal.md, 2026-12-08).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ring_close ($8EAD67) [RTL]
 * - Test Method:      none: G1 cannot run it (no entry state (the no-input reference never closes a ring menu))
 * - Initial ROM ASM:  31 instructions (85 bytes)
 * - Compiled C ASM:   183 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   5.9x instructions vs ROM
 * - ASM Closeness:    unverified (prove it in a replay)
 * - Rating Hash:      4301ff8c26cb8b85
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_close, 0x90D020, 0x8CADE5)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(ring_close, 0x8EAD67, RTL)
{
    uint16_t pulled;

    SOE_AT(0xAD67);
    ABS16(r, RING_MENU_DEPTH_ADDR) = 0u;
    r->a = ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR);
    soe_tcs(0x8EAD6Du, r);
    pulled = soe_pull16(0x8EAD6Eu);
    soe_bit_imm(r, ABS16(r, RING_MENU_STATUS_FLAGS_ADDR), 0x8000u);
    ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) &= (uint16_t)~0x8000u;
    r->y = pulled;
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xAD77);
        r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
        SOE_LOAD(0xAD77, r->x);
        RAM16(0x0090u + r->x) = r->y;
    }
    SOE_AT(0xAD7F);
    DP16(r, 0x02u) = 0x0010u;
    DP16(r, 0x04u) = 0x00E0u;
    r->a = 0x00E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90D020u, r);   /* load_up_to_7_tile_families_from_map_palette */
    soe_call_rtl(0x90CC69u, r);   /* entities_sync_palette_slots_and_refresh_chr */
    ABS16(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    soe_bit_imm(r, ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR), 1u);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) &= (uint16_t)~1u;
    r->a = 1u;
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xADA3);
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    }
    SOE_AT(0xADAA);
    soe_bit_imm(r, ABS16(r, MAP_HEADER_FLAGS_ADDR), 0x4000u);
    ABS16(r, MAP_HEADER_FLAGS_ADDR) &= (uint16_t)~0x4000u;
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_X_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_Y_ADDR) = 0u;
    DP16(r, 0x95u) = 0u;
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = 0u;
    r->a = 0x4000u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
}
