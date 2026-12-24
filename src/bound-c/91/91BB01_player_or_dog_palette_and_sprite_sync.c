/*
 * $91:BB01 player_or_dog_palette_and_sprite_sync, RTS, 16-bit A, 16-bit X and Y.
 * Player/Dog character palette and sprite graphic synchronizer.
 *
 * Synchronizes sprite graphics and palette assignments for party members (Boy `$0F3E` or Dog `$0F40`). If entity record
 * `Y` matches a player character and override flag `$91:AE35,X` is set, updates sprite frame graphics via `$90:C9B2` and
 * reloads character sprite palette into CGRAM via `entity_apply_palette_slot` (`$90:CDDC`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_apply_palette_slot_bind(soe_regs r);   /* $90:CDDC */

SOE_ENTRY_DB(player_or_dog_palette_and_sprite_sync, 0x90C9B2, 0x90CDDC)

SOE_BIND(player_or_dog_palette_and_sprite_sync, 0x91BB01, RTS)
{
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xBB01);
    saved_x = r->x;
    soe_cmp16(r, r->y, ABS16(r, ENTITY_PTR_BOY_ADDR));
    if (r->y != ABS16(r, ENTITY_PTR_BOY_ADDR)) {
        SOE_AT(0xBB07);
        soe_cmp16(r, r->y, ABS16(r, ENTITY_PTR_DOG_ADDR));
        if (r->y != ABS16(r, ENTITY_PTR_DOG_ADDR)) {
            SOE_AT(0xBB0C);
            SOE_AT(0xBB25);
            r->x = saved_x;
            soe_nz16(r, r->x);
            return;
        }
    }
    SOE_AT(0xBB0E);
    r->a = ROM16(0x91AE35u + r->x);
    if (r->a == 0) {
        SOE_AT(0xBB25);
        r->x = saved_x;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0xBB14);
    saved_y = r->y;
    SOE_PUSH(0xBB15, saved_y);
    r->x = r->y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90C9B2u, r);   /* entity_status_flags_clear_and_restore_palette */
    r->a = DP16(r, 0x12u);
    saved_a = r->a;
    SOE_PUSH(0xBB1D, saved_a);
    r->y = saved_y;
    soe_nz16(r, r->a);
    entity_apply_palette_slot_bind(soe_pass(r));
    DP16(r, 0x12u) = saved_a;
    r->a = saved_a;
    SOE_AT(0xBB25);
    r->x = saved_x;
    soe_nz16(r, r->x);
}
