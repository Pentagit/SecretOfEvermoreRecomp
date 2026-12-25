/*
 * $80:ACF5 multiply_angle_components_8bit (knowledge/routines/multiply_angle_components_8bit.md),
 * RTL, 16-bit A, X, Y.
 *
 * Unsigned 8-bit x 16-bit multiply via hardware WRMPYA/WRMPYB/RDMPYL ($4202/$4203/$4216):
 * computes (uint8_t)A * DP $06 into 32-bit DP $02..$05.
 */
#include "soe.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

#define DP_PROD_LO   0x02
#define DP_PROD_MID  0x03
#define DP_PROD_HI   0x04
#define DP_FACTOR16  0x06
#define DP_FACTOR8   0x12

#define REG_WRMPYA16 0x004202u
#define REG_RDMPYL   0x004216u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(multiply_angle_components_8bit, 0x80ACF5, RTL)
{
    SOE_AT(0xACF5);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x02u) = 0u;
    DP16(r, 0x12u) = r->a;
    soe_db_write16(r, WRMPYA, (DP16(r, 0x06u) & 0xFF00u) | DP16(r, 0x12u));
    SOE_AT(0xAD07);
    r->a = soe_db_read16(r, RDMPYL);
    DP16(r, 0x03u) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x06u) << 8) | DP16(r, 0x12u)));
    SOE_AT(0xAD1A);
    r->a = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x02u) = r->a;
    if (!(r->p & SOE_C)) {
        SOE_AT(0xAD27);
        return;
    }
    SOE_AT(0xAD25);
    DP16(r, 0x04u)++;
    soe_nz16(r, DP16(r, 0x04u));
    SOE_AT(0xAD27);
}
