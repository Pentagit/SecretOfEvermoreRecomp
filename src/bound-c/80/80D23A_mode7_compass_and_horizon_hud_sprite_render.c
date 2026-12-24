/*
 * $80:D23A mode7_compass_and_horizon_hud_sprite_render, RTS, 16-bit A, 16-bit X and Y.
 * Updates Y coordinates of the 64 tilted horizon seam sprites ($7E:ACBF..$7E:ADDD) from pitch $14B8 and roll table
 * $80:F293.
 *
 * Computes the vertical (`Y`) screen coordinates for the 64 16×16 priority-3 horizon seam sprites (4 rows × 16 columns
 * in Low OAM slots `56..119`, `$7E:ACBE..$7E:ADDD`) that mask the horizontal scanline switch from PPU Mode 2 (`$12`,
 * sky) to PPU Mode 7 (`$07`, ground) at `Y = 61 + $7E:14B8`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(mode7_compass_and_horizon_hud_sprite_render)

SOE_BIND(mode7_compass_and_horizon_hud_sprite_render, 0x80D23A, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD23A);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x06u) = 0xACBFu;
    DP16(r, 0x02u) = (uint16_t)(RAM16(MODE7_CAMERA_PITCH_ALTITUDE_ADDR) + 0x001Du);
    r->x = (uint16_t)(RAM16(MODE7_AIRCRAFT_YAW_HEADING_ADDR) << 5);
    SOE_LOAD(0xD258, r->x);
    r->y = DP16(r, 0x06u);
    RAM8(r->y) = (uint8_t)(ROM8(0x80F2B1u + r->x) + DP8(r, 0x02u));
    RAM8(0x0004u + r->y) = (uint8_t)(ROM8(0x80F2AFu + r->x) + DP8(r, 0x02u));
    RAM8(0x0008u + r->y) = (uint8_t)(ROM8(0x80F2ADu + r->x) + DP8(r, 0x02u));
    RAM8(0x000Cu + r->y) = (uint8_t)(ROM8(0x80F2ABu + r->x) + DP8(r, 0x02u));
    RAM8(0x0010u + r->y) = (uint8_t)(ROM8(0x80F2A9u + r->x) + DP8(r, 0x02u));
    RAM8(0x0014u + r->y) = (uint8_t)(ROM8(0x80F2A7u + r->x) + DP8(r, 0x02u));
    RAM8(0x0018u + r->y) = (uint8_t)(ROM8(0x80F2A5u + r->x) + DP8(r, 0x02u));
    RAM8(0x001Cu + r->y) = (uint8_t)(ROM8(0x80F2A3u + r->x) + DP8(r, 0x02u));
    RAM8(0x0020u + r->y) = (uint8_t)(ROM8(0x80F2A1u + r->x) + DP8(r, 0x02u));
    RAM8(0x0024u + r->y) = (uint8_t)(ROM8(0x80F29Fu + r->x) + DP8(r, 0x02u));
    RAM8(0x0028u + r->y) = (uint8_t)(ROM8(0x80F29Du + r->x) + DP8(r, 0x02u));
    RAM8(0x002Cu + r->y) = (uint8_t)(ROM8(0x80F29Bu + r->x) + DP8(r, 0x02u));
    RAM8(0x0030u + r->y) = (uint8_t)(ROM8(0x80F299u + r->x) + DP8(r, 0x02u));
    RAM8(0x0034u + r->y) = (uint8_t)(ROM8(0x80F297u + r->x) + DP8(r, 0x02u));
    RAM8(0x0038u + r->y) = (uint8_t)(ROM8(0x80F295u + r->x) + DP8(r, 0x02u));
    RAM8(0x003Cu + r->y) = (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u));
    soe_set_a8(r, (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u)));
    DP16(r, 0x02u) = (uint16_t)(RAM16(MODE7_CAMERA_PITCH_ALTITUDE_ADDR) + 0x002Du);
    RAM8(0x0040u + r->y) = (uint8_t)(ROM8(0x80F2B1u + r->x) + DP8(r, 0x02u));
    RAM8(0x0044u + r->y) = (uint8_t)(ROM8(0x80F2AFu + r->x) + DP8(r, 0x02u));
    RAM8(0x0048u + r->y) = (uint8_t)(ROM8(0x80F2ADu + r->x) + DP8(r, 0x02u));
    RAM8(0x004Cu + r->y) = (uint8_t)(ROM8(0x80F2ABu + r->x) + DP8(r, 0x02u));
    RAM8(0x0050u + r->y) = (uint8_t)(ROM8(0x80F2A9u + r->x) + DP8(r, 0x02u));
    RAM8(0x0054u + r->y) = (uint8_t)(ROM8(0x80F2A7u + r->x) + DP8(r, 0x02u));
    RAM8(0x0058u + r->y) = (uint8_t)(ROM8(0x80F2A5u + r->x) + DP8(r, 0x02u));
    RAM8(0x005Cu + r->y) = (uint8_t)(ROM8(0x80F2A3u + r->x) + DP8(r, 0x02u));
    RAM8(0x0060u + r->y) = (uint8_t)(ROM8(0x80F2A1u + r->x) + DP8(r, 0x02u));
    RAM8(0x0064u + r->y) = (uint8_t)(ROM8(0x80F29Fu + r->x) + DP8(r, 0x02u));
    RAM8(0x0068u + r->y) = (uint8_t)(ROM8(0x80F29Du + r->x) + DP8(r, 0x02u));
    RAM8(0x006Cu + r->y) = (uint8_t)(ROM8(0x80F29Bu + r->x) + DP8(r, 0x02u));
    RAM8(0x0070u + r->y) = (uint8_t)(ROM8(0x80F299u + r->x) + DP8(r, 0x02u));
    RAM8(0x0074u + r->y) = (uint8_t)(ROM8(0x80F297u + r->x) + DP8(r, 0x02u));
    RAM8(0x0078u + r->y) = (uint8_t)(ROM8(0x80F295u + r->x) + DP8(r, 0x02u));
    RAM8(0x007Cu + r->y) = (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u));
    soe_set_a8(r, (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u)));
    DP16(r, 0x02u) = (uint16_t)(RAM16(MODE7_CAMERA_PITCH_ALTITUDE_ADDR) + 0x003Du);
    RAM8(0x0080u + r->y) = (uint8_t)(ROM8(0x80F2B1u + r->x) + DP8(r, 0x02u));
    RAM8(0x0084u + r->y) = (uint8_t)(ROM8(0x80F2AFu + r->x) + DP8(r, 0x02u));
    RAM8(0x0088u + r->y) = (uint8_t)(ROM8(0x80F2ADu + r->x) + DP8(r, 0x02u));
    RAM8(0x008Cu + r->y) = (uint8_t)(ROM8(0x80F2ABu + r->x) + DP8(r, 0x02u));
    RAM8(0x0090u + r->y) = (uint8_t)(ROM8(0x80F2A9u + r->x) + DP8(r, 0x02u));
    RAM8(0x0094u + r->y) = (uint8_t)(ROM8(0x80F2A7u + r->x) + DP8(r, 0x02u));
    RAM8(0x0098u + r->y) = (uint8_t)(ROM8(0x80F2A5u + r->x) + DP8(r, 0x02u));
    RAM8(0x009Cu + r->y) = (uint8_t)(ROM8(0x80F2A3u + r->x) + DP8(r, 0x02u));
    RAM8(0x00A0u + r->y) = (uint8_t)(ROM8(0x80F2A1u + r->x) + DP8(r, 0x02u));
    RAM8(0x00A4u + r->y) = (uint8_t)(ROM8(0x80F29Fu + r->x) + DP8(r, 0x02u));
    RAM8(0x00A8u + r->y) = (uint8_t)(ROM8(0x80F29Du + r->x) + DP8(r, 0x02u));
    RAM8(0x00ACu + r->y) = (uint8_t)(ROM8(0x80F29Bu + r->x) + DP8(r, 0x02u));
    RAM8(0x00B0u + r->y) = (uint8_t)(ROM8(0x80F299u + r->x) + DP8(r, 0x02u));
    RAM8(0x00B4u + r->y) = (uint8_t)(ROM8(0x80F297u + r->x) + DP8(r, 0x02u));
    RAM8(0x00B8u + r->y) = (uint8_t)(ROM8(0x80F295u + r->x) + DP8(r, 0x02u));
    RAM8(0x00BCu + r->y) = (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u));
    soe_set_a8(r, (uint8_t)(ROM8(0x80F293u + r->x) + DP8(r, 0x02u)));
    r->a = (uint16_t)(RAM16(MODE7_CAMERA_PITCH_ALTITUDE_ADDR) + 0x004Du);
    DP16(r, 0x02u) = r->a;
    RAM8(0x00C0u + r->y) = (uint8_t)(ROM8(0x80F2B1u + r->x) + DP8(r, 0x02u));
    RAM8(0x00C4u + r->y) = (uint8_t)(ROM8(0x80F2AFu + r->x) + DP8(r, 0x02u));
    RAM8(0x00C8u + r->y) = (uint8_t)(ROM8(0x80F2ADu + r->x) + DP8(r, 0x02u));
    RAM8(0x00CCu + r->y) = (uint8_t)(ROM8(0x80F2ABu + r->x) + DP8(r, 0x02u));
    RAM8(0x00D0u + r->y) = (uint8_t)(ROM8(0x80F2A9u + r->x) + DP8(r, 0x02u));
    RAM8(0x00D4u + r->y) = (uint8_t)(ROM8(0x80F2A7u + r->x) + DP8(r, 0x02u));
    RAM8(0x00D8u + r->y) = (uint8_t)(ROM8(0x80F2A5u + r->x) + DP8(r, 0x02u));
    RAM8(0x00DCu + r->y) = (uint8_t)(ROM8(0x80F2A3u + r->x) + DP8(r, 0x02u));
    RAM8(0x00E0u + r->y) = (uint8_t)(ROM8(0x80F2A1u + r->x) + DP8(r, 0x02u));
    RAM8(0x00E4u + r->y) = (uint8_t)(ROM8(0x80F29Fu + r->x) + DP8(r, 0x02u));
    RAM8(0x00E8u + r->y) = (uint8_t)(ROM8(0x80F29Du + r->x) + DP8(r, 0x02u));
    RAM8(0x00ECu + r->y) = (uint8_t)(ROM8(0x80F29Bu + r->x) + DP8(r, 0x02u));
    RAM8(0x00F0u + r->y) = (uint8_t)(ROM8(0x80F299u + r->x) + DP8(r, 0x02u));
    RAM8(0x00F4u + r->y) = (uint8_t)(ROM8(0x80F297u + r->x) + DP8(r, 0x02u));
    RAM8(0x00F8u + r->y) = (uint8_t)(ROM8(0x80F295u + r->x) + DP8(r, 0x02u));
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, ROM8(0x80F293u + r->x), DP8(r, 0x02u)));
    RAM8(0x00FCu + r->y) = SOE_A8(r);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
