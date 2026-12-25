/*
 * $8F:D3DC ai_drift_east, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $16 DRIFT_EAST — keep walking, re-pick mostly east.
 *
 * Moves on and on, east three times in four whenever it re-picks.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(ai_drift_east, 0x90824B)

SOE_BIND(ai_drift_east, 0x8FD3DC, RTL)
{
    SOE_AT(0xD3DC);
    r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xD3E4);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x001Au, r->y) + ABSI16(r, 0x001Cu, r->y)), 8u);
        r->a &= 0x000Fu;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xD3F4);
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xD3F8);
    random_number_generator_bind(soe_pass(r));
    r->a &= 0x000Fu;
    soe_cmp16(r, r->a, 2u);
    if (r->a < 2u) {
        SOE_AT(0xD413);
        r->a = 8u;
        soe_nz16(r, r->a);
        SOE_AT(0xD40C);
        ABSI16(r, 0x0022u, r->y) = r->a;
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD404);
    soe_cmp16(r, r->a, 4u);
    if (r->a < 4u) {
        SOE_AT(0xD418);
        r->a = 0u;
        soe_nz16(r, r->a);
        SOE_AT(0xD40C);
        ABSI16(r, 0x0022u, r->y) = r->a;
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD409);
    r->a = 4u;
    soe_nz16(r, r->a);
    SOE_AT(0xD40C);
    ABSI16(r, 0x0022u, r->y) = r->a;
    entity_anim_set_walk_bind(soe_pass(r));
}
