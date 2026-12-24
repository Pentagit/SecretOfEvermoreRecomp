/*
 * $8F:9DBD entity_cardinal_facing_direction_resolve, RTS, 16-bit A/X/Y.
 *
 * Calculates the 8-way facing direction (0, 2, 4, 6, 8, 10, 12, 14) and proximity distance
 * between target coordinates (X = target X, A = target Y) and entity coordinates at +$1A,y / +$1C,y in DB.
 * Stores facing direction to +$22,y, and if distance < 16, stores distance to +$64,y.
 */

#include "soe.h"
#include "soe_ram.h"

void sub_8F9E30_bind(soe_regs r);   /* $8F:9E30 */
void sub_8F9E3B_bind(soe_regs r);   /* $8F:9E3B */

SOE_ENTRY_DB(entity_cardinal_facing_direction_resolve, 0x8F9E30, 0x8F9E3B)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_cardinal_facing_direction_resolve, 0x8F9DBD, RTS)
{
    SOE_AT(0x9DBD);
    DP16(r, 0x14u) = (uint16_t)(r->a - ABSI16(r, 0x001Cu, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->x, ABSI16(r, 0x001Au, r->y));
    DP16(r, 0x12u) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0x9E0C);
        DP16(r, 0x12u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        r->a = DP16(r, 0x14u);
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0x9E27);
            DP16(r, 0x14u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
            r->a = 0x000Eu;
            soe_nz16(r, r->a);
            sub_8F9E30_bind(soe_pass(r));
            return;
        }
        SOE_AT(0x9E16);
        if (r->p & SOE_Z) {
            SOE_AT(0x9E1D);
            ABSI16(r, 0x0022u, r->y) = 0x000Cu;
            r->a = DP16(r, 0x12u);
            soe_nz16(r, r->a);
            sub_8F9E3B_bind(soe_pass(r));
            return;
        }
        SOE_AT(0x9E18);
        r->a = 0x000Au;
        soe_nz16(r, r->a);
        sub_8F9E30_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9DCC);
    if (r->p & SOE_Z) {
        SOE_AT(0x9DEE);
        r->a = DP16(r, 0x14u);
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0x9DFE);
            DP16(r, 0x14u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
            ABSI16(r, 0x0022u, r->y) = r->d;
            r->a = DP16(r, 0x14u);
            soe_nz16(r, r->a);
            sub_8F9E3B_bind(soe_pass(r));
            return;
        }
        SOE_AT(0x9DF2);
        if (r->p & SOE_Z) {
            SOE_AT(0x9E44);
            ABSI16(r, 0x0064u, r->y) = r->d;
            r->a = r->d;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9DF4);
        ABSI16(r, 0x0022u, r->y) = 8u;
        r->a = DP16(r, 0x14u);
        soe_nz16(r, r->a);
        sub_8F9E3B_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9DCE);
    r->a = DP16(r, 0x14u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a < 0) {
        SOE_AT(0x9DE3);
        DP16(r, 0x14u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        r->a = 2u;
        soe_nz16(r, r->a);
        sub_8F9E30_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9DD2);
    if (r->p & SOE_Z) {
        SOE_AT(0x9DD9);
        ABSI16(r, 0x0022u, r->y) = 4u;
        r->a = DP16(r, 0x12u);
        soe_nz16(r, r->a);
        sub_8F9E3B_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9DD4);
    r->a = 6u;
    soe_nz16(r, r->a);
    sub_8F9E30_bind(soe_pass(r));
}
