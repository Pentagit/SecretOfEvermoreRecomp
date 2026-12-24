/*
 * $80:D58B mode7_flight_hud_indicator_oam_formatter, RTS, 16-bit A, 16-bit X and Y.
 * Updates tile indices of the 64 tilted horizon seam sprites ($7E:ACC0..$7E:ADDE) from roll tables $80:EA93..$80:F093.
 *
 * Writes pre-tilted 16×16 tile numbers into the 64 horizon seam sprites in Low OAM slots `56..119`
 * (`$7E:ACC0..$7E:ADDE`, stride 4) as a function of the aircraft's roll/bank angle `$7E:14C6` (`0..30`, neutral `15`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(mode7_flight_hud_indicator_oam_formatter)

SOE_BIND(mode7_flight_hud_indicator_oam_formatter, 0x80D58B, RTS)
{
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0xD58B);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = (uint16_t)(RAM16(MODE7_AIRCRAFT_YAW_HEADING_ADDR) << 3);
    before = r->a;
    r->x = (uint16_t)(before << 1);
    SOE_LOAD(0xD598, r->x);
    r->a = 0xACC0u;
    RAM8(0xACC0u) = ROM8(0x80EAA2u + r->x);
    RAM8(0x0004u + 0xACC0u) = ROM8(0x80EAA1u + r->x);
    RAM8(0x0008u + 0xACC0u) = ROM8(0x80EAA0u + r->x);
    RAM8(0x000Cu + 0xACC0u) = ROM8(0x80EA9Fu + r->x);
    RAM8(0x0010u + 0xACC0u) = ROM8(0x80EA9Eu + r->x);
    RAM8(0x0014u + 0xACC0u) = ROM8(0x80EA9Du + r->x);
    RAM8(0x0018u + 0xACC0u) = ROM8(0x80EA9Cu + r->x);
    RAM8(0x001Cu + 0xACC0u) = ROM8(0x80EA9Bu + r->x);
    RAM8(0x0020u + 0xACC0u) = ROM8(0x80EA9Au + r->x);
    RAM8(0x0024u + 0xACC0u) = ROM8(0x80EA99u + r->x);
    RAM8(0x0028u + 0xACC0u) = ROM8(0x80EA98u + r->x);
    RAM8(0x002Cu + 0xACC0u) = ROM8(0x80EA97u + r->x);
    RAM8(0x0030u + 0xACC0u) = ROM8(0x80EA96u + r->x);
    RAM8(0x0034u + 0xACC0u) = ROM8(0x80EA95u + r->x);
    RAM8(0x0038u + 0xACC0u) = ROM8(0x80EA94u + r->x);
    RAM8(0x003Cu + 0xACC0u) = ROM8(0x80EA93u + r->x);
    RAM8(0x0040u + 0xACC0u) = ROM8(0x80ECA2u + r->x);
    RAM8(0x0044u + 0xACC0u) = ROM8(0x80ECA1u + r->x);
    RAM8(0x0048u + 0xACC0u) = ROM8(0x80ECA0u + r->x);
    RAM8(0x004Cu + 0xACC0u) = ROM8(0x80EC9Fu + r->x);
    RAM8(0x0050u + 0xACC0u) = ROM8(0x80EC9Eu + r->x);
    RAM8(0x0054u + 0xACC0u) = ROM8(0x80EC9Du + r->x);
    RAM8(0x0058u + 0xACC0u) = ROM8(0x80EC9Cu + r->x);
    RAM8(0x005Cu + 0xACC0u) = ROM8(0x80EC9Bu + r->x);
    RAM8(0x0060u + 0xACC0u) = ROM8(0x80EC9Au + r->x);
    RAM8(0x0064u + 0xACC0u) = ROM8(0x80EC99u + r->x);
    RAM8(0x0068u + 0xACC0u) = ROM8(0x80EC98u + r->x);
    RAM8(0x006Cu + 0xACC0u) = ROM8(0x80EC97u + r->x);
    RAM8(0x0070u + 0xACC0u) = ROM8(0x80EC96u + r->x);
    RAM8(0x0074u + 0xACC0u) = ROM8(0x80EC95u + r->x);
    RAM8(0x0078u + 0xACC0u) = ROM8(0x80EC94u + r->x);
    RAM8(0x007Cu + 0xACC0u) = ROM8(0x80EC93u + r->x);
    RAM8(0x0080u + 0xACC0u) = ROM8(0x80EEA2u + r->x);
    RAM8(0x0084u + 0xACC0u) = ROM8(0x80EEA1u + r->x);
    RAM8(0x0088u + 0xACC0u) = ROM8(0x80EEA0u + r->x);
    RAM8(0x008Cu + 0xACC0u) = ROM8(0x80EE9Fu + r->x);
    RAM8(0x0090u + 0xACC0u) = ROM8(0x80EE9Eu + r->x);
    RAM8(0x0094u + 0xACC0u) = ROM8(0x80EE9Du + r->x);
    RAM8(0x0098u + 0xACC0u) = ROM8(0x80EE9Cu + r->x);
    RAM8(0x009Cu + 0xACC0u) = ROM8(0x80EE9Bu + r->x);
    RAM8(0x00A0u + 0xACC0u) = ROM8(0x80EE9Au + r->x);
    RAM8(0x00A4u + 0xACC0u) = ROM8(0x80EE99u + r->x);
    RAM8(0x00A8u + 0xACC0u) = ROM8(0x80EE98u + r->x);
    RAM8(0x00ACu + 0xACC0u) = ROM8(0x80EE97u + r->x);
    RAM8(0x00B0u + 0xACC0u) = ROM8(0x80EE96u + r->x);
    RAM8(0x00B4u + 0xACC0u) = ROM8(0x80EE95u + r->x);
    RAM8(0x00B8u + 0xACC0u) = ROM8(0x80EE94u + r->x);
    RAM8(0x00BCu + 0xACC0u) = ROM8(0x80EE93u + r->x);
    RAM8(0x00C0u + 0xACC0u) = ROM8(0x80F0A2u + r->x);
    RAM8(0x00C4u + 0xACC0u) = ROM8(0x80F0A1u + r->x);
    RAM8(0x00C8u + 0xACC0u) = ROM8(0x80F0A0u + r->x);
    RAM8(0x00CCu + 0xACC0u) = ROM8(0x80F09Fu + r->x);
    RAM8(0x00D0u + 0xACC0u) = ROM8(0x80F09Eu + r->x);
    RAM8(0x00D4u + 0xACC0u) = ROM8(0x80F09Du + r->x);
    RAM8(0x00D8u + 0xACC0u) = ROM8(0x80F09Cu + r->x);
    RAM8(0x00DCu + 0xACC0u) = ROM8(0x80F09Bu + r->x);
    RAM8(0x00E0u + 0xACC0u) = ROM8(0x80F09Au + r->x);
    RAM8(0x00E4u + 0xACC0u) = ROM8(0x80F099u + r->x);
    RAM8(0x00E8u + 0xACC0u) = ROM8(0x80F098u + r->x);
    RAM8(0x00ECu + 0xACC0u) = ROM8(0x80F097u + r->x);
    RAM8(0x00F0u + 0xACC0u) = ROM8(0x80F096u + r->x);
    RAM8(0x00F4u + 0xACC0u) = ROM8(0x80F095u + r->x);
    RAM8(0x00F8u + 0xACC0u) = ROM8(0x80F094u + r->x);
    soe_set_a8(r, ROM8(0x80F093u + r->x));
    RAM8(0x00FCu + 0xACC0u) = SOE_A8(r);
    r->db = caller_db;
    r->y = 0xACC0u;
    soe_nz8(r, caller_db);
    soe_carry(r, (before & 0x8000u) != 0);
}
