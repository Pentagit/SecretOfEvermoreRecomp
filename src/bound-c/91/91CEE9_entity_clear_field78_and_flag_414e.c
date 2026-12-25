/*
 * $91:CEE9 entity_clear_field78_and_flag_414e, RTL, 16-bit A, 16-bit X and Y.
 * Entity field $78 reset and status flag $414E bitmask raiser.
 *
 * Clears entity state word `+$78,X` and invokes `entity_set_flag_0040` (`$90:811B`) with parameter mask `$414E` to raise
 * status bits on entity flag word `+$10,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */

SOE_OWN_DB(entity_clear_field78_and_flag_414e)

SOE_BIND(entity_clear_field78_and_flag_414e, 0x91CEE9, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;

    SOE_AT(0xCEE9);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(0x0078u + r->x) = 0u;
    saved_y = r->y;
    r->y = r->x;
    r->x = 0x414Eu;
    soe_nz16(r, r->x);
    entity_set_flag_0040_bind(soe_pass(r));
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
