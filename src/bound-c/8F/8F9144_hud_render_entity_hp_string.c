/*
 * $8F:9144 hud_render_entity_hp_string, RTL, 16-bit A, 16-bit X and Y.
 * Format and stream entity HP "current / max" text string to HUD buffer.
 *
 * Renders the "current / max" health digits onto the player/target HUD status bar: 1. Verifies if Magic Barrier buff is
 * active in `$7E:2261`; if active, skips updating the standard health readout. 2. Converts numeric `entity->current_hp`
 * (`+$2A`) into decimal digits via `$80:870C`. 3. Emits digit tiles using base index `0x2BEC` followed by the division
 * slash `0x2BF8` (`'/'`). 4. Reads `max_hp` from character descriptor offset `+0x0F` (referenced via
 * `entity->anim_table_ptr` `+$60`) and formats its trailing digits.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void format_16bit_integer_to_decimal_digits_bind(soe_regs r);   /* $80:870C */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(hud_render_entity_hp_string)

SOE_BIND(hud_render_entity_hp_string, 0x8F9144, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t io_value;
    uint16_t saved_y;

    SOE_AT(0x9144);
    soe_cmp16(r, r->x, 0x4E89u);
    if (r->x != 0x4E89u) {
        SOE_AT(0x9153);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) != 0) {
            SOE_AT(0x915C);
            return;
        }
    } else {
        SOE_AT(0x9149);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 2u);
        if ((r->a & 2u) != 0) {
            SOE_AT(0x9152);
            return;
        }
    }
    SOE_AT(0x915D);
    caller_db = r->db;
    r->db = 0x80u;
    r->a = RAM16(HUD_DIRTY_UPDATE_FLAGS_ADDR);
    if ((r->a & 1u) != 0) {
        SOE_AT(0x916D);
        saved_x = r->x;
        SOE_PUSH(0x916D, saved_x);
        r->a = RAM16(0x008Eu + r->x);
        r->y = r->a;
        SOE_LOAD(0x9172, r->y);
        DP16(r, 0x0Eu) = r->a;
        soe_io_write16(WRMPYA, LONG16(0x800002u + r->y) | 0x2000u);
        io_value = soe_io_read16(RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, LONG16(0x800000u + r->y), io_value);
        DP16(r, 0x2Eu) = (uint16_t)(r->a + 0x0800u + (r->p & SOE_C) + 2u);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Eu), 0x0028u);
        DP16(r, 0x26u) = r->a;
        r->y = r->a;
        SOE_LOAD(0x9194, r->y);
        LONG16(0x800000u + r->y) = 0x2BE9u;
        LONG16(0x800002u + r->y) = 0x2BE9u;
        LONG16(0x80000Au + r->y) = 0x2BE9u;
        LONG16(0x80000Cu + r->y) = 0x2BE9u;
        r->a = RAM16(0x002Au + r->x);
        soe_nz16(r, r->a);
        format_16bit_integer_to_decimal_digits_bind(soe_pass(r));
        DP16(r, 0x14u) = r->x;
        soe_carry(r, true);
        r->a = soe_sbc16(r, DP16(r, 0x26u), DP16(r, 0x14u));
        r->a = (uint16_t)(r->a - DP16(r, 0x14u) - 1u + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 6u);
        r->y = r->a;
        SOE_LOAD(0x91B9, r->y);
        r->x = 0u;
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0x91BD, r);
            r->a = DP16(r, 0x02u + r->x) & 0x00FFu;
            if ((r->a & 0x0080u) != 0) {
                break;
            }
            SOE_AT(0x91C7);
            r->a = soe_adc16(r, r->a, 0x2BECu);
            LONG16(0x800000u + r->y) = r->a;
            r->x++;
            r->y += 2u;
            soe_nz16(r, r->x);
        }
        SOE_AT(0x91D2);
        LONG16(0x800000u + r->y) = 0x2BF8u;
        r->x = RAM16(0x0060u + saved_x);
        SOE_LOAD(0x91DF, r->x);
        r->y += 2u;
        saved_y = r->y;
        SOE_PUSH(0x91E4, saved_y);
        r->a = LONG16(0x8E000Fu + r->x);
        soe_nz16(r, r->a);
        format_16bit_integer_to_decimal_digits_bind(soe_pass(r));
        r->x = 0u;
        r->y = saved_y;
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0x91ED, r);
            r->a = DP16(r, 0x02u + r->x) & 0x00FFu;
            if ((r->a & 0x0080u) != 0) {
                break;
            }
            SOE_AT(0x91F7);
            r->a = soe_adc16(r, r->a, 0x2BECu);
            LONG16(0x800000u + r->y) = r->a;
            r->x++;
            r->y += 2u;
            soe_nz16(r, r->x);
        }
        SOE_AT(0x9202);
        DP16(r, 0x28u) = 0u;
        r->a = 0u;
        r->x = 0x000Eu;
        soe_nz16(r, r->x);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0x916B);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
