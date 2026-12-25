/*
 * $90:85C1 animation_script_record_step_vector_at_fca, RTS, 8-bit A, 16-bit X and Y.
 * Look up directional step vector and save coordinates to $0FCA..$0FCE.
 *
 * Reads directional step vector from table `$90:85DC,X` (indexed by orientation `+$22,Y`) into `$0FCA`, and copies
 * entity coordinates `+$1A,Y` and `+$1C,Y` into `$0FCC` and `$0FCE`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_record_step_vector_at_fca, 0x9085C1, RTS)
{
    SOE_AT(0x85C1);
    r->x = ABSI16(r, 0x0022u, r->y);
    SOE_LOAD(0x85C3, r->x);
    ABS16(r, MINIMAP_POI_SCAN_OFFSET_ADDR) = ROM16(0x9085DCu + r->x);
    ABS16(r, MINIMAP_POI_OFFSET_X_ADDR) = ABSI16(r, 0x001Au, r->y);
    r->a = ABSI16(r, 0x001Cu, r->y);
    ABS16(r, MINIMAP_POI_OFFSET_Y_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
