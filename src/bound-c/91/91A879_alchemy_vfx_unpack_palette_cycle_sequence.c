/*
 * $91:A879 alchemy_vfx_unpack_palette_cycle_sequence, RTS, 16-bit A, 16-bit X and Y.
 * Unpack palette color cycle sequence from script table to registers.
 *
 * If palette cycling is inactive (`$15CC == 0`), unpacks sequence count, speed, and 26 color cycle steps from script
 * table `$91:0000,X` into animation registers `$1592..$1598+Y`, updating script PC `+$14,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_unpack_palette_cycle_sequence, 0x91A879, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA879);
    r->a = ABS16(r, DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xA880);
        r->x = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABS16(r, DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR) = LONG16(0x910000u + r->x);
        r->x += 2u;
        r->a = LONG16(0x910000u + r->x);
        ABS16(r, ALCHEMY_PALETTE_CYCLE_SPEED_ADDR) = r->a;
        saved_y = r->y;
        SOE_PUSH(0xA895, saved_y);
        r->x += 2u;
        r->y = 0u;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xA89B, r);
            r->a = (uint16_t)((LONG16(0x910000u + r->x) & 0x00FFu) << 1);
            ABSI16(r, ALCHEMY_PALETTE_CYCLE_STEPS_ADDR, r->y) = r->a;
            r->y += 2u;
            r->x++;
            soe_cmp16(r, r->y, 0x0034u);
        } while (r->y != 0x0034u);
        SOE_AT(0xA8AE);
        ABSI16(r, 0x0014u, saved_y) = r->x;
        r->a = r->x;
        r->y = saved_y;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xA87E);
    soe_carry(r, false);
}
