/**
 * Routine: $90:8279 (sub_908279)
 * Bank: $90 (ROM Offset: $108279)
 * Calling convention: RTL
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sub_908279 ($908279) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  47 instructions (115 bytes)
 * - Compiled C ASM:   115 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   2.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      f1e41eb80264af67
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_dp.h"

#define ENTITY_TYPE_ALT_ANIM_ROM  0x8E0036u
#define ENTITY_TYPE_IDLE_ANIM_ROM 0x8E0032u

SOE_BIND(sub_908279, 0x908279, RTL);
void anim_start_record_bind(soe_regs r);

/**
 * Selects alternate (+0x36) or idle (+0x32) animation script ID from the
 * parent entity's $8E:0000 descriptor based on +0x64 and tail-jumps to $90:8124.
 */
void sub_908279_bind(soe_regs r) {
    SOE_AT(0x8279);
    uint16_t entity = DP16(r, DP_PARENT_ENTITY);
    uint16_t type_desc = ABS16(r, (uint16_t)(entity + 0x0060u));
    uint16_t state = (uint16_t)(ABS16(r, (uint16_t)(entity + 0x0064u)) & 0x00FFu);

    uint16_t anim_id = (state != 0u)
        ? ROM16(ENTITY_TYPE_ALT_ANIM_ROM + type_desc)
        : (SOE_AT(0x8293), ROM16(ENTITY_TYPE_IDLE_ANIM_ROM + type_desc));

    r->y = entity;
    r->a = anim_id;
    r->x = anim_id;
    soe_nz16(r, anim_id);
    anim_start_record_bind(r);    /* JMP $8124: a tail into that routine's C (marks in its file) */
}
