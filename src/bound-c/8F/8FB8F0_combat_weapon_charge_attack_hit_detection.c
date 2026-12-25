/*
 * $8F:B8F0 combat_weapon_charge_attack_hit_detection
 * (knowledge/routines/combat_weapon_charge_attack_hit_detection.md), RTL.
 *
 * Performs spatial collision and terrain obstruction checks for weapon attacks (shape 6):
 * - Reads current entity slot from DP $4C.
 * - Inspects active animation record descriptor pointer in +$06,X and +$07,X.
 * - If shape type is not 6, returns SEC (unobstructed).
 * - Probes four bounding corners against the Bank $7F map metatile collision grid.
 * - If any corner collides with an obstacle, plays weapon rebound SFX (index $2C from
 *   table $8C:8362 via $8C:82DC) and returns CLC (blocked).
 * - Otherwise returns SEC (unobstructed).
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u
void play_sound_bind(soe_regs r);   /* $8C:82DC */

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(combat_weapon_charge_attack_hit_detection, 0x8FB8F0, RTL)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t io_value_2;
    uint16_t before_2;
    uint16_t io_value_4;
    uint16_t io_value_6;
    uint8_t caller_db;

    SOE_AT(0xB8F0);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xB8F0, r->x);
    r->a = ABSI16(r, 0x0007u, r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB909);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB8F7);
    DP16(r, 0x27u) = r->a;
    DP16(r, 0x26u) = (uint16_t)(ABSI16(r, 0x0006u, r->x) + 1u);
    r->a = LONG16(SOE_DPPTR(r, 0x26u)) & 0x00FFu;
    soe_cmp16(r, r->a, 6u);
    if (r->a == 6u) {
        SOE_AT(0xB90B);
        r->a = LONG16(SOE_DPPTR(r, 0x26u) + 2u) | 0xFF00u;
        if ((r->a & 0x0080u) == 0) {
            SOE_AT(0xB918);
            r->a &= 0x00FFu;
        }
        SOE_AT(0xB91B);
        r->a += ABSI16(r, 0x001Cu, r->x);
        DP16(r, 0x14u) = r->a;
        r->a = (uint16_t)(((((r->a & 0x07F0u) >> 3) + 2u + ((((r->a & 0x07F0u) >> 2) & 1u) != 0 ? 1 : 0)) << 8 |
            (uint16_t)(((r->a & 0x07F0u) >> 3) + 2u + ((((r->a & 0x07F0u) >> 2) & 1u) != 0 ? 1 : 0)) >> 8) | ABS16(r,
                ROOM_METATILE_WIDTH_ADDR));
        soe_io_write16(WRMPYA, r->a);
        r->a = LONG16(SOE_DPPTR(r, 0x26u) + 1u) | 0xFF00u;
        r->y = 1u;
        if ((r->a & 0x0080u) == 0) {
            SOE_AT(0xB93F);
            r->a &= 0x00FFu;
        }
        SOE_AT(0xB942);
        r->a += ABSI16(r, 0x001Au, r->x);
        DP16(r, 0x12u) = r->a;
        soe_carry(r, (((r->a & 0x07F0u) >> 2) & 1u) != 0);
        r->a = soe_adc16(r, (r->a & 0x07F0u) >> 3, 2u);
        DP16(r, 0x16u) = r->a;
        io_value = soe_io_read16(RDMPYL);
        r->a = soe_adc16(r, r->a, io_value);
        r->x = r->a;
        SOE_LOAD(0xB957, r->x);
        r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
        SOE_LOAD(0xB95C, r->x);
        r->a = RAM16(0x10004u + r->x) ^ 0x0100u;
        if ((r->a & 0x0F00u) != 0) {
            SOE_AT(0xB96C);
            r->a = (((LONG16(SOE_DPPTR(r, 0x26u) + 3u) & 0x00FFu) + DP16(r, 0x12u)) & 0x07F0u) >> 2;
            before = r->a;
            r->a = (uint16_t)((before >> 1) - 2u);
            DP16(r, 0x18u) = r->a;
            io_value_2 = soe_io_read16(RDMPYL);
            soe_carry(r, (before & 1u) != 0);
            r->a = soe_adc16(r, r->a, io_value_2);
            r->x = r->a;
            SOE_LOAD(0xB985, r->x);
            r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
            SOE_LOAD(0xB98A, r->x);
            r->a = RAM16(0x10004u + r->x) ^ 0x0100u;
            r->y = 3u;
            if ((r->a & 0x0F00u) != 0) {
                SOE_AT(0xB997);
                r->y++;
                r->a = (((LONG16(SOE_DPPTR(r, 0x26u) + r->y) & 0x00FFu) + DP16(r, 0x14u)) & 0x07F0u) >> 2;
                before_2 = r->a;
                r->a = (uint16_t)((((before_2 >> 1) - 2u) << 8 | (uint16_t)((before_2 >> 1) - 2u) >> 8) | ABS16(r,
                    ROOM_METATILE_WIDTH_ADDR));
                soe_io_write16(WRMPYA, r->a);
                io_value_4 = soe_io_read16(RDMPYL);
                soe_carry(r, (before_2 & 1u) != 0);
                r->a = soe_adc16(r, DP16(r, 0x16u), io_value_4);
                r->x = r->a;
                SOE_LOAD(0xB9B6, r->x);
                r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
                SOE_LOAD(0xB9BB, r->x);
                r->a = RAM16(0x10004u + r->x) ^ 0x0100u;
                if ((r->a & 0x0F00u) != 0) {
                    SOE_AT(0xB9CB);
                    io_value_6 = soe_io_read16(RDMPYL);
                    r->a = soe_adc16(r, DP16(r, 0x18u), io_value_6);
                    r->x = r->a;
                    SOE_LOAD(0xB9D1, r->x);
                    r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
                    SOE_LOAD(0xB9D6, r->x);
                    r->a = RAM16(0x10004u + r->x) ^ 0x0100u;
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                    soe_bit_imm(r, r->a, 0x0F00u);
                    if ((r->a & 0x0F00u) != 0) {
                        SOE_AT(0xB9E3);
                        soe_carry(r, true);
                        return;
                    }
                } else {
                    SOE_AT(0xB9C8);
                }
            }
        } else {
            SOE_AT(0xB969);
        }
        SOE_AT(0xB9E5);
        caller_db = r->db;
        r->db = 0x8Fu;
        r->a = ROM16(0x8C8362u + 0x002Cu);
        r->x = 0x002Cu;
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xB9F5);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xB9F1);
        play_sound_bind(soe_pass(r));
        SOE_AT(0xB9F5);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xB909);
    soe_carry(r, true);
}
