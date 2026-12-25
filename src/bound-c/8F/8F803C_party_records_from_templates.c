/*
 * $8F:803C party_records_from_templates, RTL, 16-bit A, 16-bit X and Y.
 * New game: copy the Boy's and Dog's character records into WRAM ($0A26) with one block move.
 *
 * The party's records start as copies of character records 0 (Boy) and 1 (Dog). From then on the game changes them in
 * WRAM, and the enemy index points at the WRAM copies (`$0A26`, `$0A70`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void combat_player_charge_attack_gauge_tick_bind(soe_regs r);   /* $8F:946B */
void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */

SOE_OWN_DB(party_records_from_templates)

SOE_BIND(party_records_from_templates, 0x8F803C, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x803C);
    caller_db = r->db;
    r->a = 0x0093u;
    r->x = 0xB678u;
    r->y = 0x0A26u;
    soe_mvn(r, 0x8Eu, 0x8Eu);
    r->db = 0x7Eu;
    RAM16(BOY_CHARGE_CAPACITY_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_FIST_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_BONE_CLUB_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_SPIDER_CLAW_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_GLADIATOR_SWD_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_CRUSADER_SWD_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_BONE_CRUSHER_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_BRONZE_AXE_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_KNIGHT_BASHER_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_ATOM_SMASHER_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_HORN_SPEAR_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_BRONZE_SPEAR_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_LANCE_ADDR) = 0x0100u;
    RAM16(WEAPON_SKILL_LASER_LANCE_ADDR) = 0x0100u;
    RAM16(EQUIPPED_WEAPON_ADDR) = 0u;
    RAM16(PENDING_TALK_TARGET_PTR_ADDR) = 0u;
    RAM16(DOG_FORM_INDEX_ADDR) = 0u;
    RAM16(EQUIPPED_WEAPON_STATUS_ADDR) = 0u;
    RAM16(EQUIPPED_WEAPON_STATUS_ADDR) = 0u;
    RAM16(ROOM_METATILE_DESCRIPTOR_PTR_ADDR) = 2u;
    RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) = 2u;
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8F9210u, r);   /* equipment_weapon_equip_and_buff_sync */
    combat_player_charge_attack_gauge_tick_bind(soe_pass(r));
    DP16(r, 0x46u) = 0u;
    DP16(r, 0x48u) = 0u;
    DP16(r, 0x44u) = 0u;
    DP16(r, 0x02u) = 0x0A26u;
    RAM16(STATS_PTR_BOY_ADDR) = 0x0A26u;
    DP16(r, 0x08u) = 0x0024u;
    DP16(r, 0x4Cu) = 0x4E89u;
    RAM16(ENTITY_PTR_BOY_ADDR) = 0x4E89u;
    RAM16(CAMERA_TARGET_ACTOR_PTR_ADDR) = 0x4E89u;
    RAM16(ACTIVE_COMPANION_HEAD_ADDR) = 0x4E89u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x5Eu) = 0u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x10u) = 0x0200u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x98u) = 0xFFFFu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Au) = 0u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Eu) = 0u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Cu) = 1u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x8Eu) = 0x051Du;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x94u) = ROM16(0x8C8BD3u);
    RAM16(BOY_STATS_ADDR + 0x21u) = ROM16(0x8C8F05u);
    r->a = ROM16(0x8C8E27u);
    RAM16(BOY_STATS_ADDR + 0x1Fu) = r->a;
    r->x = 0x4E89u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FB0A4u, r);   /* entity_slot_allocate_and_init */
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x3Eu) = 0x4000u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x0Cu) = 0x000Cu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x74u) = 0x0C0Cu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x6Eu) = 0x37ACu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x6Fu) = 0xCC37u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x71u) = 0x3C8Eu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x72u) = 0xCC3Cu;
    RAM16(ROOM_STEP_TRIGGER_ADDR) = 2u;
    RAM16(BOY_AI_AGGRESSION_SETTING_ADDR) = 3u;
    DP16(r, 0x02u) = 0x0A70u;
    RAM16(STATS_PTR_DOG_ADDR) = 0x0A70u;
    DP16(r, 0x08u) = 0x0024u;
    DP16(r, 0x4Cu) = 0x4F37u;
    RAM16(ENTITY_PTR_DOG_ADDR) = 0x4F37u;
    RAM16(ACTIVE_COMPANION_HEAD_ADDR) = 0x4F37u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x5Eu) = 0u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x10u) = 0x0200u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x98u) = 0xFFFFu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Au) = 0u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Eu) = 0u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Cu) = 1u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x8Eu) = 0x0561u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x94u) = ROM16(0x8C8CFFu);
    RAM16(DOG_STATS_ADDR + 0x21u) = ROM16(0x8C90C1u);
    r->a = ROM16(0x8C8FE3u);
    RAM16(DOG_STATS_ADDR + 0x1Fu) = r->a;
    r->x = 0x4F37u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FB0A4u, r);   /* entity_slot_allocate_and_init */
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x3Eu) = 0x4000u;
    r->a = 0x4000u;
    soe_nz16(r, r->a);
    multipart_child_get_or_create_primary_bind(soe_pass(r));
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x6Au) = 0xFFFFu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x98u) = r->x;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x0Cu) = 0x000Eu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x74u) = 0x0E0Eu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x6Eu) = 0x00CFu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x6Fu) = 0xC800u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x71u) = 0x3C8Eu;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x72u) = 0xCC3Cu;
    RAM16(DOG_STAMINA_RECOVERY_RATE_ADDR) = 2u;
    RAM16(DOG_AI_AGGRESSION_SETTING_ADDR) = 3u;
    r->db = caller_db;
    r->a = 3u;
    soe_nz8(r, caller_db);
}
