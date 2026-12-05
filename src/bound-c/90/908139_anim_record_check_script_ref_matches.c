/**
 * Routine: $90:8139 (anim_record_check_script_ref_matches)
 * Bank: $90 (ROM Offset: $108139)
 * Calling convention: RTL
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   anim_record_check_script_ref_matches ($908139) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  21 instructions (54 bytes)
 * - Compiled C ASM:   411 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   19.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      72ae944b3394edf6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define ANIM_RECORD_ROM_BASE 0xC40000u

void anim_record_init_from_script_ref_bind(soe_regs r);

SOE_BIND(anim_record_check_script_ref_matches, 0x908139, RTL);

/**
 * Compares the 24-bit animation script reference at $C4:0000,x against the
 * active script reference on slot DB:Y (+0x03 word, +0x02 bank). If it differs,
 * restarts the slot animation via $90:817B.
 */
void anim_record_check_script_ref_matches_bind(soe_regs r) {
    SOE_AT(0x8139);
    uint16_t anim_off = ROM16(ANIM_RECORD_ROM_BASE + r->x);
    uint16_t slot_off = ABSI16(r, 0x0003u, r->y);
    r->a = anim_off;
    soe_cmp16(r, anim_off, slot_off);
    if (anim_off != slot_off) {
        /* BNE $817F: anim_record_init_from_script_ref past its LDA, which A already holds */
        SOE_AT(0x817F);
        ABSI16(r, 0x0003u, r->y) = anim_off;
        ABSI16(r, 0x0000u, r->y) = anim_off;
        r->a = r->d;
        soe_nz16(r, r->d);
        ABSI16(r, 0x000Eu, r->y) = r->d;
        r->p |= SOE_M;
        uint8_t byte = ROM8(ANIM_RECORD_ROM_BASE + r->x + 2u);
        soe_set_a8(r, byte);
        ABSI8(r, 0x0002u, r->y) = byte;
        soe_set_a8(r, 0x01);
        soe_nz8(r, 0x01);
        ABSI8(r, 0x0005u, r->y) = 0x01;
        r->p &= (uint8_t)~SOE_M;
        return;
    }

    uint8_t anim_bank = ROM8(ANIM_RECORD_ROM_BASE + r->x + 2u);
    uint8_t slot_bank = ABSI8(r, 0x0002u, r->y);
    r->a = (uint16_t)((anim_off & 0xFF00u) | anim_bank);
    soe_cmp8(r, anim_bank, slot_bank);
    r->p &= (uint8_t)~SOE_M;
    if (anim_bank != slot_bank) {
        anim_record_init_from_script_ref_bind(r);            /* BNE $817B */
    }
}
