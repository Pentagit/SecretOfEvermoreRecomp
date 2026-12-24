/*
 * $8C:9BDD map_tilemap_decompress_markov_node_recursive, RTS, 16-bit A, 16-bit X and Y.
 * Markov tree 2D map decompression recursive node decoder.
 *
 * Recursive node decoder for Evermore 2D Markov grid compressed map tilemaps. Unpacks variable-length bitstream tokens,
 * recurses through tree branches, and outputs uncompressed tile attributes into the bank $7F work buffer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void font_shift_left_6_bind(soe_regs r);   /* $8C:9D4C */
void font_shift_left_5_bind(soe_regs r);   /* $8C:9D46 */
void font_shift_left_4_bind(soe_regs r);   /* $8C:9D41 */

SOE_BIND(map_tilemap_decompress_markov_node_recursive, 0x8C9BDD, RTS)
{
    bool kept;
    bool kept_2;
    bool kept_3;
    bool kept_4;
    bool kept_5;

    SOE_AT(0x9BDD);
    r->a = DP16(r, 0x0Au);
    if (r->a < 8u) {
        goto at_9BEB;
    }
    SOE_AT(0x9BE4);
    r->a &= 7u;
    DP16(r, 0x0Au) = r->a;
    DP16(r, 0x36u)++;
at_9BEB:
    SOE_AT(0x9BEB);
    r->x = (uint16_t)(r->a << 1);
    SOE_LOAD(0x9BEC, r->x);
    kept = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(LONG16(SOE_DPPTR(r, 0x36u)) << 8 | LONG16(SOE_DPPTR(r, 0x36u)) >> 8);
    soe_nz8(r, (uint8_t)(LONG16(SOE_DPPTR(r, 0x36u)) >> 8));
    soe_carry(r, kept);
    switch (r->x) {
    case 0u: goto at_9D37;
    case 2u: goto at_9D38;
    case 4u: goto at_9D3A;
    case 6u: goto at_9D3D;
    case 8u: goto at_9D41;
    case 0x000Au: goto at_9D46;
    case 0x000Cu: goto at_9D4C;
    case 0x000Eu: goto at_9D53;
    default: break;
    }
    soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0x9D5Bu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9D53:
    SOE_AT(0x9D53);
    kept_2 = ((r->a << 6) & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 7);
    soe_nz16(r, r->a);
    soe_carry(r, kept_2);
    return;
at_9D4C:
    SOE_AT(0x9D4C);
    font_shift_left_6_bind(soe_pass(r));
    return;
at_9D46:
    SOE_AT(0x9D46);
    font_shift_left_5_bind(soe_pass(r));
    return;
at_9D41:
    SOE_AT(0x9D41);
    font_shift_left_4_bind(soe_pass(r));
    return;
at_9D3D:
    SOE_AT(0x9D3D);
    kept_3 = ((r->a << 2) & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 3);
    soe_nz16(r, r->a);
    soe_carry(r, kept_3);
    return;
at_9D3A:
    SOE_AT(0x9D3A);
    kept_4 = ((r->a << 1) & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 2);
    soe_nz16(r, r->a);
    soe_carry(r, kept_4);
    return;
at_9D38:
    SOE_AT(0x9D38);
    kept_5 = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    soe_nz16(r, r->a);
    soe_carry(r, kept_5);
    return;
at_9D37:
    SOE_AT(0x9D37);
}
