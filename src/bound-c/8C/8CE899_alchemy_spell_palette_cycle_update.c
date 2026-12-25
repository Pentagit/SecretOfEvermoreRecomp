/*
 * $8C:E899 alchemy_spell_palette_cycle_update, RTL, 16-bit A, 16-bit X and Y.
 * Update active alchemy formula palette cycling stage.
 *
 * Updates palette cycling for active alchemy formulas. Shifts index left, clamps to slot `$0E`, reads cycle phase
 * `$23CB`, computes palette address offset (`+$A7CB`), saves into `$1278,X`, and uploads via `load_sprite_palette`
 * (`$90:CF3A`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(alchemy_spell_palette_cycle_update)

SOE_BIND(alchemy_spell_palette_cycle_update, 0x8CE899, RTL)
{
    SOE_AT(0xE899);
    soe_carry(r, (r->a & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), 0xFFF0u);
    if (r->p & SOE_N) {
        SOE_AT(0xE8B0);
        return;
    }
    SOE_AT(0xE89F);
    r->x = r->a;
    r->a = ABS16(r, ALCHEMY_PALETTE_CYCLE_PHASE_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xE8B0);
        return;
    }
    SOE_AT(0xE8A5);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0xA7CBu);
    ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, r->x) = r->a;
    soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
    SOE_AT(0xE8B0);
}
