/*
 * $8F:C61E mode7_vehicle_cockpit_overlay_sprites, RTL, 16-bit A, 16-bit X and Y.
 * Mode 7 entity pass and seated vehicle cockpit sprite overlay.
 *
 * Traverses the flight entity linked list starting at `$7E:3DDF`, dispatches sprite drawing handlers via indirect jump
 * table `($C618,x)`, and renders cockpit overlay sprites for the Boy and Dog seated inside the Windwalker vehicle when
 * `$0B29` bit 0 is set. Full disassembly and clean C reconstruction: `docs/disassembly/engine-core/flight-horizon.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(mode7_vehicle_cockpit_overlay_sprites)

SOE_BIND(mode7_vehicle_cockpit_overlay_sprites, 0x8FC61E, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xC61E);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = RAM16(ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    if (r->y != 0) {
        do {
            SOE_AT_LOOP(0xC629, r);
            DP16(r, 0x4Cu) = r->y;
            r->x = RAM16(0x0082u + r->y);
            SOE_LOAD(0xC62B, r->x);
            soe_nz16(r, r->x);
            soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xC618u + r->x)), r);
            r->x = DP16(r, 0x4Cu);
            SOE_LOAD(0xC631, r->x);
            r->y = RAM16(0x005Eu + r->x);
            soe_nz16(r, r->y);
        } while (r->y != 0);
    }
    SOE_AT(0xC638);
    r->a = RAM16(JOYPAD_BUTTON_HOLD_TIMER_ADDR);
    if (r->a != 0) {
        SOE_AT(0xC640);
        r->a = RAM16(HUD_DIRTY_UPDATE_FLAGS_ADDR);
        if ((r->a & 1u) == 0) {
            SOE_AT(0xC6C2);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xC648);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        if ((r->a & 2u) == 0) {
            SOE_AT(0xC650);
            DP16(r, 0x26u) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x6Eu);
            DP16(r, 0x28u) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x70u);
            r->x = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x8Eu);
            SOE_LOAD(0xC65A, r->x);
            DP16(r, 0x02u) = (uint16_t)((LONG16(0x800000u + r->x) - 2u) << 3);
            r->a = (uint16_t)(LONG16(0x800002u + r->x) << 3);
            r->p |= SOE_M;
            soe_carry(r, true);
            soe_set_a8(r, soe_sbc8(r, SOE_A8(r), RAM8(SCREEN_SHAKE_Y_DISPLACEMENT_ADDR)));
            r->p &= (uint8_t)~SOE_M;
            DP16(r, 0x04u) = r->a;
            r->a = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x0Cu) | 0x0030u;
            DP16(r, 0x06u) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        }
        SOE_AT(0xC684);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        if ((r->a & 1u) != 0) {
            SOE_AT(0xC6C2);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xC68C);
        DP16(r, 0x26u) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x6Eu);
        DP16(r, 0x28u) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x70u);
        r->x = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x8Eu);
        SOE_LOAD(0xC696, r->x);
        DP16(r, 0x02u) = (uint16_t)((LONG16(0x800000u + r->x) + 0x000Au) << 3);
        r->a = (uint16_t)(LONG16(0x800002u + r->x) << 3);
        r->p |= SOE_M;
        soe_carry(r, true);
        soe_set_a8(r, soe_sbc8(r, SOE_A8(r), RAM8(SCREEN_SHAKE_Y_DISPLACEMENT_ADDR)));
        r->p &= (uint8_t)~SOE_M;
        DP16(r, 0x04u) = r->a;
        r->a = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x0Cu) | 0x0030u;
        DP16(r, 0x06u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        SOE_AT(0xC6C2);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC63D);
    SOE_AT(0xC6C2);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
