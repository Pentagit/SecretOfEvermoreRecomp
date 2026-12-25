/**
 * Routine: $90:824B (entity_anim_set_walk)
 * Bank: $90 (ROM Offset: $10824B)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"

#define ENTITY_TYPE_WALK_ANIM_ROM   0x8E0034u
#define ENTITY_TYPE_IDLE_ANIM_ROM   0x8E0032u

void anim_start_record_bind(soe_regs r);

/**
 * Selects walk or idle animation script ID from the parent entity's $8E:0000
 * descriptor based on movement state (+0x64) and tail-jumps to $90:8124.
 */
SOE_ENTRY_DB(entity_anim_set_walk, 0x908124)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_anim_set_walk, 0x90824B, RTL)
{
    SOE_AT(0x824B);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0x824D, r->x);
    if ((ABSI16(r, 0x0064u, r->y) & 0x00FFu) == 0) {
        SOE_AT(0x8293);
        r->a = LONG16(0x8E0032u + r->x);
        r->x = r->a;
        soe_nz16(r, r->x);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x8258);
    r->a = LONG16(0x8E0034u + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
}
