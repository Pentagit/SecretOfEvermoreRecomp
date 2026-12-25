/*
 * $90:DFDF math_vector_scale_and_hardware_division, RTL, 16-bit A, 16-bit X and Y.
 * Clamps scalar factors and computes signed vector division via SNES hardware division registers.
 *
 * Low confidence — Clamps scalar factors and computes signed vector division via SNES hardware division registers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_BIND(math_vector_scale_and_hardware_division, 0x90DFDF, RTL)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t io_value_4;

    SOE_AT(0xDFDF);
    if (r->a < 4u) {
        SOE_AT(0xDFE4);
        r->a = 4u;
    }
    SOE_AT(0xDFE7);
    if (r->a >= 0x03FFu) {
        SOE_AT(0xDFEC);
        r->a = 0x03FFu;
    }
    SOE_AT(0xDFEF);
    DP16(r, 0x12u) = r->a >> 2;
    r->a = (uint16_t)(DP16(r, 0x02u) << 2);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xE01A);
        soe_io_write16(WRDIVL, r->a);
        soe_io_write8(WRDIVB, DP8(r, 0x12u));
        soe_set_a8(r, DP8(r, 0x12u));
        SOE_AT(0xE02A);
        r->a = soe_io_read16(RDDIVL);
        DP16(r, 0x02u) = r->a;
    } else {
        SOE_AT(0xDFF9);
        soe_io_write16(WRDIVL, (uint16_t)((r->a - 1u) ^ 0xFFFFu));
        soe_io_write8(WRDIVB, DP8(r, 0x12u));
        soe_set_a8(r, DP8(r, 0x12u));
        io_value = soe_io_read16(RDDIVL);
        DP16(r, 0x02u) = (uint16_t)((0xFFFFu ^ io_value) + 1u);
    }
    SOE_AT(0xE033);
    r->a = (uint16_t)(DP16(r, 0x04u) << 1);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    soe_carry(r, (before & 0x8000u) != 0);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xE059);
        soe_io_write16(WRDIVL, r->a);
        soe_io_write8(WRDIVB, DP8(r, 0x12u));
        soe_set_a8(r, DP8(r, 0x12u));
        SOE_AT(0xE069);
        r->a = soe_io_read16(RDDIVL);
        DP16(r, 0x04u) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xE039);
    soe_io_write16(WRDIVL, (uint16_t)((r->a - 1u) ^ 0xFFFFu));
    soe_io_write8(WRDIVB, DP8(r, 0x12u));
    soe_set_a8(r, DP8(r, 0x12u));
    io_value_4 = soe_io_read16(RDDIVL);
    r->a = (uint16_t)((0xFFFFu ^ io_value_4) + 1u);
    DP16(r, 0x04u) = r->a;
    soe_nz16(r, r->a);
}
