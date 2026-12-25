/*
 * $8D:B4FA save_slot_load, RTL, 16-bit A, 16-bit X and Y.
 * Load save slot from SRAM into WRAM.
 *
 * Loads the save slot the player chose (`ACTIVE_SAVE_SLOT`, `$7E:0B3B`, slot·2) from battery RAM (bank `$30`) into WRAM:
 * first field by field (names, the characters' records), then in six DMA blocks, the same blocks the save writer uses
 * (`save_menu_sram_slot_checksum_and_validator`, `$8D:B323`-`$B46F`), read the other way. Previously misnamed as an
 * alchemy menu formatter: `$C4:599A` is the slot base table (`$6002`, `$6333`, `$6664`, `$6995`), not a formula table.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define WMADDH      0x2183u
#define WMADDL      0x2181u

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */

SOE_OWN_DB(save_slot_load)

SOE_BIND(save_slot_load, 0x8DB4FA, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;

    SOE_AT(0xB4FA);
    caller_db = r->db;
    r->db = 0x30u;
    DP16(r, 0x28u) = 0x0030u;
    r->x = RAM16(ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xB505, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ROM16(0xC4599Au + r->x), 0x0026u);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x22u) = 0x2210u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    r->x = RAM16(ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xB520, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ROM16(0xC4599Au + r->x), 0x004Au);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x22u) = 0x2234u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    r->x = RAM16(ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xB53B, r->x);
    r->x = ROM16(0xC4599Au + r->x);
    SOE_LOAD(0xB542, r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x2Au) = LONG16(0x30006Eu + r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Au) = LONG16(0x300088u + r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Cu) = LONG16(0x30008Au + r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Eu) = LONG16(0x30008Cu + r->x);
    RAM16(BOY_STATS_ADDR + 0x0Fu) = LONG16(0x30008Eu + r->x);
    RAM16(BOY_STATS_ADDR + 0x19u) = LONG16(0x300090u + r->x);
    RAM16(BOY_STATS_ADDR + 0x1Bu) = LONG16(0x300092u + r->x);
    RAM16(BOY_STATS_ADDR + 0x1Du) = LONG16(0x300094u + r->x);
    RAM16(BOY_STATS_ADDR + 0x1Fu) = LONG16(0x300096u + r->x);
    RAM16(BOY_STATS_ADDR + 0x21u) = LONG16(0x300098u + r->x);
    RAM16(BOY_STATS_ADDR + 0x23u) = LONG16(0x30009Au + r->x);
    RAM16(BOY_STATS_ADDR + 0x24u) = LONG16(0x30009Bu + r->x);
    RAM16(BOY_STATS_ADDR + 0x2Au) = LONG16(0x30009Du + r->x);
    RAM16(BOY_STATS_ADDR + 0x2Cu) = LONG16(0x30009Fu + r->x);
    soe_io_write16(0x4F29u, LONG16(0x3000A1u + r->x));
    soe_io_write16(0x4F2Bu, LONG16(0x3000A3u + r->x));
    soe_io_write16(0x4F2Du, LONG16(0x3000A5u + r->x));
    soe_io_write16(0x4F2Fu, LONG16(0x3000A7u + r->x));
    soe_io_write16(0x4F31u, LONG16(0x3000A9u + r->x));
    soe_io_write16(0x4F33u, LONG16(0x3000ABu + r->x));
    soe_io_write16(0x4F35u, LONG16(0x3000ADu + r->x));
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x2Au) = LONG16(0x3000AFu + r->x);
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Au) = LONG16(0x3000C9u + r->x);
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Cu) = LONG16(0x3000CBu + r->x);
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Eu) = LONG16(0x3000CDu + r->x);
    RAM16(DOG_STATS_ADDR + 0x0Fu) = LONG16(0x3000CFu + r->x);
    RAM16(DOG_STATS_ADDR + 0x19u) = LONG16(0x3000D1u + r->x);
    RAM16(DOG_STATS_ADDR + 0x1Bu) = LONG16(0x3000D3u + r->x);
    RAM16(DOG_STATS_ADDR + 0x1Du) = LONG16(0x3000D5u + r->x);
    RAM16(DOG_STATS_ADDR + 0x1Fu) = LONG16(0x3000D7u + r->x);
    RAM16(DOG_STATS_ADDR + 0x21u) = LONG16(0x3000D9u + r->x);
    RAM16(DOG_STATS_ADDR + 0x23u) = LONG16(0x3000DBu + r->x);
    RAM16(DOG_STATS_ADDR + 0x24u) = LONG16(0x3000DCu + r->x);
    RAM16(DOG_STATS_ADDR + 0x2Au) = LONG16(0x3000DEu + r->x);
    RAM16(DOG_STATS_ADDR + 0x2Cu) = LONG16(0x3000E0u + r->x);
    soe_io_write16(0x4FD7u, LONG16(0x3000E2u + r->x));
    soe_io_write16(0x4FD9u, LONG16(0x3000E4u + r->x));
    soe_io_write16(0x4FDBu, LONG16(0x3000E6u + r->x));
    soe_io_write16(0x4FDDu, LONG16(0x3000E8u + r->x));
    soe_io_write16(0x4FDFu, LONG16(0x3000EAu + r->x));
    soe_io_write16(0x4FE1u, LONG16(0x3000ECu + r->x));
    r->a = LONG16(0x3000EEu + r->x);
    soe_io_write16(0x4FE3u, r->a);
    r->y = r->x;
    r->x = 0u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xB64B, r);
        RAM16(ENTITY_PLAYER_BOY_ADDR + 0x46u + r->x) = LONG16(0x300070u + r->y);
        r->a = LONG16(0x3000B1u + r->y);
        RAM16(ENTITY_COMPANION_DOG_ADDR + 0x46u + r->x) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_cmp16(r, r->x, 0x0018u);
    } while (r->x != 0x0018u);
    SOE_AT(0xB662);
    r->x = RAM16(ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xB662, r->x);
    saved_x = ROM16(0xC4599Au + r->x);
    SOE_PUSH(0xB66A, saved_x);
    r->a = (uint16_t)(RAM16(BOY_STATS_ADDR + 0x2Au) + 1u);
    DP16(r, 0x12u) = r->a;
    r->x = (uint16_t)((r->a << 1) + DP16(r, 0x12u));
    SOE_LOAD(0xB675, r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x94u) = ROM16(0x8C8BCDu + r->x);
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x95u) = ROM16(0x8C8BCEu + r->x);
    r->a = (uint16_t)(RAM16(DOG_STATS_ADDR + 0x2Au) + 1u);
    DP16(r, 0x12u) = r->a;
    r->x = (uint16_t)((r->a << 1) + DP16(r, 0x12u));
    SOE_LOAD(0xB690, r->x);
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x94u) = ROM16(0x8C8CF9u + r->x);
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x95u) = ROM16(0x8C8CFAu + r->x);
    soe_io_write16(0x4312u, (uint16_t)(saved_x + 0x00F0u));
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0065u);
    soe_io_write16(WMADDL, 0x0ABAu);
    soe_io_write8(WMADDH, 0u);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(saved_x + 0x0155u));
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x00A2u);
    soe_io_write16(WMADDL, 0x2F52u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(saved_x + 0x01F7u));
    soe_io_write16(WMADDL, 0x2258u);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0092u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(saved_x + 0x0289u));
    soe_io_write16(WMADDL, 0x22FFu);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x005Cu);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(saved_x + 0x02E5u));
    soe_io_write16(WMADDL, 0x2361u);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x002Cu);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, false);
    r->a = soe_adc16(r, saved_x, 0x0311u);
    soe_io_write16(0x4312u, r->a);
    soe_io_write16(WMADDL, 0x2513u);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0020u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    r->a = 1u | RAM16(SCRIPT_EXECUTION_LOCK_FLAGS_ADDR);
    RAM16(SCRIPT_EXECUTION_LOCK_FLAGS_ADDR) = r->a;
    r->x = saved_x;
    r->y = 0x0020u;
    soe_nz16(r, r->a);
}
