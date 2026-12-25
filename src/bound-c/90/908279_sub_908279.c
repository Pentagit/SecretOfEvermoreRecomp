/**
 * Routine: $90:8279 (sub_908279)
 * Bank: $90 (ROM Offset: $108279)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"

#define ENTITY_TYPE_ALT_ANIM_ROM  0x8E0036u
#define ENTITY_TYPE_IDLE_ANIM_ROM 0x8E0032u

void anim_start_record_bind(soe_regs r);

/**
 * Selects alternate (+0x36) or idle (+0x32) animation script ID from the
 * parent entity's $8E:0000 descriptor based on +0x64 and tail-jumps to $90:8124.
 */
SOE_ENTRY_DB(sub_908279, 0x908124)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_908279, 0x908279, RTL)
{
    SOE_AT(0x8279);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0x827B, r->x);
    if ((ABSI16(r, 0x0064u, r->y) & 0x00FFu) == 0) {
        SOE_AT(0x8293);
        r->a = LONG16(0x8E0032u + r->x);
        r->x = r->a;
        soe_nz16(r, r->x);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x8286);
    r->a = LONG16(0x8E0036u + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
}
