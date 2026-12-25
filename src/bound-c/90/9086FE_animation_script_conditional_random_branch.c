/*
 * $90:86FE animation_script_conditional_random_branch, RTS, 8-bit A, 16-bit X and Y.
 * Evaluate 50% random branch condition in animation script.
 *
 * Evaluates 50% random branch condition in animation script. If condition matches (`LSR $0E94` carry clear, refreshing
 * random bit pool via `random_number_generator` `$80:859B` when empty), reads destination offset from `[<$5D]` into
 * `+$20,Y`; advances script PC `<$5D` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_BIND(animation_script_conditional_random_branch, 0x9086FE, RTS)
{
    uint16_t saved_a;

    SOE_AT(0x86FE);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABSI16(r, 0x001Eu, r->y);
    if (r->a != 0) {
        SOE_AT(0x871C);
        r->x = (uint16_t)(DP16(r, 0x5Du) + 2u);
        DP16(r, 0x5Du) = r->x;
        r->p |= SOE_M;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0x8705);
    soe_carry(r, (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) & 1u) != 0);
    ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) >>= 1;
    soe_nz16(r, ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR));
    if (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) == 0) {
        SOE_AT(0x870A);
        saved_a = r->a;
        SOE_PUSH(0x870A, saved_a);
        random_number_generator_bind(soe_pass(r));
        soe_carry(r, true);
        r->a = soe_ror16(r, r->a);
        ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) = r->a;
        r->a = saved_a;
    }
    SOE_AT(0x8715);
    if (r->p & SOE_C) {
        SOE_AT(0x871C);
        r->x = (uint16_t)(DP16(r, 0x5Du) + 2u);
        DP16(r, 0x5Du) = r->x;
        r->p |= SOE_M;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0x8717);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    ABSI16(r, 0x0020u, r->y) = r->a;
    SOE_AT(0x871C);
    r->x = (uint16_t)(DP16(r, 0x5Du) + 2u);
    DP16(r, 0x5Du) = r->x;
    r->p |= SOE_M;
    soe_nz16(r, r->x);
}
