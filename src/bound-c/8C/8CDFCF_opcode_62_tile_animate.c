/*
 * $8C:DFCF activate_background_tile_animation (knowledge/routines/activate_background_tile_animation.md), RTS, 16-bit A.
 *
 * Handler of script opcode 0x62 (tile_animate). Reads a channel-key byte into DP $06 and two 16-bit
 * words into DP $0A and DP $0C from the script stream [DP $82], advancing the script pointer by 5 bytes.
 * Calls $90:A2A2 (map_anim_tile_channel_search_or_activate) and returns with carry set.
 */

#include "soe.h"

void map_anim_tile_channel_search_or_activate_bind(soe_regs r);   /* $90:A2A2 */

SOE_ENTRY_DB(activate_background_tile_animation, 0x90A2A2)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(activate_background_tile_animation, 0x8CDFCF, RTS)
{
    SOE_AT(0xDFCF);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x06u) = r->a & 0x00FFu;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x0Au) = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x0Cu) = r->a;
    soe_nz16(r, DP16(r, 0x82u));
    map_anim_tile_channel_search_or_activate_bind(soe_pass(r));
    soe_carry(r, true);
}
