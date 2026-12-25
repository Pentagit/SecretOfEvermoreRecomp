/*
 * $8D:B1D2 save_menu_sram_slot_checksum_and_validator, RTL, 16-bit A, 16-bit X and Y.
 * Validates battery-backed SRAM save slots, computing checksums and loading player preview metadata.
 *
 * Low confidence — Validates battery-backed SRAM save slots, computing checksums and loading player preview metadata.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define WMADDH      0x2183u
#define WMADDL      0x2181u

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void sram_compute_checksum_bind(soe_regs r);   /* $8D:B478 */

SOE_OWN_DB(save_menu_sram_slot_checksum_and_validator)

SOE_BIND(save_menu_sram_slot_checksum_and_validator, 0x8DB1D2, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xB1D2);
    caller_db = r->db;
    r->db = 0x30u;
    DP16(r, 0x26u) = DP16(r, 0x22u);
    DP16(r, 0x28u) = DP16(r, 0x24u);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x2Eu), 2u);
    DP16(r, 0x22u) = r->a;
    DP16(r, 0x24u) = 0x0030u;
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x2Eu), 0x0026u);
    DP16(r, 0x22u) = r->a;
    DP16(r, 0x26u) = 0x2210u;
    DP16(r, 0x28u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x2Eu), 0x004Au);
    DP16(r, 0x22u) = r->a;
    DP16(r, 0x26u) = 0x2234u;
    DP16(r, 0x28u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    r->x = DP16(r, 0x2Eu);
    SOE_LOAD(0xB21D, r->x);
    LONG16(0x30006Eu + r->x) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x2Au);
    LONG16(0x300088u + r->x) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Au);
    LONG16(0x30008Au + r->x) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Cu);
    LONG16(0x30008Cu + r->x) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x9Eu);
    LONG16(0x30008Eu + r->x) = RAM16(BOY_STATS_ADDR + 0x0Fu);
    LONG16(0x300090u + r->x) = RAM16(BOY_STATS_ADDR + 0x19u);
    LONG16(0x300092u + r->x) = RAM16(BOY_STATS_ADDR + 0x1Bu);
    LONG16(0x300094u + r->x) = RAM16(BOY_STATS_ADDR + 0x1Du);
    LONG16(0x300096u + r->x) = RAM16(BOY_STATS_ADDR + 0x1Fu);
    LONG16(0x300098u + r->x) = RAM16(BOY_STATS_ADDR + 0x21u);
    LONG16(0x30009Au + r->x) = RAM16(BOY_STATS_ADDR + 0x23u);
    LONG16(0x30009Bu + r->x) = RAM16(BOY_STATS_ADDR + 0x24u);
    LONG16(0x30009Du + r->x) = RAM16(BOY_STATS_ADDR + 0x2Au);
    LONG16(0x30009Fu + r->x) = RAM16(BOY_STATS_ADDR + 0x2Cu);
    r->a = soe_io_read16(0x4F29u);
    LONG16(0x3000A1u + r->x) = r->a;
    r->a = soe_io_read16(0x4F2Bu);
    LONG16(0x3000A3u + r->x) = r->a;
    r->a = soe_io_read16(0x4F2Du);
    LONG16(0x3000A5u + r->x) = r->a;
    r->a = soe_io_read16(0x4F2Fu);
    LONG16(0x3000A7u + r->x) = r->a;
    r->a = soe_io_read16(0x4F31u);
    LONG16(0x3000A9u + r->x) = r->a;
    r->a = soe_io_read16(0x4F33u);
    LONG16(0x3000ABu + r->x) = r->a;
    r->a = soe_io_read16(0x4F35u);
    LONG16(0x3000ADu + r->x) = r->a;
    LONG16(0x3000AFu + r->x) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x2Au);
    LONG16(0x3000C9u + r->x) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Au);
    LONG16(0x3000CBu + r->x) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Cu);
    LONG16(0x3000CDu + r->x) = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x9Eu);
    LONG16(0x3000CFu + r->x) = RAM16(DOG_STATS_ADDR + 0x0Fu);
    LONG16(0x3000D1u + r->x) = RAM16(DOG_STATS_ADDR + 0x19u);
    LONG16(0x3000D3u + r->x) = RAM16(DOG_STATS_ADDR + 0x1Bu);
    LONG16(0x3000D5u + r->x) = RAM16(DOG_STATS_ADDR + 0x1Du);
    LONG16(0x3000D7u + r->x) = RAM16(DOG_STATS_ADDR + 0x1Fu);
    LONG16(0x3000D9u + r->x) = RAM16(DOG_STATS_ADDR + 0x21u);
    LONG16(0x3000DBu + r->x) = RAM16(DOG_STATS_ADDR + 0x23u);
    LONG16(0x3000DCu + r->x) = RAM16(DOG_STATS_ADDR + 0x24u);
    LONG16(0x3000DEu + r->x) = RAM16(DOG_STATS_ADDR + 0x2Au);
    LONG16(0x3000E0u + r->x) = RAM16(DOG_STATS_ADDR + 0x2Cu);
    r->a = soe_io_read16(0x4FD7u);
    LONG16(0x3000E2u + r->x) = r->a;
    r->a = soe_io_read16(0x4FD9u);
    LONG16(0x3000E4u + r->x) = r->a;
    r->a = soe_io_read16(0x4FDBu);
    LONG16(0x3000E6u + r->x) = r->a;
    r->a = soe_io_read16(0x4FDDu);
    LONG16(0x3000E8u + r->x) = r->a;
    r->a = soe_io_read16(0x4FDFu);
    LONG16(0x3000EAu + r->x) = r->a;
    r->a = soe_io_read16(0x4FE1u);
    LONG16(0x3000ECu + r->x) = r->a;
    r->a = soe_io_read16(0x4FE3u);
    LONG16(0x3000EEu + r->x) = r->a;
    r->y = DP16(r, 0x2Eu);
    SOE_LOAD(0xB326, r->y);
    r->x = 0u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xB328, r);
        LONG16(0x300070u + r->y) = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x46u + r->x);
        r->a = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x46u + r->x);
        LONG16(0x3000B1u + r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_cmp16(r, r->x, 0x0018u);
    } while (r->x != 0x0018u);
    SOE_AT(0xB33F);
    r->x = DP16(r, 0x2Eu);
    soe_io_write16(0x4312u, (uint16_t)(r->x + 0x00F0u));
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0065u);
    soe_io_write16(WMADDL, 0x0ABAu);
    soe_io_write8(WMADDH, 0u);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(r->x + 0x0155u));
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x00A2u);
    soe_io_write16(WMADDL, 0x2F52u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(r->x + 0x01F7u));
    soe_io_write16(WMADDL, 0x2258u);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0092u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(r->x + 0x0289u));
    soe_io_write16(WMADDL, 0x22FFu);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x005Cu);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_io_write16(0x4312u, (uint16_t)(r->x + 0x02E5u));
    soe_io_write16(WMADDL, 0x2361u);
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x002Cu);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 0x0311u);
    soe_io_write16(0x4312u, r->a);
    soe_io_write16(WMADDL, 0x2513u);
    r->a = 0x2513u;
    r->p |= SOE_M;
    soe_io_write8(0x4314u, 0x30u);
    soe_io_write8(0x4311u, 0x80u);
    soe_io_write16(0x4315u, 0x0020u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(0x4310u, 0x80u);
    soe_io_write8(MDMAEN, 2u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    r->x += 2u;
    r->y = 0x032Fu;
    soe_nz16(r, r->y);
    sram_compute_checksum_bind(soe_pass(r));
    r->x = DP16(r, 0x2Eu);
    SOE_LOAD(0xB470, r->x);
    LONG16(0x300000u + r->x) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
