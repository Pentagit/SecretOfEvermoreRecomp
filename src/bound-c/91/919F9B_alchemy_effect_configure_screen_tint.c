/*
 * $91:9F9B alchemy_effect_configure_screen_tint, RTS, 16-bit A, 16-bit X and Y.
 * Configure screen color tint effect parameters from script operands.
 *
 * Configures color tint / flash parameters. Reads 3 words from script table `$91:0002,X..$91:0006,X` into `$7E:2409`,
 * `$7E:240B`, and `<$C9>`, increments tint counter `<$C3>`, and advances script PC `+$14,Y` by 8 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_configure_screen_tint, 0x919F9B, RTS)
{
    SOE_AT(0x9F9B);
    r->x = ABSI16(r, 0x0014u, r->y);
    SOE_LOAD(0x9F9B, r->x);
    RAM16(SHAKE_MAGNITUDE_X_ADDR) = LONG16(0x910002u + r->x);
    RAM16(SHAKE_MAGNITUDE_Y_ADDR) = LONG16(0x910004u + r->x);
    DP16(r, 0xC9u) = LONG16(0x910006u + r->x);
    DP16(r, 0xC3u)++;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 8u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_carry(r, true);
}
