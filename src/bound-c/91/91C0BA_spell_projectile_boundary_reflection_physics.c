/*
 * $91:C0BA spell_projectile_boundary_reflection_physics
 * (knowledge/routines/spell_projectile_boundary_reflection_physics.md), RTS, 16-bit A, X, Y.
 *
 * When JOYPAD1_TRIGGERED ($0106) bit 15 is clear, writes up to 32 weather particle OAM entries
 * from WEATHER_PARTICLE_SLOT_INDEX ($14EE) into LOW_OAM_TABLE_BUF ($7E:ABDE), advancing the
 * OAM cursor ($D3), high-OAM byte cursor ($D5), and high-OAM bitmask ($D7).
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_COUNT       0x02
#define DP_OAM_CURSOR  0xD3
#define DP_HI_CURSOR   0xD5
#define DP_HI_MASK     0xD7

SOE_BIND(spell_projectile_boundary_reflection_physics, 0x91C0BA, RTS)
{
    SOE_AT(0xC0BA);
    uint8_t saved_db = r->db;
    r->db = 0x7Eu;

    uint16_t trig = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    if ((trig & 0x8000u) != 0u) {
        r->a = trig;
        soe_nz16(r, trig);
        r->db = saved_db;
        return;
    }

    SOE_AT(0xC0C7);
    uint16_t y = ABS16(r, WEATHER_PARTICLE_SLOT_INDEX_ADDR);
    DP16(r, DP_COUNT) = 0x0020u;

    uint16_t x = DP16(r, DP_OAM_CURSOR);
    for (;;) {
        SOE_AT_LOOP(0xC0D1, r);
        if (x >= 0x0100u) {
            SOE_AT(0xC11B);
            r->a = 0x0020u;
            r->x = x;
            r->y = y;
            soe_nz16(r, 0u);
            soe_carry(r, true);
            break;
        }

        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 1u, x) = ABSI8(r, 0x0001u, y);
        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, x) = ABSI8(r, 0x0000u, y);
        LONG16(0x7EABE0u + x) = 0x347Fu;

        x = (uint16_t)(x + 4u);
        DP16(r, DP_OAM_CURSOR) = x;

        uint16_t hi_x = DP16(r, DP_HI_CURSOR);
        uint8_t mask = DP8(r, DP_HI_MASK);
        uint8_t shifted = (uint8_t)(mask << 1);
        if ((shifted & 0x80u) != 0u) {
            SOE_AT(0xC107);
            hi_x++;
            DP16(r, DP_HI_CURSOR) = hi_x;
            DP8(r, DP_HI_MASK) = 0x01u;
            ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, hi_x) = 0u;
        } else {
            shifted = (uint8_t)(shifted << 1);
            DP8(r, DP_HI_MASK) = shifted;
        }

        SOE_AT(0xC113);
        y = (uint16_t)(y + 4u);
        uint8_t rem = (uint8_t)(DP8(r, DP_COUNT) - 1u);
        DP8(r, DP_COUNT) = rem;
        if (rem == 0u) {
            SOE_AT(0xC11B);
            r->a = (uint16_t)((0x3400u) | DP8(r, DP_HI_MASK));
            r->x = hi_x;
            r->y = y;
            soe_nz16(r, 0u);
            soe_carry(r, false);
            break;
        }
        x = DP16(r, DP_OAM_CURSOR);
    }

    r->db = saved_db;
}
