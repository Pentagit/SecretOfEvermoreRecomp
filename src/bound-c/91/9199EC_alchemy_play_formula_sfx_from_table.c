/*
 * $91:99EC alchemy_play_formula_sfx_from_table, RTS, 16-bit A, 16-bit X and Y.
 * Look up and play formula sound effect from Bank $8C table.
 *
 * Advances effect script PC `+$14,Y` by 4 bytes. Looks up sound effect index from `$91:0002,X`, sets data bank to `$80`,
 * fetches 16-bit sound ID from table `$8C:8362,X`, and plays audio via `play_sound_effect_direct` (`$8C:82DC`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(alchemy_play_formula_sfx_from_table, 0x9199EC, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x99EC);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x99EF, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = LONG16(0x910002u + r->x);
    SOE_LOAD(0x99FB, r->x);
    r->db = 0x80u;
    saved_y = r->y;
    r->a = ROM16(0x8C8362u + r->x);
    soe_nz16(r, r->a);
    if ((int16_t)r->a < 0) {
        SOE_AT(0x9A0B);
        r->db = 0x7Eu;
        r->y = saved_y;
        soe_nz8(r, 0x7Eu);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9A07);
    play_sound_bind(soe_pass(r));
    SOE_AT(0x9A0B);
    r->db = 0x7Eu;
    r->y = saved_y;
    soe_nz8(r, 0x7Eu);
    soe_carry(r, true);
}
