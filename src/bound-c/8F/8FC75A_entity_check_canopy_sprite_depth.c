/*
 * $8F:C75A entity_check_canopy_sprite_depth, RTS, 16-bit A, 16-bit X and Y.
 * Evaluate whether active entity is rendered in front of canopy layer.
 *
 * Evaluates whether active entity `<$4C>` is positioned in front of or behind the overhead canopy layer via
 * `Sprite_in_front_of_canopy_bit_12_8FC773` (`$8F:C773`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_sprite_depth_bind(soe_regs r);   /* $8F:C773 */

SOE_ENTRY_DB(entity_check_canopy_sprite_depth, 0x8FC773)

SOE_BIND(entity_check_canopy_sprite_depth, 0x8FC75A, RTS)
{
    SOE_AT(0xC75A);
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    entity_sprite_depth_bind(soe_pass(r));
}
