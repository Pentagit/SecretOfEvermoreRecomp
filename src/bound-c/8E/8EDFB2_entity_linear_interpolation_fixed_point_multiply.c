/*
 * $8E:DFB2 entity_linear_interpolation_fixed_point_multiply, RTL, 16-bit A, 16-bit X and Y.
 * Computes fixed-point linear interpolation between entity coordinate endpoints via hardware multiplication.
 *
 * Low confidence — Computes fixed-point linear interpolation between entity coordinate endpoints via hardware
 * multiplication.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_BIND(entity_linear_interpolation_fixed_point_multiply, 0x8EDFB2, RTL)
{
    uint16_t io_value;
    uint16_t io_value_2;
    uint16_t io_value_4;
    uint16_t io_value_6;

    SOE_AT(0xDFB2);
    ABSI16(r, 0x000Eu, r->x) = ABSI16(r, 0x000Au, r->x);
    ABSI16(r, 0x0016u, r->x) = 0u;
    ABSI16(r, 0x0010u, r->x) = (uint16_t)(ABSI16(r, 0x000Cu, r->x) - ABSI16(r, 0x0006u, r->x));
    if (ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) != 0) {
        SOE_AT(0xDFCA);
        r->a = ABSI16(r, 0x0010u, r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xDFE3);
            r->a = (uint16_t)((((r->a ^ 0xFFFFu) + 1u) << 8 | (uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 8) | ABSI16(r,
                DIRECT_PAGE_BLOCK_ADDR, r->x));
            soe_io_write16(WRMPYA, r->a);
            SOE_AT(0xDFF1);
            r->a = soe_io_read16(RDMPYL);
            ABSI16(r, 0x0016u, r->x) = (uint16_t)((r->a ^ 0xFFFFu) + 1u);
        } else {
            SOE_AT(0xDFCF);
            soe_io_write16(WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x)));
            SOE_AT(0xDFD9);
            r->a = soe_io_read16(RDMPYL);
            ABSI16(r, 0x0016u, r->x) = r->a;
        }
    }
    SOE_AT(0xDFFD);
    if (ABSI16(r, 0x0002u, r->x) != 0) {
        SOE_AT(0xE002);
        ABSI16(r, 0x0016u, r->x) = (uint16_t)(ABSI16(r, 0x0014u, r->x) + ABSI16(r, 0x0016u, r->x));
        r->a = ABSI16(r, 0x0010u, r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xE023);
            r->a = (uint16_t)((((r->a ^ 0xFFFFu) + 1u) << 8 | (uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 8) | ABSI16(r, 0x0002u, r->x));
            soe_io_write16(WRMPYA, r->a);
            io_value_2 = soe_io_read16(RDMPYL);
            r->a = (uint16_t)(ABSI16(r, 0x0014u, r->x) - io_value_2);
        } else {
            SOE_AT(0xE011);
            soe_io_write16(WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABSI16(r, 0x0002u, r->x)));
            io_value = soe_io_read16(RDMPYL);
            r->a = (uint16_t)(ABSI16(r, 0x0014u, r->x) + io_value);
        }
        SOE_AT(0xE037);
        ABSI16(r, 0x0014u, r->x) = r->a;
    }
    SOE_AT(0xE03A);
    if (ABSI16(r, 0x0004u, r->x) != 0) {
        SOE_AT(0xE03F);
        r->a = (uint16_t)(ABSI16(r, 0x0010u, r->x) - ABSI16(r, 0x0012u, r->x));
        if ((int16_t)r->a < 0) {
            SOE_AT(0xE05D);
            r->a = (uint16_t)((((r->a ^ 0xFFFFu) + 1u) << 8 | (uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 8) | ABSI16(r, 0x0004u, r->x));
            soe_io_write16(WRMPYA, r->a);
            io_value_6 = soe_io_read16(RDMPYL);
            ABSI16(r, 0x0016u, r->x) -= io_value_6;
        } else {
            SOE_AT(0xE048);
            soe_io_write16(WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABSI16(r, 0x0004u, r->x)));
            io_value_4 = soe_io_read16(RDMPYL);
            ABSI16(r, 0x0016u, r->x) += io_value_4;
        }
    }
    SOE_AT(0xE074);
    r->a = ABSI16(r, 0x0016u, r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xE07F);
        r->a = (uint16_t)((r->a << 8 | r->a >> 8) | 0xFF00u);
        SOE_AT(0xE083);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x000Au, r->x));
        ABSI16(r, 0x000Au, r->x) = r->a;
        return;
    }
    SOE_AT(0xE079);
    r->a = r->a >> 8;
    SOE_AT(0xE083);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x000Au, r->x));
    ABSI16(r, 0x000Au, r->x) = r->a;
}
