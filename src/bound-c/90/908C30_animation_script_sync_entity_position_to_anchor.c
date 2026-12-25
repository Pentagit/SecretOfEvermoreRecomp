/*
 * $90:8C30 animation_script_sync_entity_position_to_anchor, RTS, 8-bit A, 16-bit X and Y.
 * Synchronize active entity position to anchor slot entity.
 *
 * Syncs active entity position to anchor slot entity `+$80,Y`. Reads X position `+$1A,X` into `<$46>`, Y position
 * `+$1C,X` into `<$48>`, elevation `+$18,X` into `<$44>`, and executes 3D position placement via
 * `entity_set_position_with_z` (`$8F:C2E4`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(animation_script_sync_entity_position_to_anchor, 0x8FC2E4)

SOE_BIND(animation_script_sync_entity_position_to_anchor, 0x908C30, RTS)
{
    SOE_AT(0x8C30);
    r->x = ABSI16(r, 0x0080u, r->y);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->x);
    DP16(r, 0x48u) = ABSI16(r, 0x001Cu, r->x);
    r->a = ABSI16(r, 0x0018u, r->x);
    DP16(r, 0x44u) = r->a;
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
