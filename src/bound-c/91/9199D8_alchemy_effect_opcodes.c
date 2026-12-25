/*
 * Opcodes of the alchemy effect scripts (knowledge entries of these names), RTS, 16-bit A, X, Y = the effect's slot. The word
 * slot + $14 is the script position in bank $91, already behind the opcode; slot + $2E starts the 0-terminated list of the
 * spell's targets. C = 1: go on with the next opcode; C = 0: that was all for this tick.
 *   $91:99D8 alchemy_effect_check_entity_flag_100  waits here until bit $0100 of the caster's mode (DP $4C) is clear;
 *   $91:9C1A alchemy_effect_write_offset_word      stores a word from the script at an offset in the slot;
 *   $91:9E48 alchemy_effect_set_flag_1000_targets, $91:9EA2 alchemy_effect_clear_flag_1000_targets: flag $1000 of all targets;
 *   $91:9F7D alchemy_particle_step_or_expire_on_inidisp  counts slot + $16 down and goes on when it has run out;
 *   $91:AC58 alchemy_cleanse_party_status_flags    clears record + $9A of the Boy and the Dog when they are the targets;
 *   $91:C64A alchemy_vfx_clear_palette_reservation gives the palette animation of slot + $0C up ($13E2).
 * $9F7D has a fault of its own: with the picture dark (brightness 5 or less) it clears + $16 through X, which still is what
 * the caller had in it, not the slot. Kept as it is.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   alchemy_effect_check_entity_flag_100 ($9199D8) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  10 instructions (20 bytes)
 * - Compiled C ASM:   885 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   88.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      bbd2082d3a372ff3
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SCRATCH       0x12
#define DP_VALUE         0x16
#define DP_ENTITY        0x4C

#define SLOT_PALETTE     0x0Cu
#define SLOT_POSITION    0x14u
#define SLOT_COUNTDOWN   0x16u
#define SLOT_TARGETS     0x2Eu

#define SCRIPTS          0x910000u  /* a position is an address in bank $91 */
#define MODE_BUSY        0x0100u
#define TARGETED         0x1000u
#define RECORD_STATUS_9A 0x9Au
#define BOY              0x4E89u
#define DOG              0x4F37u
#define DARK             0x0005u
#define BRIGHTNESS_SHADOW_ADDR JOYPAD1_TRIGGERED_ADDR   /* $0106: INIDISP's shadow; the RAM map's name is the pad's */

/** LDA $0014,y; INC; INC; STA $0014,y: the script goes on behind the opcode. N and Z of the position. */
static void next_opcode(soe_regs r)
{
    r->a = (uint16_t)(ABSI16(r, SLOT_POSITION, r->y) + 2u);
    ABSI16(r, SLOT_POSITION, r->y) = r->a;
    soe_nz16(r, r->a);
}

SOE_BIND(alchemy_effect_check_entity_flag_100, 0x9199D8, RTS)
{
    SOE_AT(0x99D8);
    r->x = DP16(r, DP_ENTITY);
    r->a = ABSI16(r, ENTITY_RECORD_MODE_OFF, r->x);
    soe_nz16(r, r->a);
    soe_bit_imm(r, r->a, MODE_BUSY);
    if (r->p & SOE_Z) { SOE_AT(0x99E2); next_opcode(r); }
    else SOE_AT(0x99EA);
    soe_carry(r, false);
}

SOE_BIND(alchemy_effect_write_offset_word, 0x919C1A, RTS)
{
    uint16_t position;

    SOE_AT(0x9C1A);
    position = ABSI16(r, SLOT_POSITION, r->y);
    DP16(r, DP_VALUE) = ROM16(SCRIPTS + 4u + position);
    DP16(r, DP_SCRATCH) = r->y;
    r->x = (uint16_t)(ROM16(SCRIPTS + 2u + position) + DP16(r, DP_SCRATCH));
    ABSI16(r, 0x0000, r->x) = DP16(r, DP_VALUE);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, SLOT_POSITION, r->y), 0x0006);
    ABSI16(r, SLOT_POSITION, r->y) = r->a;
    soe_carry(r, true);
}

SOE_BIND(alchemy_effect_set_flag_1000_targets, 0x919E48, RTS)
{
    uint16_t slot = r->y, entry = r->y;

    SOE_AT(0x9E48);
    for (;;) {
        SOE_AT(0x9E56);
        r->x = ABSI16(r, SLOT_TARGETS, entry);
        if (r->x == 0) break;
        SOE_AT(0x9E4B);
        ABSI16(r, ENTITY_RECORD_FLAGS_OFF, r->x) |= TARGETED;
        entry = (uint16_t)(entry + 2u);
    }
    SOE_AT(0x9E5B);
    r->y = slot;                                            /* PHY ... PLY */
    next_opcode(r);
    soe_carry(r, true);
}

SOE_BIND(alchemy_effect_clear_flag_1000_targets, 0x919EA2, RTS)
{
    uint16_t slot = r->y, entry = r->y;

    SOE_AT(0x9EA2);
    for (;;) {
        SOE_AT(0x9EB0);
        r->x = ABSI16(r, SLOT_TARGETS, entry);
        if (r->x == 0) break;
        SOE_AT(0x9EA5);
        ABSI16(r, ENTITY_RECORD_FLAGS_OFF, r->x) &= (uint16_t)~TARGETED;
        entry = (uint16_t)(entry + 2u);
    }
    SOE_AT(0x9EB5);
    r->y = slot;
    next_opcode(r);
    soe_carry(r, true);
}

SOE_BIND(alchemy_particle_step_or_expire_on_inidisp, 0x919F7D, RTS)
{
    uint16_t left;

    SOE_AT(0x9F7D);
    r->a = ABS16(r, BRIGHTNESS_SHADOW_ADDR);
    if (r->a == DARK) {
        SOE_AT(0x9F8D);
    } else {
        SOE_AT(0x9F85);
        if (r->a < DARK) {
            SOE_AT(0x9F8D);
        } else {
            SOE_AT(0x9F87);
            r->x = r->y;
            left = (uint16_t)(ABSI16(r, SLOT_COUNTDOWN, r->x) - 1u);
            ABSI16(r, SLOT_COUNTDOWN, r->x) = left;
            soe_nz16(r, left);
            soe_carry(r, false);
            if (!(left & 0x8000)) { SOE_AT(0x9F99); return; }
            SOE_AT(0x9F8D);
        }
    }
    ABSI16(r, SLOT_COUNTDOWN, r->x) = 0;
    r->x = ABSI16(r, SLOT_POSITION, r->y);
    next_opcode(r);
    soe_carry(r, false);
}

SOE_BIND(alchemy_cleanse_party_status_flags, 0x91AC58, RTS)
{
    uint16_t slot = r->y, entry = r->y;

    SOE_AT(0xAC58);
    ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR) = 1;
    if (ABSI16(r, SLOT_TARGETS, entry) == BOY) {
        SOE_AT(0xAC67);
        r->x = BOY;
        ABSI16(r, RECORD_STATUS_9A, BOY) = 0;
        entry = (uint16_t)(entry + 2u);
    } else {
        SOE_AT(0xAC6D);
    }
    if (ABSI16(r, SLOT_TARGETS, entry) == DOG) {
        SOE_AT(0xAC75);
        r->x = DOG;
        ABSI16(r, RECORD_STATUS_9A, DOG) = 0;
    } else {
        SOE_AT(0xAC79);
    }
    r->y = slot;
    next_opcode(r);
    soe_carry(r, true);
}

SOE_BIND(alchemy_vfx_clear_palette_reservation, 0x91C64A, RTS)
{
    SOE_AT(0xC64A);
    next_opcode(r);
    r->x = ABSI16(r, SLOT_PALETTE, r->y);
    soe_nz16(r, r->x);
    ABSI16(r, PALETTE_ANIM_RATE_ADDR + 0x10u, r->x) = 0;
    soe_carry(r, true);
}
