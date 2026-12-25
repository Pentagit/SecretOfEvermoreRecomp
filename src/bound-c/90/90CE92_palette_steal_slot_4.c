/*
 * $90:CE92 palette_steal_slot_4, RTL, 16-bit A, 16-bit X and Y.
 * Evict and steal sprite palette slot 4 when dynamic pool is exhausted.
 *
 * Puts the palette in A into byte offset 4 of `$7E:1278`, which is sprite palette 2, whoever uses it. The enemy
 * allocator does this for the fifth distinct palette, spells do it for their own colours. If it already holds that
 * palette nothing is loaded.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(palette_steal_slot_4)

SOE_BIND(palette_steal_slot_4, 0x90CE92, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;

    SOE_AT(0xCE92);
    caller_db = r->db;
    r->db = 0x7Eu;
    soe_cmp16(r, r->a, RAM16(PALETTE_CYCLE_STEP_1_ADDR));
    if (r->a != RAM16(PALETTE_CYCLE_STEP_1_ADDR)) {
        SOE_AT(0xCEA3);
        saved_a = r->a;
        SOE_PUSH(0xCEA3, saved_a);
        soe_call_rtl(0x90CEB6u, r);   /* palette_steal_slot_4_free_entities */
        RAM16(PALETTE_CYCLE_STEP_1_ADDR) = saved_a;
        r->a = saved_a;
        r->x = 4u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
        r->db = caller_db;
        r->a = r->x;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCE9D);
    r->db = caller_db;
    r->a = 4u;
    r->x = 4u;
    soe_nz8(r, caller_db);
}
