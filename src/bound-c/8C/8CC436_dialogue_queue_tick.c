/*
 * $8C:C436 dialogue_queue_tick (knowledge/routines/dialogue_queue_tick.md),
 * RTL, 16-bit A, X, Y.
 *
 * Advances the dialogue ring queue when ACTIVE_PLAYER_CHAR_INDEX ($0B2F) != DIALOGUE_LINE_IDX ($0B31)
 * and CHOICE_PROMPT_STATE ($0B2B) counts down to 0, opening the next dialogue window ($8C:C463) or
 * advancing the queue slot by 3 (wrapping at $0018) and tail-jumping to $8C:ADE5.
 */
#include "soe.h"
#include "soe_ram.h"

#define DIALOGUE_RING_LIMIT 0x0018u

SOE_BIND(dialogue_queue_tick, 0x8CC436, RTL)
{
    SOE_AT(0xC436);
    uint16_t head = ABS16(r, ACTIVE_PLAYER_CHAR_INDEX_ADDR);
    uint16_t tail = ABS16(r, DIALOGUE_LINE_IDX_ADDR);
    r->x = head;
    soe_cmp16(r, head, tail);
    if (head == tail) {
        SOE_AT(0xC462);
        return;
    }

    SOE_AT(0xC43E);
    uint16_t state = ABS16(r, CHOICE_PROMPT_STATE_ADDR);
    r->a = state;
    soe_nz16(r, state);
    if ((state & 0x8000u) != 0u) {
        SOE_AT(0xC462);
        return;
    }
    if (state == 0u) {
        SOE_AT(0xC463);
        soe_call_rtl(0x8CC463u, r);
        return;
    }

    SOE_AT(0xC445);
    state = (uint16_t)(state - 1u);
    ABS16(r, CHOICE_PROMPT_STATE_ADDR) = state;
    soe_nz16(r, state);
    if (state != 0u) {
        SOE_AT(0xC462);
        return;
    }

    uint16_t idx = ABS16(r, ACTIVE_PLAYER_CHAR_INDEX_ADDR);
    if (idx == DIALOGUE_RING_LIMIT) {
        idx = 0u;
    } else {
        SOE_AT(0xC455);
        idx = (uint16_t)(idx + 3u);
    }
    SOE_AT(0xC459);
    ABS16(r, ACTIVE_PLAYER_CHAR_INDEX_ADDR) = idx;
    r->a = idx;
    r->y = 0x034Du;
    soe_nz16(r, 0x034Du);
    soe_carry(r, false);
    soe_call_rtl(0x8CADE5u, r);
}
