/*
 * Routines: sub_8FA468, sub_8FA471, sub_8FA476, sub_8FA47F ($8F:A468-$8F:A47F)
 * Map metatile terrain collision and layer attribute probe.
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u
#define WRMPYB      0x4203u

void sub_8FA47F_bind(soe_regs r);   /* $8F:A47F */

/* The shared body at $8F:A47F; the entries reach it by BRA, so its marks start at the branches. */
static void probe_metatile_at(soe_regs r, uint8_t a) {
    soe_io_write8(0x4202u, a);
    uint8_t factor = RAM8(0x08EEu);
    soe_io_write8(0x4203u, factor);
    uint16_t product = (uint16_t)((uint16_t)a * factor);

    uint8_t d66 = DP8(r, 0x66u);
    uint16_t a16 = (uint16_t)((r->a & 0xFF00u) | d66);
    r->p &= (uint8_t)~(SOE_M | SOE_C);
    uint16_t sum = soe_adc16(r, a16, product);
    soe_carry(r, (sum & 0x8000u) != 0u);
    uint16_t x_off = (uint16_t)(sum << 1);
    r->x = x_off;

    uint16_t meta_ptr = LONG16(0x7F0000UL + x_off);
    r->x = meta_ptr;

    uint16_t attr = LONG16(0x7F0004UL + meta_ptr);
    r->p |= SOE_M;
    uint8_t a_hi = (uint8_t)(attr >> 8);

    if ((attr & 0x2040u) == 0u) {
        uint8_t a_lo = (uint8_t)(attr & 0x30u);
        DP8(r, 0x68u) = a_lo;
        soe_set_a8(r, a_lo);
        r->a = (uint16_t)(((uint16_t)a_hi << 8) | a_lo);
        soe_nz8(r, a_lo);
    } else {
        SOE_AT(0xA4A9);
        if ((attr & 0x0040u) == 0u) {
            uint8_t a_lo = (uint8_t)((attr & 0x30u) | 0x40u);
            DP8(r, 0x68u) = a_lo;
            soe_set_a8(r, a_lo);
            r->a = (uint16_t)(((uint16_t)a_hi << 8) | a_lo);
            soe_nz8(r, a_lo);
        } else {
            SOE_AT(0xA4B4);
            uint8_t old_68 = DP8(r, 0x68u);
            DP8(r, 0x68u) = (uint8_t)(old_68 & (uint8_t)~0x40u);
            soe_set_a8(r, 0x40u);
            r->a = (uint16_t)(((uint16_t)a_hi << 8) | 0x40u);
            r->p &= (uint8_t)~SOE_N;
            if ((old_68 & 0x40u) == 0u) {
                r->p |= SOE_Z;
            } else {
                r->p &= (uint8_t)~SOE_Z;
            }
        }
    }
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FA463, 0x8FA463, RTL)
{
    SOE_AT(0xA463);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
    DP8(r, 0x67u) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
    sub_8FA47F_bind(soe_pass(r));
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FA468, 0x8FA468, RTL)
{
    SOE_AT(0xA468);
    DP8(r, 0x66u)--;
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
    DP8(r, 0x67u) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
    sub_8FA47F_bind(soe_pass(r));
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FA471, 0x8FA471, RTL)
{
    SOE_AT(0xA471);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
    DP8(r, 0x67u) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
    sub_8FA47F_bind(soe_pass(r));
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FA476, 0x8FA476, RTL)
{
    SOE_AT(0xA476);
    DP8(r, 0x66u)++;
    soe_nz8(r, DP8(r, 0x66u));
    sub_8FA47F_bind(soe_pass(r));
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FA47F, 0x8FA47F, RTL)
{
    uint16_t io_value;
    bool kept;

    SOE_AT(0xA47F);
    soe_io_write8(WRMPYA, SOE_A8(r));
    soe_io_write8(WRMPYB, ABS8(r, ROOM_METATILE_WIDTH_ADDR));
    soe_set_a8(r, DP8(r, 0x66u));
    io_value = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, io_value);
    r->x = (uint16_t)(r->a << 1);
    SOE_LOAD(0xA493, r->x);
    r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    SOE_LOAD(0xA498, r->x);
    kept = (r->a & 0x8000u) != 0;
    r->a = RAM16(0x10004u + r->x);
    soe_carry(r, kept);
    if ((r->a & 0x2040u) != 0) {
        SOE_AT(0xA4A9);
        if ((SOE_A8(r) & 0x40u) != 0) {
            SOE_AT(0xA4B4);
            soe_bit_imm(r, DP8(r, 0x68u), 0x40u);
            DP8(r, 0x68u) &= (uint8_t)~0x40u;
            soe_set_a8(r, 0x40u);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int8_t)SOE_A8(r) < 0 ? SOE_N : 0));
            return;
        }
        SOE_AT(0xA4AD);
        soe_set_a8(r, (SOE_A8(r) & 0x30u) | 0x40u);
        DP8(r, 0x68u) = SOE_A8(r);
        soe_nz8(r, SOE_A8(r));
        return;
    }
    SOE_AT(0xA4A4);
    soe_set_a8(r, SOE_A8(r) & 0x30u);
    DP8(r, 0x68u) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
}
