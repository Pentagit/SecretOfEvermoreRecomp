/*
 * $90:CEB6 palette_steal_slot_4_free_entities, RTL, 16-bit A, 16-bit X and Y.
 * Reclaim stolen CGRAM palette slot 4 from active entity pool.
 *
 * Reclaims CGRAM palette slot 4 from entity pool. Sets data bank to `$7E`. Checks primary entity `$3DDF` and companion
 * entity `$3DE1`; if present, invokes `func_90CED6` to clear stolen palette flags and mark slot 4 available for alchemy
 * VFX.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_restore_stolen_palette_slot_4_bind(soe_regs r);   /* $90:CED6 */

SOE_OWN_DB(palette_steal_slot_4_free_entities)

SOE_BIND(palette_steal_slot_4_free_entities, 0x90CEB6, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0xCEB6);
    caller_db = r->db;
    r->db = 0x7Eu;
    saved_x = r->x;
    saved_y = r->y;
    r->p |= SOE_M;
    r->y = RAM16(ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    if (r->y != 0) {
        SOE_AT(0xCEC5);
        entity_restore_stolen_palette_slot_4_bind(soe_pass(r));
    }
    SOE_AT(0xCEC8);
    r->y = RAM16(ACTIVE_COMPANION_HEAD_ADDR);
    soe_nz16(r, r->y);
    if (r->y != 0) {
        SOE_AT(0xCECD);
        entity_restore_stolen_palette_slot_4_bind(soe_pass(r));
    }
    SOE_AT(0xCED0);
    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
