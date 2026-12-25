/*
 * $80:E0D9 scene_transition_enqueue_vram_tile_block (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Starts an animation script pair in the first free of two slots at $7E:67F1 and $7E:6805 (20 bytes each; a slot is free
 * while its first word is 0); with both taken it does nothing. DP $26 points at a block: a word with the offset of its
 * second part, then the first part. A slot gets, each twice (the running and the restart copy), the pointer to the
 * second part's data and the pointer behind the offset word, and the two words that open the parts.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   scene_transition_enqueue_vram_tile_block ($80E0D9) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  38 instructions (78 bytes)
 * - Compiled C ASM:   356 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      bb6dfd9392b2239f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_BLOCK        0x26        /* 24-bit */
#define DP_BLOCK_BANK   0x28
#define SLOT_0          0x67F1u
#define SLOT_1          0x6805u

#define SLOT_SECOND       0x00u     /* 24-bit pointer, 0 = free */
#define SLOT_SECOND_BANK  0x02u
#define SLOT_SECOND_AGAIN 0x04u
#define SLOT_SECOND_AGAIN_BANK 0x06u
#define SLOT_SECOND_HEAD  0x08u
#define SLOT_FIRST_HEAD   0x0Au
#define SLOT_FIRST        0x0Cu
#define SLOT_FIRST_BANK   0x0Eu
#define SLOT_FIRST_AGAIN  0x10u
#define SLOT_FIRST_AGAIN_BANK 0x12u

SOE_BIND(scene_transition_enqueue_vram_tile_block, 0x80E0D9, RTS)
{
    uint8_t caller_db = r->db;
    uint16_t slot = SLOT_0, block, bank, offset;
    uint32_t at;

    SOE_AT(0xE0D9);
    r->a = RAM16(SLOT_0);
    if (r->a != 0) {
        SOE_AT(0xE0E7);
        slot = SLOT_1;
        r->a = RAM16(SLOT_1);
        if (r->a != 0) {
            SOE_AT(0xE0EF);
            r->x = slot;
            soe_nz8(r, caller_db);                          /* PLB */
            return;
        }
    }
    SOE_AT(0xE0F1);
    block = DP16(r, DP_BLOCK);
    bank = DP16(r, DP_BLOCK_BANK);
    RAM16(slot + SLOT_FIRST) = (uint16_t)(block + 2u);
    RAM16(slot + SLOT_FIRST_AGAIN) = (uint16_t)(block + 2u);
    RAM16(slot + SLOT_FIRST_BANK) = bank;
    RAM16(slot + SLOT_FIRST_AGAIN_BANK) = bank;
    RAM16(slot + SLOT_SECOND_BANK) = bank;
    RAM16(slot + SLOT_SECOND_AGAIN_BANK) = bank;

    at = SOE_DPPTR(r, DP_BLOCK);
    offset = LONG16(at);
    at = SOE_DPPTR(r, DP_BLOCK) + offset;
    RAM16(slot + SLOT_SECOND_HEAD) = LONG16(at);
    soe_carry(r, false);
    offset = soe_adc16(r, (uint16_t)(offset + 2u), block);
    RAM16(slot + SLOT_SECOND) = offset;
    RAM16(slot + SLOT_SECOND_AGAIN) = offset;

    at = SOE_DPPTR(r, DP_BLOCK) + 2u;
    r->a = LONG16(at);
    RAM16(slot + SLOT_FIRST_HEAD) = r->a;
    r->x = slot;
    r->y = 2;
    soe_nz8(r, caller_db);                                  /* PLB */
}
