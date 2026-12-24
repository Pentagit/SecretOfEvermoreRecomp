/*
 * Routine: $8F81C9 (boy_load_weapon)
 * Bank: $8F
 *
 * Loads the Boy's equipped weapon descriptor from Bank $C4 ($C4:3874,x or
 * $C4:388E,x for Bazooka ammo when X == $001A), populates combat parameters
 * ($0A39..$0A6E, $1460..$1462), uploads the weapon sprite palette via
 * $90:CF3A, and updates weapon charge rate in $0A52.
 */

#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(boy_load_weapon)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(boy_load_weapon, 0x8F81C9, RTL)
{
    bool kept;

    SOE_AT(0x81C9);
    soe_cmp16(r, r->x, 0x001Au);
    if (r->x != 0x001Au) {
        SOE_AT(0x81DB);
        r->a = ROM16(0xC43874u + r->x);
    } else {
        SOE_AT(0x81CE);
        r->x = ABS16(r, AMMO_SELECTED_TYPE_ADDR) & 0x00FFu;
        r->a = ROM16(0xC4388Eu + r->x);
    }
    SOE_AT(0x81DF);
    ABS16(r, BOY_STATS_ADDR + 0x13u) = ROM16(0xC40006u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x32u) = ROM16(0xC40008u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x34u) = ROM16(0xC4000Au + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x36u) = ROM16(0xC4000Cu + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x38u) = ROM16(0xC4000Eu + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x3Au) = ROM16(0xC40010u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x3Cu) = ROM16(0xC40012u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x3Eu) = ROM16(0xC40014u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x48u) = ROM16(0xC40016u + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x40u) = ROM16(0xC40018u + r->a);
    ABS16(r, BOY_IDLE_ANIMATION_ADDR) = ROM16(0xC4001Au + r->a);
    ABS16(r, BOY_IDLE_ANIMATION_RARE_ADDR) = ROM16(0xC4001Cu + r->a);
    ABS16(r, BOY_STATS_ADDR + 0x46u) = 0x414Eu;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x74u) = 0x0C0Cu;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x0Cu) = 0x000Cu;
    r->x = r->a;
    r->a = ABS16(r, WEAPON_PALETTE_ADDR);
    if (r->a == 0) {
        SOE_AT(0x8251);
        r->a = ROM16(0xC40004u + r->x);
    } else {
        SOE_AT(0x824B);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0xA7CBu);
    }
    SOE_AT(0x8255);
    ABS16(r, BOY_STATS_ADDR + 9u) = r->a;
    ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0x000Cu) = r->a;
    r->x = 0x000Cu;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    r->a = (uint16_t)((ABSI16(r, WEAPON_SKILL_FIST_ADDR + 1u, r->x) & 0x00FFu) << 1);
    if ((int16_t)(r->a - ABS16(r, ROOM_STEP_TRIGGER_ADDR)) < 0) {
        SOE_AT(0x8271);
        ABS16(r, ROOM_STEP_TRIGGER_ADDR) = r->a;
    }
    SOE_AT(0x8274);
    kept = ((r->a << 8 | r->a >> 8) & 0x8000u) != 0;
    r->a = (uint16_t)((r->a << 8 | r->a >> 8) << 1);
    ABS16(r, BOY_STATS_ADDR + 0x2Cu) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
}
