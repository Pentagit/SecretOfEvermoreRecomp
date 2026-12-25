/*
 * $8E:DF9F entity_init_bounding_box_and_active_flag, RTL, 16-bit A, 16-bit X and Y.
 * Configure entity bounding box dimensions and assert active instance flag.
 *
 * Sets bounding box dimensions `+$08,X = A` and `+$0A,X = A`, clears velocity vectors `+$12,X = 0` and `+$14,X = 0`, and
 * asserts active instance flag `+$18,X = 1`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_init_bounding_box_and_active_flag, 0x8EDF9F, RTL)
{
    SOE_AT(0xDF9F);
    ABSI16(r, 0x0008u, r->x) = r->a;
    ABSI16(r, 0x000Au, r->x) = r->a;
    ABSI16(r, 0x0012u, r->x) = 0u;
    ABSI16(r, 0x0014u, r->x) = 0u;
    ABSI16(r, 0x0018u, r->x) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
}
