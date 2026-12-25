/*
 * $80:B01D math_fixed_point_sin_cos_multiply, RTL, 16-bit A, 16-bit X and Y.
 * Computes fixed-point sine and cosine projections using hardware multiplier registers.
 *
 * Low confidence — Computes fixed-point sine and cosine projections using hardware multiplier registers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_OWN_DB(math_fixed_point_sin_cos_multiply)

SOE_BIND(math_fixed_point_sin_cos_multiply, 0x80B01D, RTL)
{
    uint8_t caller_db;
    bool kept;
    bool kept_2;

    SOE_AT(0xB01D);
    caller_db = r->db;
    r->db = 0x80u;
    r->x = (uint16_t)((r->a & 0x00FFu) << 1);
    SOE_LOAD(0xB024, r->x);
    r->a = DP16(r, 0x06u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB02F);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xB04E);
            r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) & 0x00FFu) << 8 | (((uint16_t)((r->a ^ 0xFFFFu) + 1u)
                >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u));
            soe_io_write16(WRMPYA, r->a);
            SOE_AT(0xB05E);
            r->a = soe_io_read16(RDMPYL);
            r->a = (uint16_t)(((((r->a ^ 0xFFFFu) + 1u) << 1) << 8 | (uint16_t)(((r->a ^ 0xFFFFu) + 1u) << 1) >> 8) | 0xFF00u);
            DP16(r, 0x04u) = r->a;
        } else {
            SOE_AT(0xB035);
            soe_io_write16(WRMPYA, (uint16_t)((((r->a >> 1) & 0x00FFu) << 8 | ((r->a >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u)));
            SOE_AT(0xB041);
            r->a = soe_io_read16(RDMPYL);
            DP16(r, 0x04u) = (uint16_t)(r->a << 1) >> 8;
        }
        SOE_AT(0xB06D);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 0x0080u);
        r->x = r->a & 0x01FFu;
        SOE_LOAD(0xB075, r->x);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xB095);
            r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) & 0x00FFu) << 8 | (((uint16_t)((r->a ^ 0xFFFFu) + 1u)
                >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u));
            soe_io_write16(WRMPYA, r->a);
            SOE_AT(0xB0A5);
            r->a = soe_io_read16(RDMPYL);
            kept = (((r->a ^ 0xFFFFu) + 1u) & 0x8000u) != 0;
            r->a = (uint16_t)(((((r->a ^ 0xFFFFu) + 1u) << 1) << 8 | (uint16_t)(((r->a ^ 0xFFFFu) + 1u) << 1) >> 8) | 0xFF00u);
            DP16(r, 0x02u) = r->a;
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_carry(r, kept);
            return;
        }
        SOE_AT(0xB07C);
        soe_io_write16(WRMPYA, (uint16_t)((((r->a >> 1) & 0x00FFu) << 8 | ((r->a >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u)));
        SOE_AT(0xB088);
        r->a = soe_io_read16(RDMPYL);
        kept_2 = (r->a & 0x8000u) != 0;
        r->a = (uint16_t)(r->a << 1) >> 8;
        DP16(r, 0x02u) = r->a;
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, kept_2);
        return;
    }
    SOE_AT(0xB02C);
    SOE_AT(0xB0B6);
    r->a = ROM16(0x8088A3u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xB0D8);
        r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) & 0x00FFu) << 8 | (((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1)
            & 0x00FFu) >> 8) | DP16(r, 0x06u));
        soe_io_write16(WRMPYA, r->a);
        SOE_AT(0xB0E8);
        r->a = soe_io_read16(RDMPYL);
        r->a = (uint16_t)((((((r->a ^ 0xFFFFu) + 1u) << 1) - DP16(r, 0x06u)) << 8 | (uint16_t)((((r->a ^ 0xFFFFu) + 1u) << 1) -
            DP16(r, 0x06u)) >> 8) | 0xFF00u);
        DP16(r, 0x04u) = r->a;
    } else {
        SOE_AT(0xB0BC);
        soe_io_write16(WRMPYA, (uint16_t)((((r->a >> 1) & 0x00FFu) << 8 | ((r->a >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u)));
        SOE_AT(0xB0C8);
        r->a = soe_io_read16(RDMPYL);
        DP16(r, 0x04u) = (uint16_t)((r->a << 1) + DP16(r, 0x06u)) >> 8;
    }
    SOE_AT(0xB0FA);
    r->x = (r->x + 0x0080u) & 0x01FFu;
    SOE_LOAD(0xB102, r->x);
    r->a = ROM16(0x8088A3u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xB125);
        r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) & 0x00FFu) << 8 | (((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1)
            & 0x00FFu) >> 8) | DP16(r, 0x06u));
        soe_io_write16(WRMPYA, r->a);
        SOE_AT(0xB135);
        r->a = soe_io_read16(RDMPYL);
        soe_carry(r, true);
        r->a = soe_sbc16(r, (uint16_t)(((r->a ^ 0xFFFFu) + 1u) << 1), DP16(r, 0x06u));
        r->a = (uint16_t)((r->a << 8 | r->a >> 8) | 0xFF00u);
        DP16(r, 0x02u) = r->a;
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xB109);
    soe_io_write16(WRMPYA, (uint16_t)((((r->a >> 1) & 0x00FFu) << 8 | ((r->a >> 1) & 0x00FFu) >> 8) | DP16(r, 0x06u)));
    SOE_AT(0xB115);
    r->a = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x06u));
    r->a = r->a >> 8;
    DP16(r, 0x02u) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
