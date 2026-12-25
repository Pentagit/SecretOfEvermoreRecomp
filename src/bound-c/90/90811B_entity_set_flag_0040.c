/**
 * Routine: $90:811B (entity_set_flag_0040)
 * Bank: $90 (ROM Offset: $10811B)
 * Calling convention: RTL
 */

#include "soe.h"

#define ENTITY_ANIM_FLAG_0040 0x0040u

void anim_start_record_bind(soe_regs r);

/**
 * Sets flag bit $0040 on the entity/slot at DB:Y (+0x10) and tail-jumps into
 * anim_start_record ($90:8124) with script record X.
 */
SOE_ENTRY_DB(entity_set_flag_0040, 0x908124)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_set_flag_0040, 0x90811B, RTL)
{
    SOE_AT(0x811B);
    r->a = ABSI16(r, 0x0010u, r->y) | 0x0040u;
    ABSI16(r, 0x0010u, r->y) = r->a;
    soe_nz16(r, r->a);
    anim_start_record_bind(soe_pass(r));
}
