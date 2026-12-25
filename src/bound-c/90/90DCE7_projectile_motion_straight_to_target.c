/*
 * $90:DCE7 projectile_motion_straight_to_target, RTL, 16-bit A, 16-bit X and Y.
 * Projectile routine $0A — fly straight to the target point.
 *
 * Script-path setup: the projectile flies straight from its start to the target point, its speed from opcode 0xB5's last
 * operand, and from then on falls (per-tick routine `$0E`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_motion_straight_to_target, 0x90DCE7, RTL)
{
    uint16_t before;
    uint16_t before_2;

    SOE_AT(0xDCE7);
    ABSI16(r, 0x0026u, r->y) = 0x000Eu;
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x0020u, r->y) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x0022u, r->y), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    r->a = ABSI16(r, 0x0024u, r->y);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rtl(0x90DFDFu, r);   /* math_vector_scale_and_hardware_division */
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before_2 = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before_2 << 1);
    ABSI16(r, 0x0020u, r->y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before_2 & 0x8000u) != 0);
}
