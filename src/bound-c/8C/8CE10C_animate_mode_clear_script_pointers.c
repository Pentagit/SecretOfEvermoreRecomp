/*
 * $8C:E10C animate_mode_clear_script_pointers, RTS, 16-bit A, 16-bit X and Y.
 * animate() mode 8: clear the entity's resume and restart pointers.
 *
 * Clears the words at entity `+$01` and `+$03` (with DP 0: the high byte and bank of the resume pointer `+$00..+$02`,
 * and the restart point `+$03..+$04`), then starts the animation. The compiler has no name for mode 8. Vanilla uses it
 * twice, both on the skeleton ship in the Desert of Doom (room steps 6 and 7).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animate_mode_clear_script_pointers, 0x8CE10C, RTS)
{
    uint16_t pulled;

    SOE_AT(0xE10C);
    ABSI16(r, 0x0003u, r->y) = r->d;
    ABSI16(r, 0x0001u, r->y) = r->d;
    SOE_AT(0xE139);
    pulled = soe_pull16(0x8CE139u);
    r->x = pulled;
    if ((int16_t)r->x < 0) {
        SOE_AT(0xE142);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x & 0x7FFFu, ABSI16(r, 0x0060u, r->y));
        r->x = r->a;
        SOE_LOAD(0xE14A, r->x);
        r->a = LONG16(0x8E0032u + r->x);
        soe_nz16(r, r->a);
        soe_call_rts(0x8CE14Fu, r);   /* sub_8CE14F */
        return;
    }
    SOE_AT(0xE13C);
    r->a = ROM16(0xC43C92u + r->x);
    soe_nz16(r, r->a);
    soe_call_rts(0x8CE14Fu, r);   /* sub_8CE14F */
}
