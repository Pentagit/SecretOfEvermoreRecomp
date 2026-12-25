/*
 * $90:DD58 projectile_motion_init_with_target_speed, RTS, 16-bit A, 16-bit X and Y.
 * Initialize projectile target speed attribute and resolve trajectory.
 *
 * Initializes projectile target speed attribute `+$28,Y` from parameter `$0A3F` and jumps to projectile velocity
 * resolver `func_90DD61` (`$90:DD61`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_motion_init_with_target_speed, 0x90DD58, RTS)
{
    uint16_t before;

    SOE_AT(0xDD58);
    ABSI16(r, 0x0028u, r->y) = ABS16(r, BOY_STATS_ADDR + 0x19u);
    SOE_AT(0xDD61);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before << 1);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDD75, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    r->a = LONG16(0x90000Eu + r->x);
    r->x = ABSI16(r, 0x001Au, r->y);
    SOE_LOAD(0xDD82, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0xDD88u + r->x)), r);   /* a jump: the handler returns for this routine */
}
