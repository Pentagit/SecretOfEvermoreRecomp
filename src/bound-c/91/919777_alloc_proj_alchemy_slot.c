/*
 * $91:9777 alloc_proj_alchemy_slot, RTL, 16-bit A, 16-bit X and Y.
 * Find a free slot in the projectile-alchemy slot table.
 *
 * Returns in Y the first free slot of the 8-slot projectile-alchemy table (knowledge/wram/PROJ_ALCHEMY_SLOTS_BASE.md,
 * 118-byte stride), or Y = 0 when every slot is taken. A slot is free when its word at +$14 is zero. It only searches;
 * the caller fills the slot.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(alloc_proj_alchemy_slot)

SOE_BIND(alloc_proj_alchemy_slot, 0x919777, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x9777);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = 0x3564u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9780, r);
        r->a = RAM16(0x0014u + r->y);
        if (r->a == 0) {
            SOE_AT(0x9793);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0x9785);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0076u);
        r->y = r->a;
        soe_cmp16(r, r->a, 0x3914u);
        if ((int16_t)(r->a - 0x3914u) >= 0) {
            break;
        }
    }
    SOE_AT(0x9790);
    r->y = 0u;
    SOE_AT(0x9793);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
