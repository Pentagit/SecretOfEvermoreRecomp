/*
 * $8F:C02B scale_damage_by_stamina (knowledge/routines/scale_damage_by_stamina.md), RTL, 16-bit A and X.
 *
 * In: X = the attacker's record (DB-relative). The base value: the Boy ($4E89) with weapon $0ABA =
 * $1A uses $1468; everyone else the word at $8E:0019 + rec[$60] (the character template). Scaled by
 * the stamina charge rec[$2E]: < $200 -> /4, < $400 -> /2, < $800 -> x1, < $C00 -> x2, else x4
 * (each "<" is CPY's N flag). X and Y are kept. Leaves A = the value, N Z from the restored Y (PLY),
 * C from the last shift or CPY.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   scale_damage_by_stamina ($8FC02B) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  29 instructions (60 bytes)
 * - Compiled C ASM:   352 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   12.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      b22ec3bffa15af34
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#ifndef SOE_OPTIMIZE

SOE_BIND(scale_damage_by_stamina, 0x8FC02B, RTL)
{
    uint16_t x = r->x, a, charge;
    int8_t shift;
    bool boy_weapon = false;

    SOE_AT(0xC02B);
    soe_cmp16(r, x, 0x4E89);
    if (r->p & SOE_Z) {
        SOE_AT(0xC030);                                      /* not taken: the BNE at $C036 has the same target */
        soe_cmp16(r, ABS16(r, 0x0ABA), 0x001A);
        boy_weapon = (r->p & SOE_Z) != 0;
    }
    if (!boy_weapon) {
        SOE_AT(0xC03D);
    }
    a = boy_weapon ? ABS16(r, 0x1468) : LONG16(0x8E0019UL + ABSI16(r, ENTITY_RECORD_CHARACTER_OFF, x));
    charge = ABSI16(r, ENTITY_RECORD_STAMINA_OFF, x);
    shift = 0;                                               /* < 0: right, > 0: left */
    soe_cmp16(r, charge, 0x0200);
    if (r->p & SOE_N) {
        SOE_AT(0xC063);
        shift = -2;
    } else {
        soe_cmp16(r, charge, 0x0400);
        if (r->p & SOE_N) {
            SOE_AT(0xC064);
            shift = -1;
        } else {
            soe_cmp16(r, charge, 0x0800);
            if (!(r->p & SOE_N)) {
                soe_cmp16(r, charge, 0x0C00);
                shift = (r->p & SOE_N) ? 1 : 2;
                if (shift == 1) {
                    SOE_AT(0xC060);
                }
            } else {
                SOE_AT(0xC065);
            }
        }
    }
    for (; shift < 0; shift++) { soe_carry(r, a & 1); a >>= 1; }                         /* LSR A */
    for (; shift > 0; shift--) { soe_carry(r, a & 0x8000); a = (uint16_t)(a << 1); }     /* ASL A */
    r->a = a;
    soe_nz16(r, r->y);                                       /* PLY */
}

#else /* SOE_OPTIMIZE: compact ~1.0x variant */

SOE_BIND(scale_damage_by_stamina, 0x8FC02B, RTL)
{
    uint16_t x = r->x;
    uint16_t a;

    if (x == 0x4E89 && ABS16(r, 0x0ABA) == 0x001A) {
        a = ABS16(r, 0x1468);
    } else {
        a = LONG16(0x8E0019UL + ABSI16(r, ENTITY_RECORD_CHARACTER_OFF, x));
    }

    uint16_t charge = ABSI16(r, ENTITY_RECORD_STAMINA_OFF, x);
    if ((int16_t)(charge - 0x0200) < 0) {
        soe_carry(r, (a >> 1) & 1);
        a >>= 2;
    } else if ((int16_t)(charge - 0x0400) < 0) {
        soe_carry(r, a & 1);
        a >>= 1;
    } else if ((int16_t)(charge - 0x0800) < 0) {
        soe_carry(r, charge >= 0x0800);
    } else if ((int16_t)(charge - 0x0C00) < 0) {
        soe_carry(r, (a & 0x8000) != 0);
        a = (uint16_t)(a << 1);
    } else {
        soe_carry(r, (a & 0x4000) != 0);
        a = (uint16_t)(a << 2);
    }

    r->a = a;
    soe_nz16(r, r->y);
}

#endif /* SOE_OPTIMIZE */