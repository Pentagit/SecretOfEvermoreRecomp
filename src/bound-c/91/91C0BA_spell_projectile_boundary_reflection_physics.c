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

SOE_OWN_DB(spell_projectile_boundary_reflection_physics)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(spell_projectile_boundary_reflection_physics, 0x91C0BA, RTS)
{
    uint8_t caller_db;
    uint8_t before;
    bool kept;

    SOE_AT(0xC0BA);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = RAM16(JOYPAD1_TRIGGERED_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xC0C5);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC0C7);
    r->y = RAM16(WEATHER_PARTICLE_SLOT_INDEX_ADDR);
    DP16(r, 0x02u) = 0x0020u;
    r->a = 0x0020u;
    r->p |= SOE_M;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xC0D1, r);
        r->x = RAM16(0x00D3u);
        SOE_LOAD(0xC0D1, r->x);
        soe_cmp16(r, r->x, 0x0100u);
        if (r->x >= 0x0100u) {
            SOE_AT(0xC11B);
            r->p &= (uint8_t)~SOE_M;
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xC0D9);
        RAM8(LOW_OAM_TABLE_BUF_ADDR + 1u + r->x) = RAM8(0x0001u + r->y);
        RAM8(LOW_OAM_TABLE_BUF_ADDR + r->x) = RAM8(r->y);
        soe_set_a8(r, RAM8(r->y));
        r->p &= (uint8_t)~SOE_M;
        RAM16(LOW_OAM_TABLE_BUF_ADDR + 2u + r->x) = 0x347Fu;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 4u);
        RAM16(0x00D3u) = r->a;
        r->p |= SOE_M;
        soe_set_a8(r, RAM8(0x00D7u));
        before = SOE_A8(r);
        r->x = RAM16(0x00D5u);
        soe_set_a8(r, (uint8_t)(before << 1));
        soe_carry(r, (before & 0x80u) != 0);
        if ((int8_t)SOE_A8(r) < 0) {
            SOE_AT(0xC107);
            r->x++;
            RAM16(0x00D5u) = r->x;
            RAM8(0x00D7u) = 1u;
            RAM8(LOW_OAM_TABLE_BUF_ADDR + r->x) = 0u;
            soe_set_a8(r, 1u);
        } else {
            SOE_AT(0xC101);
            kept = (SOE_A8(r) & 0x80u) != 0;
            soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
            RAM8(0x00D7u) = SOE_A8(r);
            soe_carry(r, kept);
        }
        SOE_AT(0xC113);
        DP8(r, 0x02u)--;
        r->y += 4u;
        soe_nz8(r, DP8(r, 0x02u));
        if (DP8(r, 0x02u) == 0) {
            SOE_AT(0xC11B);
            r->p &= (uint8_t)~SOE_M;
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
    }
}
