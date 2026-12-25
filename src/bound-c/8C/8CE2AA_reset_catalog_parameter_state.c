/*
 * $8C:E2AA reset_catalog_parameter_state, RTS, 16-bit A, 16-bit X and Y.
 * Reset catalog parameter state.
 *
 * Handler of script opcode 0x88. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/88.md`, served at `soe://rom/assets/scripts/opcodes/88.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(reset_catalog_parameter_state, 0x8CE2AA, RTS)
{
    SOE_AT(0xE2AA);
    ABS16(r, SHOP_ITEM_STREAM_BUF_ADDR) = 0xFFFFu;
    ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR) = 0u;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
