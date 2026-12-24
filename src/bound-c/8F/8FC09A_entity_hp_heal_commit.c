/*
 * $8F:C09A entity_hp_heal_commit, RTL, 16-bit A, 16-bit X and Y.
 * Apply HP restoration, flash palette effect, and update player HUD.
 *
 * Commits HP healing to target entity `Y`. Triggers a green screen/palette flash (ID `$7E80`) through `$90:D858`, adds
 * the heal amount to current HP at `$002A,y`, and clamps it against max HP from master stat table `$8E:000F,x`. If the
 * target is the Boy or Dog ($Y \ge 0x4E89$), it calls `$8F:9144` to update the on-screen HUD health meters. Finally,
 * zeroes the affliction ticker at `$0076,y` and clears the unconscious bit (`$0400`) in `$0012,y`. Full disassembly and
 * clean C reconstruction: `docs/disassembly/combat/healing-spells.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_hp_add_clamped_bind(soe_regs r);   /* $8F:C0A5 */

SOE_ENTRY_DB(entity_hp_heal_commit, 0x90D858, 0x8FC0A5)

SOE_BIND(entity_hp_heal_commit, 0x8FC09A, RTL)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xC09A);
    saved_y = r->y;
    saved_a = r->a;
    r->x = 0x7E80u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90D858u, r);   /* combat_damage_popup_number_enqueue */
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    entity_hp_add_clamped_bind(soe_pass(r));
}
