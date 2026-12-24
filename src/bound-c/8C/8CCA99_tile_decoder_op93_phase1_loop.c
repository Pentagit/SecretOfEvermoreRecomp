/*
 * $8C:CA99 tile_decoder_op93_phase1_loop, RTL, 8-bit A, 16-bit X and Y.
 * Opcode 0x93 tile decoder first pass loop counter decrement.
 *
 * Decrements the outer iteration loop counter in DP `$04` during the first pass of the 0x93 tile decoder command. The
 * loop executes 32 (`0x20`) times, streaming 32 words of tile graphics to VRAM before branching to the pass transition
 * at `$8C:CAE4`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define VMADDL      0x2116u
#define VMDATAL     0x2118u

SOE_BIND(tile_decoder_op93_phase1_loop, 0x8CCA99, RTL)
{
    uint8_t pulled;
    uint8_t before;
    uint8_t pulled_2;
    bool kept;

    SOE_AT(0xCA99);
    DP8(r, 0x04u)--;
    soe_nz8(r, DP8(r, 0x04u));
    if ((int8_t)DP8(r, 0x04u) < 0) {
        goto at_CAE4;
    }
    SOE_AT(0xCA9D);
    goto at_C9DA;
at_CAE4:
    SOE_AT(0xCAE4);
    r->p &= (uint8_t)~SOE_M;
    r->a = DP16(r, 0x2Eu);
    if ((r->a & 0x0100u) != 0) {
        goto at_CAFE;
    }
    SOE_AT(0xCAED);
    r->a |= 0x0100u;
    soe_io_write16(VMADDL, r->a);
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x04u) = 0x001Fu;
    r->x = 0x001Fu;
    soe_nz16(r, r->x);
at_C9D8:
    SOE_AT_LOOP(0xC9D8, r);
    r->p |= SOE_M;
at_C9DA:
    SOE_AT_LOOP(0xC9DA, r);
    DP8(r, 0x10u)--;
    if ((int8_t)DP8(r, 0x10u) >= 0) {
        goto at_C9E8;
    }
    SOE_AT(0xC9DE);
    DP8(r, 0x10u) = 7u;
    DP8(r, 0x0Eu) = ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->y++;
at_C9E8:
    SOE_AT(0xC9E8);
    soe_carry(r, (DP8(r, 0x0Eu) & 0x80u) != 0);
    DP8(r, 0x0Eu) = (uint8_t)(DP8(r, 0x0Eu) << 1);
    if (r->p & SOE_C) {
        goto at_CA1A;
    }
    SOE_AT(0xC9EC);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x08u) = r->a;
    soe_io_write16(VMDATAL, r->a);
    r->p |= SOE_M;
    DP8(r, 0x04u)--;
    r->y += 2u;
    soe_nz8(r, DP8(r, 0x04u));
    if ((int8_t)DP8(r, 0x04u) >= 0) {
        goto at_C9DA;
    }
    SOE_AT(0xC9FF);
    r->p &= (uint8_t)~SOE_M;
    r->a = DP16(r, 0x2Eu);
    if ((r->a & 0x0100u) != 0) {
        goto at_CA18;
    }
    SOE_AT(0xCA08);
    r->a |= 0x0100u;
    soe_io_write16(VMADDL, r->a);
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x04u) = 0x001Fu;
    r->x = 0x001Fu;
    soe_nz16(r, r->x);
    goto at_C9D8;
at_CA18:
    SOE_AT(0xCA18);
    pulled = soe_pull8(0x8CCA18u);
    r->db = pulled;
    soe_nz8(r, pulled);
    return;
at_CA1A:
    SOE_AT(0xCA1A);
    if (DP8(r, 0x0Cu) != 0) {
        goto at_CA36;
    }
    SOE_AT(0xCA1E);
    DP8(r, 0x0Cu)++;
    soe_set_a8(r, ABS8(r, DP16(r, 0x06u)));
    DP8(r, 0x06u)++;
    if (DP8(r, 0x06u) != 0) {
        goto at_CA28;
    }
    SOE_AT(0xCA26);
    DP8(r, 0x07u)++;
at_CA28:
    SOE_AT(0xCA28);
    DP8(r, 0x0Au) = SOE_A8(r);
    kept = ((SOE_A8(r) >> 2) & 1u) != 0;
    soe_set_a8(r, SOE_A8(r) >> 3);
    r->p &= (uint8_t)~SOE_M;
    r->a &= 0x001Eu;
    r->x = r->a;
    SOE_LOAD(0xCA32, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xCC40u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_CA36:
    SOE_AT(0xCA36);
    DP8(r, 0x0Cu) = 0u;
    soe_set_a8(r, DP8(r, 0x0Au));
    before = SOE_A8(r);
    soe_set_a8(r, (uint8_t)(before << 1));
    r->p &= (uint8_t)~SOE_M;
    r->a &= 0x001Eu;
    r->x = r->a;
    SOE_LOAD(0xCA40, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x80u) != 0);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xCC40u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_CAFE:
    SOE_AT(0xCAFE);
    pulled_2 = soe_pull8(0x8CCAFEu);
    r->db = pulled_2;
    soe_nz8(r, pulled_2);
}
