/*
 * $8C:F17C select_switch_character, RTS, 16-bit A, 16-bit X and Y.
 * Select pressed: start the pending character-switch script or request a switch.
 *
 * The game's own button hotkey. Nothing happens while a character is inactive (`+$10` bit `$20`, set by the halt routine
 * `$8F:CD7E` for cutscenes). Its script start (`$8C:CE5C`: pointer from the table at `$92:8000`, `$8C:CF18` allocates,
 * `$8C:CE86` queues) is the safe way for a hack to start a script from the main loop.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(select_switch_character)

SOE_ENTRY_DB(select_switch_character, 0x8CCE5C, 0x8CF1A7)

SOE_BIND(select_switch_character, 0x8CF17C, RTS)
{
    SOE_AT(0xF17C);
    r->x = ABS16(r, ROOM_HOOK_3_SCRIPT_ID_ADDR);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xF197);
        r->a = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x10u) | ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x10u);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x0020u);
        if ((r->a & 0x0020u) != 0) {
            SOE_AT(0xF1A6);
            return;
        }
        SOE_AT(0xF1A2);
        soe_call_rtl(0x8CF1A7u, r);   /* character_swap_palette_flash_and_camera_retarget */
        SOE_AT(0xF1A6);
        return;
    }
    SOE_AT(0xF181);
    r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0020u);
    if ((r->a & 0x0020u) != 0) {
        SOE_AT(0xF1A6);
        return;
    }
    SOE_AT(0xF18C);
    soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
    ABS16(r, ROOM_HOOK_3_SCRIPT_ID_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
}
