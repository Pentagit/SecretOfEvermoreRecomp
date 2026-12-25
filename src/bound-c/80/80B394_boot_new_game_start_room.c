/*
 * $80:B394 boot_new_game_start_room, RTL, 16-bit A, 16-bit X and Y.
 * New game start room loader and scene bootstrapper.
 *
 * Transitions from the title sequence into the new game campaign. Initializes display registers and resets memory via
 * `$80:8CC9`, retrieves the default opening room ID from `$92:8006` into room register `$0ADB`, and enters the room via
 * `enter_room` (`$8E:E4E2`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(boot_new_game_start_room, 0x808CC9)

SOE_BIND(boot_new_game_start_room, 0x80B394, RTL)
{
    SOE_AT(0xB394);
    r->a = 0x001Cu;
    r->y = 0x8000u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x808CC9u, r);   /* gameplay_session_subsystems_init */
    r->a = ROM16(0x928006u);
    ABS16(r, CURRENT_ROOM_ID_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE4E2u, r);   /* enter_room */
}
