/*
 * $8C:DAC5 unfreeze_boy, $8C:DACF unfreeze_boy_and_dog, $8C:DB1B freeze_boy and $8C:DB20 freeze_dog (knowledge entries of
 * those names), RTS, 16-bit A, X, Y: script opcodes that hand a fixed party mask (1 = Boy, 2 = Dog) to the common routines.
 */

#include "soe.h"

#define BOY 0x0001u
#define DOG 0x0002u

void unfreeze_characters_bind(soe_regs r);                      /* $8C:DADB, A = the mask */
void freeze_characters_bind(soe_regs r);                        /* $8C:DB31, A = the mask */

static void who(soe_regs r, uint16_t mask) { r->a = mask; soe_nz16(r, mask); }

SOE_ENTRY_DB(unfreeze_boy, 0x8CDADB)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(unfreeze_boy, 0x8CDAC5, RTS)
{
    SOE_AT(0xDAC5);
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rts(0x8CDADBu, r);   /* unfreeze_characters */
}

SOE_ENTRY_DB(unfreeze_boy_and_dog, 0x8CDADB)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(unfreeze_boy_and_dog, 0x8CDACF, RTS)
{
    SOE_AT(0xDACF);
    r->a = 3u;
    soe_nz16(r, r->a);
    soe_call_rts(0x8CDADBu, r);   /* unfreeze_characters */
}

SOE_BIND(freeze_boy, 0x8CDB1B, RTS)
{
    SOE_AT(0xDB1B);
    who(r, BOY);
    freeze_characters_bind(r);
}

SOE_BIND(freeze_dog, 0x8CDB20, RTS)
{
    SOE_AT(0xDB20);
    who(r, DOG);
    freeze_characters_bind(r);
}
