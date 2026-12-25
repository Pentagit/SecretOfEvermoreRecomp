/* Reconstructed from Secret of Evermore (USA) [$8F9210..$8F9369].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"
#include "soe_ram.h"

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

static inline void cmp16(soe_regs r, uint16_t a, uint16_t b) {
    uint16_t d = (uint16_t)(a - b);
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z | SOE_FLAG_C)) |
                     (a >= b ? SOE_FLAG_C : 0) |
                     (d == 0 ? SOE_FLAG_Z : 0) |
                     ((d & 0x8000u) ? SOE_FLAG_N : 0));
}

void boy_load_weapon_bind(soe_regs r);

SOE_WRAM_DB(equipment_weapon_equip_and_buff_sync)

SOE_ENTRY_DB(equipment_weapon_equip_and_buff_sync, 0x8F81C9)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(equipment_weapon_equip_and_buff_sync, 0x8F9210, RTL)
{
    SOE_AT(0x9210);
    r->x = ABS16(r, EQUIPMENT_GRANT_COMMAND_ADDR);
    SOE_LOAD(0x9210, r->x);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0x9215);
        r->y = ROM16(0x8CBBB0u + r->x);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = ROM16(0x8CBBD8u + r->x) | ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        ABS16(r, EQUIPMENT_GRANT_COMMAND_ADDR) = 0xFFFFu;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
        r->x = 0x4E89u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
        r->x = 0x4F37u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
    }
    SOE_AT(0x9240);
    r->x = ABS16(r, EQUIPMENT_TAKE_COMMAND_ADDR);
    SOE_LOAD(0x9240, r->x);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0x9245);
        r->y = ROM16(0x8CBBB0u + r->x);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = (ROM16(0x8CBBD8u + r->x) ^ 0xFFFFu) & ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        ABS16(r, EQUIPMENT_TAKE_COMMAND_ADDR) = 0xFFFFu;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
        r->x = 0x4E89u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
        r->x = 0x4F37u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
    }
    SOE_AT(0x9273);
    r->x = ABS16(r, ROOM_TILESET_GRAPHIC_BANK_ADDR);
    SOE_LOAD(0x9273, r->x);
    soe_nz16(r, r->x);
    if (r->x != 0) {
        SOE_AT(0x9278);
        if (!(r->p & SOE_N)) {
            SOE_AT(0x92B2);
            ABS16(r, PENDING_TALK_TARGET_PTR_ADDR) = 0xFFFFu;
            ABS16(r, RING_MENU_WEAPON_CURSOR_SPRITE_OFFSET_ADDR) = 0x0165u;
            ABS16(r, RING_MENU_WEAPON_CURSOR_SPRITE_OFFSET_ADDR + 1u) = 0xCA01u;
            r->p |= SOE_M;
            ABS8(r, DOG_COMPANION_ATTACK_MODE_ADDR + 1u) = (uint8_t)ROM16(0xC459DCu + r->x);
            r->p &= (uint8_t)~SOE_M;
            r->y = ROM16(0xC459A4u + r->x);
            r->a = ROM16(0xC459C0u + r->x) | ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
            ABS16(r, EQUIPPED_WEAPON_ADDR) = r->x;
            r->p |= SOE_X;
            r->x &= 0x00FFu;
            ABS8(r, DOG_COMPANION_ATTACK_MODE_ADDR) = (uint8_t)r->x;
            r->p &= (uint8_t)~SOE_X;
            ABS16(r, ROOM_TILESET_GRAPHIC_BANK_ADDR) = 0u;
            r->y &= 0x00FFu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        } else {
            SOE_AT(0x927A);
            r->x = 0u;
            soe_nz16(r, r->x);
            do {
                SOE_AT_LOOP(0x927D, r);
                r->x += 2u;
                r->y = ROM16(0xC459A4u + r->x);
                r->a = (ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) | ROM16(0xC459C0u + r->x)) ^ ROM16(0xC459C0u + r->x);
                ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
                soe_cmp16(r, r->x, 0x001Au);
            } while (r->x < 0x001Au);
            SOE_AT(0x9297);
            r->p |= SOE_M;
            ABS8(r, DOG_COMPANION_ATTACK_MODE_ADDR) = 0u;
            ABS8(r, DOG_COMPANION_ATTACK_MODE_ADDR + 1u) = 0u;
            ABS8(r, PACIFIED_ADDR) = 1u;
            soe_set_a8(r, 1u);
            r->p &= (uint8_t)~SOE_M;
            ABS16(r, ROOM_TILESET_GRAPHIC_BANK_ADDR) = 0u;
            ABS16(r, EQUIPPED_WEAPON_ADDR) = 0u;
            soe_nz8(r, SOE_A8(r));
            soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        }
    }
    SOE_AT(0x92EF);
    r->a = ABS16(r, PACIFIED_ADDR);
    if (r->a == 0) {
        SOE_AT(0x935E);
        r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
        soe_cmp16(r, r->x, ABS16(r, PENDING_TALK_TARGET_PTR_ADDR));
        if (r->x == ABS16(r, PENDING_TALK_TARGET_PTR_ADDR)) {
            SOE_AT(0x935D);
            return;
        }
        SOE_AT(0x9366);
        ABS16(r, PENDING_TALK_TARGET_PTR_ADDR) = r->x;
        boy_load_weapon_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x92F4);
    r->a = r->d;
    soe_cmp16(r, r->d, ABS16(r, PENDING_TALK_TARGET_PTR_ADDR));
    if (r->d == ABS16(r, PENDING_TALK_TARGET_PTR_ADDR)) {
        SOE_AT(0x935D);
        return;
    }
    SOE_AT(0x92FA);
    ABS16(r, PENDING_TALK_TARGET_PTR_ADDR) = r->a;
    ABS16(r, BOY_STATS_ADDR + 0x32u) = 0x3EFEu;
    ABS16(r, BOY_STATS_ADDR + 0x34u) = 0x3F0Eu;
    ABS16(r, BOY_STATS_ADDR + 0x36u) = 0x3F1Eu;
    ABS16(r, BOY_STATS_ADDR + 0x40u) = 0x3F2Eu;
    ABS16(r, BOY_STATS_ADDR + 0x46u) = 0x414Eu;
    ABS16(r, BOY_IDLE_ANIMATION_ADDR) = 0x3EAEu;
    ABS16(r, BOY_IDLE_ANIMATION_RARE_ADDR) = 0x3EAEu;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu) = 0x0400u;
    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu) = 0x0400u;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x12u) &= (uint16_t)~0x0800u;
    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x12u) &= (uint16_t)~0x0800u;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x74u) = 0x0C0Cu;
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x0Cu) = 0x000Cu;
    r->a = ABS16(r, WEAPON_PALETTE_ADDR);
    if (r->a == 0) {
        SOE_AT(0x934D);
        r->a = 0xAD0Bu;
    } else {
        SOE_AT(0x9347);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0xA7CBu);
    }
    SOE_AT(0x9350);
    ABS16(r, BOY_STATS_ADDR + 9u) = r->a;
    ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0x000Cu) = r->a;
    r->x = 0x000Cu;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
    SOE_AT(0x935D);
}
