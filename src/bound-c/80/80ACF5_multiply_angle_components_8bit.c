/*
 * $80:ACF5 multiply_angle_components_8bit (knowledge/routines/multiply_angle_components_8bit.md),
 * RTL, 16-bit A, X, Y.
 *
 * Unsigned 8-bit x 16-bit multiply via hardware WRMPYA/WRMPYB/RDMPYL ($4202/$4203/$4216):
 * computes (uint8_t)A * DP $06 into 32-bit DP $02..$05.
 */
#include "soe.h"

#define DP_PROD_LO   0x02
#define DP_PROD_MID  0x03
#define DP_PROD_HI   0x04
#define DP_FACTOR16  0x06
#define DP_FACTOR8   0x12

#define REG_WRMPYA16 0x004202u
#define REG_RDMPYL   0x004216u

SOE_BIND(multiply_angle_components_8bit, 0x80ACF5, RTL)
{
    SOE_AT(0xACF5);
    DP16(r, DP_PROD_HI) = 0u;
    DP16(r, DP_PROD_LO) = 0u;
    DP16(r, DP_FACTOR8) = r->a;

    uint16_t f16 = DP16(r, DP_FACTOR16);
    uint16_t f8 = DP16(r, DP_FACTOR8);
    soe_io_write16(REG_WRMPYA16, (f16 & 0xFF00u) | f8);
    SOE_AT(0xAD07);
    uint16_t hi_prod = soe_io_read16(REG_RDMPYL);
    DP16(r, DP_PROD_MID) = hi_prod;

    uint16_t lo_arg = (uint16_t)(((uint16_t)(f16 & 0x00FFu) << 8) | f8);
    soe_io_write16(REG_WRMPYA16, lo_arg);
    SOE_AT(0xAD1A);
    uint16_t lo_prod = soe_io_read16(REG_RDMPYL);

    uint32_t sum = (uint32_t)lo_prod + (uint32_t)DP16(r, DP_PROD_LO);
    uint16_t lo16 = (uint16_t)sum;
    DP16(r, DP_PROD_LO) = lo16;
    bool carry = sum > 0xFFFFu;
    if (carry) {
        SOE_AT(0xAD25);
        DP16(r, DP_PROD_HI)++;
    } else {
        SOE_AT(0xAD27);
    }

    r->a = lo16;
    soe_nz16(r, lo16);
    soe_carry(r, carry);
}
