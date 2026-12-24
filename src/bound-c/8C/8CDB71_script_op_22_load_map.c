/*
 * $8C:DB71 script_op_22_load_map, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x22 loads a map at a tile.
 *
 * The handler loads the requested map/entrance word at `$7E:0ADB`, resets per-room state, places the party at the
 * requested tile, and begins the room-enter script before yielding the current script turn.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void spawn_characters_and_position_camera_bind(soe_regs r);   /* $8F:B434 */
void script_start_room_enter_script_bind(soe_regs r);   /* $8C:CE99 */

SOE_BIND(script_op_22_load_map, 0x8CDB71, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    bool kept;
    uint16_t kept_2;

    SOE_AT(0xDB71);
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    soe_call_rtl(0x8CCEE9u, r);   /* script_stop_all_threads */
    soe_call_rtl(0x8FB38Eu, r);   /* entities_frame_tick_update */
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    saved_a = (uint16_t)((r->a & 0x00FFu) << 3);
    SOE_PUSH(0xDB87, saved_a);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    saved_a_2 = (uint16_t)((r->a & 0x00FFu) << 3);
    SOE_PUSH(0xDB92, saved_a_2);
    kept = (((r->a & 0x00FFu) << 2) & 0x8000u) != 0;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    kept_2 = DP16(r, 0x82u);
    ABS16(r, CURRENT_ROOM_ID_ADDR) = r->a;
    soe_nz16(r, kept_2);
    soe_carry(r, kept);
    soe_call_rtl(0x908E90u, r);   /* reset_per_room_state */
    DP16(r, 0x48u) = saved_a_2;
    DP16(r, 0x46u) = saved_a;
    DP16(r, 0x44u) = 0u;
    r->a = saved_a;
    soe_nz16(r, r->a);
    spawn_characters_and_position_camera_bind(soe_pass(r));
    script_start_room_enter_script_bind(soe_pass(r));
    SOE_AT(0xDBB0);
    DP16(r, 0x83u) = 0u;
    DP16(r, 0x80u) = 0xFFFEu;
    r->a = 0xFFFEu;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
