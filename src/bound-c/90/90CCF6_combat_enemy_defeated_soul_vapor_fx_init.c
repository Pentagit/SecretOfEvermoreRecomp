/* Reconstructed from Secret of Evermore (USA) [$90CCF6..$90CD7F].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"
#include "soe_ram.h"

void entity_alloc_and_assign_sprite_palette_bind(soe_regs r);   /* $90:CD5C */

static inline void set_nz8(soe_regs r, uint8_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x80u) ? SOE_FLAG_N : 0));
}

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

static inline void cmp16(soe_regs r, uint16_t a, uint16_t b) {
    uint16_t d = (uint16_t)(a - b);
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z | SOE_FLAG_C)) |
                     (a >= b ? SOE_FLAG_C : 0) |
                     (d == 0 ? SOE_FLAG_Z : 0) |
                     ((d & 0x8000u) ? SOE_FLAG_N : 0));
}

SOE_OWN_DB(combat_enemy_defeated_soul_vapor_fx_init)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(combat_enemy_defeated_soul_vapor_fx_init, 0x90CCF6, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xCCF6);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = DP16(r, 0x4Cu);
    r->x = RAM16(0x0060u + r->y);
    SOE_LOAD(0xCCFE, r->x);
    r->a = LONG16(0x8E000Bu + r->x);
    if (r->a == 0) {
        SOE_AT(0xCD44);
        r->a = LONG16(0x8E0009u + r->x);
        if (r->a != 0) {
            SOE_AT(0xCD58);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            entity_alloc_and_assign_sprite_palette_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xCD4A);
        RAM16(0x000Cu + r->y) = 8u;
        RAM16(0x0074u + r->y) = 0x0808u;
        r->db = caller_db;
        r->a = 0x0808u;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCD07);
    soe_cmp16(r, r->a, RAM16(PALETTE_CYCLE_STEP_0_ADDR));
    if (r->a != RAM16(PALETTE_CYCLE_STEP_0_ADDR)) {
        SOE_AT(0xCD0C);
        RAM16(PALETTE_CYCLE_STEP_0_ADDR) = r->a;
        r->x = 2u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
        r->y = DP16(r, 0x4Cu);
        r->x = RAM16(0x0060u + r->y);
        SOE_LOAD(0xCD18, r->x);
    }
    SOE_AT(0xCD1B);
    r->a = LONG16(0x8E0009u + r->x);
    soe_cmp16(r, r->a, RAM16(SOUND_COMMAND_MAILBOX_ADDR));
    if (r->a != RAM16(SOUND_COMMAND_MAILBOX_ADDR)) {
        SOE_AT(0xCD24);
        RAM16(SOUND_COMMAND_MAILBOX_ADDR) = r->a;
        r->x = 0u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
    }
    SOE_AT(0xCD2E);
    RAM16(ANIM_FRAME_HOLD_TIMER_ADDR) = 3u;
    r->y = DP16(r, 0x4Cu);
    RAM16(0x0074u + r->y) = 0u;
    RAM16(0x000Cu + r->y) = 0u;
    r->db = caller_db;
    r->a = 0u;
    soe_nz8(r, caller_db);
}
