/*
 * $8E:939C ring_option_weapon_skill, RTL, 16-bit A, 16-bit X and Y.
 * Options ring: Weapon Skill.
 *
 * What pressing the options ring's Weapon Skill item does. Fades out, `$8D:896C`, then jumps by the equipped weapon's
 * school (`WEAPON_SCHOOL`) through the table at `$8E:93D8` to that school's page draw (`weapon_skill_page_draw_*`),
 * which goes on in `ring_option_weapon_skill_run_page` and `ring_option_weapon_skill_close` (v0.456.0: one routine split
 * at the stubs).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(ring_option_weapon_skill, 0x80858C, 0x8CB743, 0x8D8FD6, 0x8D8C26)

SOE_BIND(ring_option_weapon_skill, 0x8E939C, RTL)
{
    uint16_t pulled;

    SOE_AT(0x939C);
    ABS16(r, RING_MENU_DEPTH_ADDR) = 0u;
    r->a = ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR);
    soe_tcs(0x8E93A2u, r);
    pulled = soe_pull16(0x8E93A3u);
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0x93A4, r->x);
    RAM16(0x0090u + r->x) = pulled;
    DP16(r, 0x02u) = 0x0010u;
    DP16(r, 0x04u) = 0x00E0u;
    r->a = 0x00E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
    soe_call_rtl(0x8D896Cu, r);   /* ring_menu_character_stats_card_render */
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x93CD, r->x);
    r->a = ROM16(0xC459DCu + r->x);
    r->x = r->a;
    SOE_LOAD(0x93D4, r->x);
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: case 6u: goto at_93E0;
    case 4u: goto at_93EC;
    default: break;
    }
    soe_call_rtl(0x8E0000u | LONG16(0x8E0000u | (0x93D8u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_93EC:
    SOE_AT(0x93EC);
    soe_call_rtl(0x8D8FD6u, r);   /* status_menu_experience_and_stats_line_formatter */
    goto at_93F0;
at_93E0:
    SOE_AT(0x93E0);
    soe_call_rtl(0x8D8C26u, r);   /* ring_menu_dog_stats_line_formatter */
at_93F0:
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
