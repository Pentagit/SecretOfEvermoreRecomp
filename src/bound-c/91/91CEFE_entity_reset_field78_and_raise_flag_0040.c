/*
 * $91:CEFE entity_reset_field78_and_raise_flag_0040, RTL, 16-bit A, 16-bit X and Y.
 * Clear entity field +$78 and raise flag $0040.
 *
 * Zeroes the word at +$78 of the entity in X and sets bit $0040 in its +$10 flag word
 * (routines/entity_set_flag_0040.md). Called by most alchemy cast handlers right after they pick their target. What +$78
 * holds is not known yet.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */

SOE_OWN_DB(entity_reset_field78_and_raise_flag_0040)

SOE_BIND(entity_reset_field78_and_raise_flag_0040, 0x91CEFE, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;

    SOE_AT(0xCEFE);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(0x0078u + r->x) = 0u;
    saved_y = r->y;
    r->y = r->x;
    r->x = 0x413Eu;
    soe_nz16(r, r->x);
    entity_set_flag_0040_bind(soe_pass(r));
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
