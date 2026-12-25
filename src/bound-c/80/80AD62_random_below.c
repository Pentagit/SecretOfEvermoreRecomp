/*
 * $80:AD62 random_below, RTL, 16-bit A, 16-bit X and Y.
 * Random number below n ($02), by a 16×16 multiply.
 *
 * Returns a uniform random number from 0 to n − 1, where n is the word at direct page `$02`. Used by the damage roll and
 * other code that needs a bounded random value. The C reconstruction is in `reconstructed-c/80/8080AD62_random_below.c`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u
#define WRMPYB      0x4203u

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_OWN_DB(random_below)

SOE_BIND(random_below, 0x80AD62, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xAD62);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    random_number_generator_bind(soe_pass(r));
    DP16(r, 0x10u) = r->a;
    r->x = DP16(r, 0x02u);
    r->y = r->a;
    if ((r->x & 0xFF00u) == 0) {
        SOE_AT(0xADC1);
        r->x &= 0x00FFu;
        soe_io_write8(WRMPYA, (uint8_t)r->x);
        soe_io_write8(WRMPYB, r->y & 0x00FFu);
        r->a = soe_io_read16(RDMPYL);
        DP16(r, 0x0Au) = r->a;
        soe_io_write8(WRMPYA, (uint8_t)r->x);
        r->y = DP8(r, 0x11u);
        soe_io_write8(WRMPYB, (uint8_t)r->y);
        DP16(r, 0x0Cu) = 0u;
        r->a = soe_io_read16(RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
        DP16(r, 0x0Bu) = r->a;
        if (r->p & SOE_C) {
            SOE_AT(0xADE4);
            DP16(r, 0x0Du)++;
        }
    } else {
        SOE_AT(0xAD77);
        soe_io_write8(WRMPYA, r->x & 0x00FFu);
        soe_io_write8(WRMPYB, r->y & 0x00FFu);
        r->a = soe_io_read16(RDMPYL);
        DP16(r, 0x0Au) = r->a;
        soe_io_write8(WRMPYA, DP8(r, 0x03u));
        r->y = DP8(r, 0x11u);
        soe_io_write8(WRMPYB, (uint8_t)r->y);
        r->a = soe_io_read16(RDMPYL);
        DP16(r, 0x0Cu) = r->a;
        soe_io_write8(WRMPYA, DP8(r, 0x02u));
        soe_io_write8(WRMPYB, (uint8_t)r->y);
        r->a = soe_io_read16(RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
        DP16(r, 0x0Bu) = r->a;
        r->x = DP8(r, 0x03u);
        soe_io_write8(WRMPYA, (uint8_t)r->x);
        r->y = DP8(r, 0x10u);
        soe_io_write8(WRMPYB, (uint8_t)r->y);
        if (r->p & SOE_C) {
            SOE_AT(0xADB0);
            DP16(r, 0x0Du)++;
        }
        SOE_AT(0xADB2);
        r->a = soe_io_read16(RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
        DP16(r, 0x0Bu) = r->a;
        if (r->p & SOE_C) {
            SOE_AT(0xADBD);
            DP16(r, 0x0Du)++;
        }
        SOE_AT(0xADBF);
    }
    SOE_AT(0xADE6);
    r->db = caller_db;
    r->a = DP16(r, 0x0Cu);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
}
