/*
 * $8F:8A72 combat_melee_weapon_attack_resolve_damage, RTL, 16-bit A, 16-bit X and Y.
 * Resolves physical melee weapon strikes, computing damage, stamina scaling, target flinch recoil, and impact au.
 *
 * Low confidence — Resolves physical melee weapon strikes, computing damage, stamina scaling, target flinch recoil, and
 * impact audio.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void format_16bit_integer_to_decimal_digits_bind(soe_regs r);   /* $80:870C */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(combat_melee_weapon_attack_resolve_damage)

SOE_BIND(combat_melee_weapon_attack_resolve_damage, 0x8F8A72, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t io_value;
    uint16_t saved_x;

    SOE_AT(0x8A72);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x4Cu) = r->y;
    if (r->y == 0x4E89u) {
        SOE_AT(0x8A7F);
        r->a = DP16(r, 0x70u);
        if (r->a != RAM16(0x002Au + r->y)) {
            SOE_AT(0x8A86);
            r->a = RAM16(0x002Au + r->y);
            DP16(r, 0x1Au) = r->a;
            soe_cmp16(r, r->a, 0x0032u);
            if (r->a != 0x0032u) {
                SOE_AT(0x8A90);
                if (r->p & SOE_C) {
                    goto at_8AE4;
                }
            }
            SOE_AT(0x8A92);
            r->x = RAM16(0x0060u + r->y);
            r->a = RAM16(0x000Fu + r->x) >> 2;
            soe_cmp16(r, r->a, DP16(r, 0x1Au));
            if (r->a != DP16(r, 0x1Au)) {
                SOE_AT(0x8A9E);
                if (!(r->p & SOE_C)) {
                    goto at_8AE4;
                }
            }
            SOE_AT(0x8AA0);
            r->a = (uint16_t)(DP16(r, 0x6Eu) + 1u);
            DP16(r, 0x6Eu) = r->a;
            soe_cmp16(r, r->a & 0x00FFu, 0x0012u);
            if ((r->a & 0x00FFu) >= 0x0012u) {
                SOE_AT(0x8AAD);
                r->db = 0x8Fu;
                saved_y = r->y;
                SOE_PUSH(0x8AB0, saved_y);
                r->a = 0x0030u;
                r->y = 0u;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                r->a = 4u;
                r->y = ROM16(0x8C8422u);
                soe_nz16(r, r->a);
                soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                soe_carry(r, false);
                r->a = soe_adc16(r, DP16(r, 0x6Eu), 0x0100u);
                r->a &= 0x0F00u;
                DP16(r, 0x6Eu) = r->a;
                r->y = saved_y;
                if (r->a != 0x0500u) {
                    SOE_AT(0x8AE3);
                    r->db = 0x7Eu;
                } else {
                    SOE_AT(0x8AD8);
                    r->db = 0x7Eu;
                    DP16(r, 0x70u) = RAM16(0x002Au + r->y);
                    DP16(r, 0x6Eu) = r->d;
                }
            }
        }
    }
at_8AE4:
    SOE_AT(0x8AE4);
    r->x = RAM16(0x008Eu + r->y);
    r->x = RAM16(0x0004u + r->x);
    RAM16(r->x) = 0x2BE9u;
    RAM16(0x0004u + r->x) = 0x2BE9u;
    RAM16(0x0006u + r->x) = 0x2BE9u;
    RAM16(0x0008u + r->x) = 0x2BE9u;
    RAM16(0x000Eu + r->x) = 0x2BE9u;
    RAM16(0x0002u + r->x) = 0x2BF6u;
    RAM16(0x000Cu + r->x) = 0x2BF7u;
    r->a = RAM16(0x002Eu + r->y);
    soe_cmp16(r, r->a, 0x0400u);
    if (r->a == 0x0400u) {
        SOE_AT(0x8B2A);
        if (r->y != 0x4E89u) {
            SOE_AT(0x8B3F);
            r->a = (uint16_t)(RAM16(DOG_STAMINA_FLASH_TIMER_ADDR) - 1u);
            if ((int16_t)r->a < 0) {
                goto at_8B4F;
            }
            SOE_AT(0x8B45);
            RAM16(DOG_STAMINA_FLASH_TIMER_ADDR) = r->a;
            soe_cmp16(r, r->a, 0x000Eu);
            if (r->a != 0x000Eu) {
                SOE_AT(0x8B4D);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                return;
            }
        } else {
            SOE_AT(0x8B2F);
            r->a = (uint16_t)(RAM16(BOY_STAMINA_FLASH_TIMER_ADDR) - 1u);
            if ((int16_t)r->a < 0) {
                goto at_8B4F;
            }
            SOE_AT(0x8B35);
            RAM16(BOY_STAMINA_FLASH_TIMER_ADDR) = r->a;
            soe_cmp16(r, r->a, 0x000Eu);
            if (r->a != 0x000Eu) {
                SOE_AT(0x8B3D);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                return;
            }
        }
        SOE_AT(0x8B6E);
        r->a = 0x0064u;
        goto at_8B71;
    at_8B4F:
        SOE_AT(0x8B4F);
        RAM16(r->x) = 0x2BFFu;
        RAM16(0x0002u + r->x) = 0x2BFFu;
        RAM16(0x0004u + r->x) = 0x2BFFu;
        RAM16(0x0006u + r->x) = 0x2BFFu;
        RAM16(0x0008u + r->x) = 0x2BFFu;
        RAM16(0x000Au + r->x) = 0x2BFFu;
        RAM16(0x000Cu + r->x) = 0x2BFFu;
        RAM16(0x000Eu + r->x) = 0x2BFFu;
        r->y = r->x;
        goto at_8BC5;
    }
    SOE_AT(0x8B11);
    if (r->p & SOE_N) {
        SOE_AT(0x8B16);
        soe_io_write16(WRMPYA, (r->a >> 2) | 0x6400u);
        io_value = soe_io_read16(RDMPYL);
        r->a = (uint16_t)((0xFF00u & io_value) << 8 | (0xFF00u & io_value) >> 8);
    } else {
        SOE_AT(0x8B13);
        SOE_AT(0x8BEE);
        DP16(r, 0x4Cu) = r->y;
        soe_cmp16(r, r->a, 0x0800u);
        if ((int16_t)(r->a - 0x0800u) >= 0) {
            SOE_AT(0x8BF8);
            if (r->p & SOE_Z) {
                SOE_AT(0x8BFD);
                r->x = RAM16(0x008Eu + r->y);
                soe_nz16(r, r->x);
                soe_call_rtl(0x8F8C00u, r);   /* entity_collision_mesh_init */
                return;
            }
            SOE_AT(0x8BFA);
            SOE_AT(0x8D7E);
            soe_cmp16(r, r->a, 0x0C00u);
            if ((int16_t)(r->a - 0x0C00u) >= 0) {
                SOE_AT(0x8D86);
                soe_call_rtl(0x8F8D86u, r);   /* enemy_archetype_animation_and_palette_setup */
                return;
            }
            SOE_AT(0x8D83);
            soe_call_rtl(0x8F8E08u, r);   /* enemy_spawn_archetype_unpack_and_bind_body */
            return;
        }
        SOE_AT(0x8BF5);
        soe_call_rtl(0x8F8C7Au, r);   /* BANK8F_PAD_8C7A */
        return;
    }
at_8B71:
    SOE_AT(0x8B71);
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a == 0) {
        SOE_AT(0x8B76);
        soe_cmp16(r, DP16(r, 0x4Cu), 0x4E89u);
        if (DP16(r, 0x4Cu) != 0x4E89u) {
            SOE_AT(0x8B85);
            RAM16(DOG_STAMINA_FLASH_TIMER_ADDR) = 0x000Fu;
            r->y = 0x000Fu;
            soe_nz16(r, r->y);
        } else {
            SOE_AT(0x8B7D);
            RAM16(BOY_STAMINA_FLASH_TIMER_ADDR) = 0x000Fu;
            r->y = 0x000Fu;
            soe_nz16(r, r->y);
        }
    }
    SOE_AT(0x8B8B);
    saved_x = r->x;
    SOE_PUSH(0x8B8B, saved_x);
    format_16bit_integer_to_decimal_digits_bind(soe_pass(r));
    r->x--;
    RAM16(0x000Au + saved_x) = (uint16_t)(((DP16(r, 0x02u + r->x) & 0x00FFu) + 0x03ECu) | 0x2800u);
    r->x--;
    r->y = saved_x;
    if ((int16_t)r->x >= 0) {
        SOE_AT(0x8BA4);
        RAM16(0x0008u + r->y) = (uint16_t)(((DP16(r, 0x02u + r->x) & 0x00FFu) + 0x03ECu) | 0x2800u);
        r->x--;
        if ((int16_t)r->x >= 0) {
            SOE_AT(0x8BB6);
            RAM16(0x0006u + r->y) = (uint16_t)(((DP16(r, 0x02u + r->x) & 0x00FFu) + 0x03ECu) | 0x2800u);
        }
    }
at_8BC5:
    SOE_AT(0x8BC5);
    DP16(r, 0x28u) = 0x007Eu;
    DP16(r, 0x26u) = r->y;
    r->a = DP16(r, 0x4Cu);
    if (r->a != 0x4E89u) {
        SOE_AT(0x8BDC);
        soe_carry(r, false);
        r->a = soe_adc16(r, RAM16(HUD_DOG_STATUS_WIDGET_ADDR), 0x0B41u);
    } else {
        SOE_AT(0x8BD3);
        soe_carry(r, false);
        r->a = soe_adc16(r, RAM16(HUD_BOY_STATUS_WIDGET_ADDR), 0x0B41u);
    }
    SOE_AT(0x8BE3);
    DP16(r, 0x2Eu) = r->a;
    r->x = 0x0010u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
