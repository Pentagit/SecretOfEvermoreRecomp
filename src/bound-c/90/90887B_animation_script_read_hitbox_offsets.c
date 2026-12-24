/*
 * $90:887B animation_script_read_hitbox_offsets, RTS, 8-bit A, 16-bit X and Y.
 * Read character/projectile collision hitbox bounding box offsets.
 *
 * Reads character/projectile collision hitbox bounding box offsets. Calls hitbox calculator `func_8FC905` (`$8F:C905`),
 * resolves horizontal offset `+$0B,X` with sign extension into `+$42,Y`, and vertical offset `+$0D,X` into `+$44,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(animation_script_read_hitbox_offsets, 0x8FC905)

SOE_BIND(animation_script_read_hitbox_offsets, 0x90887B, RTS)
{
    SOE_AT(0x887B);
    r->x = ABSI16(r, 0x0086u, r->y);
    soe_nz16(r, r->x);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x8FC905u, r);   /* entity_animation_sprite_direction_and_offset_init */
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0086u, r->y);
    r->a = ABSI16(r, 0x000Bu, r->x) | 0xFF00u;
    if ((r->a & 0x0080u) == 0) {
        SOE_AT(0x8894);
        r->a &= 0x00FFu;
    }
    SOE_AT(0x8897);
    ABSI16(r, 0x0042u, r->y) = r->a;
    r->a = ABSI16(r, 0x000Du, r->x) | 0xFF00u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x88A8);
        ABSI16(r, 0x0044u, r->y) = r->a;
        r->p |= SOE_M;
        return;
    }
    SOE_AT(0x88A5);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    SOE_AT(0x88A8);
    ABSI16(r, 0x0044u, r->y) = r->a;
    r->p |= SOE_M;
}
