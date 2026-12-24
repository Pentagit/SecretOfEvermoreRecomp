/*
 * $8E:93E0 weapon_skill_page_draw_swords, RTL, 16-bit A, 16-bit X and Y.
 * Weapon skill screen: draw the sword page.
 *
 * Draws the weapon skill screen's page for the sword school (`$8D:8C26`), then joins the other pages at `$8E:93F0`. The
 * Bazooka's school uses it too. Open Evermore names it in `equipment/weapon_schools/sword.json`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(weapon_skill_page_draw_swords, 0x8D8C26)

SOE_BIND(weapon_skill_page_draw_swords, 0x8E93E0, RTL)
{
    SOE_AT(0x93E0);
    soe_call_rtl(0x8D8C26u, r);   /* ring_menu_dog_stats_line_formatter */
    SOE_AT(0x93F0);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x93F9, r->x);
    r->a = ROM16(0xC459DCu + r->x);
    r->x = r->a;
    SOE_LOAD(0x9400, r->x);
    soe_nz16(r, r->x);
    soe_call_rtl(0x8E0000u | LONG16(0x8E0000u | (0x9404u + r->x)), r);   /* a jump: the handler returns for this routine */
}
