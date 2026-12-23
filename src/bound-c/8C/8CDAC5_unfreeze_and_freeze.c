/*
 * $8C:DAC5 unfreeze_boy, $8C:DACF unfreeze_boy_and_dog, $8C:DB1B freeze_boy and $8C:DB20 freeze_dog (knowledge entries of
 * those names), RTS, 16-bit A, X, Y: script opcodes that hand a fixed party mask (1 = Boy, 2 = Dog) to the common routines.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   unfreeze_boy ($8CDAC5) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  24 instructions (59 bytes)
 * - Compiled C ASM:   88 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   3.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      bd2442ab35dbd530
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define BOY 0x0001u
#define DOG 0x0002u

void unfreeze_characters_bind(soe_regs r);                      /* $8C:DADB, A = the mask */
void freeze_characters_bind(soe_regs r);                        /* $8C:DB31, A = the mask */

static void who(soe_regs r, uint16_t mask) { r->a = mask; soe_nz16(r, mask); }

SOE_BIND(unfreeze_boy, 0x8CDAC5, RTS)
{
    SOE_AT(0xDAC5);
    who(r, BOY);
    unfreeze_characters_bind(r);
}

SOE_BIND(unfreeze_boy_and_dog, 0x8CDACF, RTS)
{
    SOE_AT(0xDACF);
    who(r, BOY | DOG);
    unfreeze_characters_bind(r);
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
