/*
 * $8C:DA67 move_entity_to_tile_position, RTS, 16-bit A, 16-bit X and Y.
 * Move an entity to tile coordinates.
 *
 * Handler of script opcode 0x6C. Evaluates the entity, reads two unsigned coordinate bytes, scales them by eight, and
 * enters shared path logic `$8C:DAA6`; that logic skips dead non-player entities and otherwise calls `$8F:AA82`. Returns
 * carry set. Host-side model: `docs/disassembly/script-vm/opcode-6c-walk-to-tile.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CDA69_bind(soe_regs r);   /* $8C:DA69 */

SOE_ENTRY_DB(move_entity_to_tile_position, 0x8CDA69)

SOE_BIND(move_entity_to_tile_position, 0x8CDA67, RTS)
{
    SOE_AT(0xDA67);
    DP16(r, 0x12u) = 0u;
    sub_8CDA69_bind(soe_pass(r));
}
