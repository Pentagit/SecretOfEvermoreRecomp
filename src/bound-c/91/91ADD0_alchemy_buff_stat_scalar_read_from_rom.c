/*
 * $91:ADD0 alchemy_buff_stat_scalar_read_from_rom, RTL, 16-bit A, 16-bit X and Y.
 * Reads formula stat buff multipliers and duration scalars from ROM master tables $C4:5F17/$C4:5F37.
 *
 * Low confidence — Reads formula stat buff multipliers and duration scalars from ROM master tables $C4:5F17/$C4:5F37.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_OWN_DB(alchemy_buff_stat_scalar_read_from_rom)

SOE_BIND(alchemy_buff_stat_scalar_read_from_rom, 0x91ADD0, RTL)
{
    uint16_t saved_x;
    uint8_t caller_db;
    uint16_t saved_x_2;

    SOE_AT(0xADD0);
    DP16(r, 0x14u) = ROM16(0xC45F17u + r->x);
    r->a = ROM16(0xC45F37u + r->x);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xADDF);
        DP16(r, 0x12u) = r->a;
        saved_x = r->x;
        SOE_PUSH(0xADE1, saved_x);
        caller_db = r->db;
        r->db = 0x7Eu;
        r->x = 0u;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xADEB, r);
            r->a = ROM16(0xC45EB1u + r->x);
            if (r->a == DP16(r, 0x12u)) {
                SOE_AT(0xADF3);
                r->y = ROM16(0xC45C3Bu + r->x);
                r->a = RAM16(r->y) & ROM16(0xC45C81u + r->x);
                if (r->a != 0) {
                    SOE_AT(0xAE01);
                    saved_x_2 = r->x;
                    SOE_PUSH(0xAE01, saved_x_2);
                    r->x = RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + r->x);
                    SOE_LOAD(0xAE06, r->x);
                    r->a = (uint16_t)(((ROM16(0xC45BA5u + r->x) & 0x00FFu) << 8 | (ROM16(0xC45BA5u + r->x) & 0x00FFu) >> 8) |
                        ROM16(0xC45E6Bu + saved_x_2));
                    soe_io_write16(WRMPYA, r->a);
                    r->x = saved_x_2;
                    SOE_AT(0xAE1A);
                    r->a = soe_io_read16(RDMPYL);
                    if ((int16_t)(r->a - DP16(r, 0x14u)) >= 0) {
                        SOE_AT(0xAE23);
                        DP16(r, 0x14u) = r->a;
                    }
                }
            }
            SOE_AT(0xAE25);
            r->x += 2u;
            soe_cmp16(r, r->x, 0x0046u);
        } while ((int16_t)(r->x - 0x0046u) < 0);
        SOE_AT(0xAE2C);
        r->db = caller_db;
        r->a = DP16(r, 0x14u);
        r->x = saved_x;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xADDC);
    r->a = DP16(r, 0x14u);
    soe_nz16(r, r->a);
}
