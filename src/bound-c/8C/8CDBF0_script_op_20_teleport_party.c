/*
 * $8C:DBF0 script_op_20_teleport_party, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x20 teleports the party to a tile.
 *
 * The handler reads X and Y tile bytes, scales each by eight, selects layer zero, and calls `$8F:B434` to place Boy and
 * Dog and center the camera.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void spawn_characters_and_position_camera_bind(soe_regs r);   /* $8F:B434 */

SOE_BIND(script_op_20_teleport_party, 0x8CDBF0, RTS)
{
    bool kept;

    SOE_AT(0xDBF0);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x46u) = (uint16_t)((r->a & 0x00FFu) << 3);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    kept = (((r->a & 0x00FFu) << 2) & 0x8000u) != 0;
    r->a = (uint16_t)((r->a & 0x00FFu) << 3);
    DP16(r, 0x48u) = r->a;
    DP16(r, 0x44u) = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    spawn_characters_and_position_camera_bind(soe_pass(r));
    soe_carry(r, true);
}
