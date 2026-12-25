/*
 * $8E:93EC weapon_skill_page_draw_spears, RTL, 16-bit A, 16-bit X and Y.
 * Weapon skill screen: draw the spear page.
 *
 * Draws the weapon skill screen's page for the spear school (`$8D:8FD6`) and runs on into `$8E:93F0`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(weapon_skill_page_draw_spears, 0x8D8FD6)

SOE_BIND(weapon_skill_page_draw_spears, 0x8E93EC, RTL)
{
    SOE_AT(0x93EC);
    soe_call_rtl(0x8D8FD6u, r);   /* status_menu_experience_and_stats_line_formatter */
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
