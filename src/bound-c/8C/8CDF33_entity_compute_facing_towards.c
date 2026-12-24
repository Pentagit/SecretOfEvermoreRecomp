/*
 * $8C:DF33 entity_compute_facing_towards, RTL, 16-bit A, 16-bit X and Y.
 * Calculate 4-quadrant compass facing direction from source to target entity.
 *
 * Calculates the 4-way compass orientation for entity X to face entity Y: - Determines coordinate deltas: - `dx =
 * entity_x[+0x1A] - entity_y[+0x1A]` - `dy = entity_x[+0x1C] - entity_y[+0x1C]` - Calculates absolute values `abs(dx)`
 * and `abs(dy)`. - If `abs(dy) >= abs(dx)` (vertical axis dominance): - If `dy >= 0`: facing = `0` (North) - If `dy <
 * 0`: facing = `8` (South) - If `abs(dy) < abs(dx)` (horizontal axis dominance): - If `dx >= 0`: facing = `12` (West) -
 * If `dx < 0`: facing = `4` (East) - Stores resulting direction code (`0, 4, 8, 12`) into `entity_x + 0x22`
 * (`FACE_DIRECTION`). - Returns facing code in register A.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_compute_facing_towards, 0x8CDF33, RTL)
{
    SOE_AT(0xDF33);
    r->a = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x001Au, r->y));
    DP16(r, 0x12u) = r->a;
    if ((int16_t)r->a < 0) {
        SOE_AT(0xDF3E);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xDF42);
    DP16(r, 0x14u) = r->a;
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x1Au) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0xDF4F);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xDF53);
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if ((int16_t)(r->a - DP16(r, 0x14u)) >= 0) {
        SOE_AT(0xDF65);
        if ((int16_t)DP16(r, 0x1Au) < 0) {
            SOE_AT(0xDF6E);
            r->a = 8u;
            soe_nz16(r, r->a);
            SOE_AT(0xDF71);
            ABSI16(r, 0x0022u, r->x) = r->a;
            return;
        }
        SOE_AT(0xDF69);
        r->a = 0u;
        soe_nz16(r, r->a);
        SOE_AT(0xDF71);
        ABSI16(r, 0x0022u, r->x) = r->a;
        return;
    }
    SOE_AT(0xDF57);
    if ((int16_t)DP16(r, 0x12u) < 0) {
        SOE_AT(0xDF60);
        r->a = 4u;
        soe_nz16(r, r->a);
        SOE_AT(0xDF71);
        ABSI16(r, 0x0022u, r->x) = r->a;
        return;
    }
    SOE_AT(0xDF5B);
    r->a = 0x000Cu;
    soe_nz16(r, r->a);
    SOE_AT(0xDF71);
    ABSI16(r, 0x0022u, r->x) = r->a;
}
