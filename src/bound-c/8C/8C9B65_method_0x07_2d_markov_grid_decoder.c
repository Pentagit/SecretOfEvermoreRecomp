/*
 * $8C:9B65 method_0x07_2d_markov_grid_decoder, RTL, 16-bit A, 16-bit X and Y.
 * Method `0x07`: 2D Markov grid decoder.
 *
 * Method `0x07`: 2D Markov grid decoder.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(method_0x07_2d_markov_grid_decoder)

SOE_BIND(method_0x07_2d_markov_grid_decoder, 0x8C9B65, RTL)
{
    uint8_t caller_db;
    uint8_t caller_db_2;
    uint16_t saved_y;
    bool kept;
    bool kept_2;
    bool kept_3;

    SOE_AT(0x9B65);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x36u), 3u);
    DP16(r, 0x36u) = r->a;
    r->a = ABS16(r, ROOM_COMPRESSED_DATA_SIZE_ADDR);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x06u) = r->a;
    caller_db = r->db;
    r->y = ABS16(r, ROOM_METATILE_COUNT_BYTES_ADDR) >> 3;
    r->db = 0x7Fu;
    r->a = DP16(r, 0x06u);
    r->x = r->a;
    SOE_LOAD(0x9B85, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, false);
at_9B87:
    SOE_AT_LOOP(0x9B87, r);
    RAM16(ROOM_METATILE_GRID_ADDR + r->x) = r->a;
    RAM16(0x10002u + r->x) = r->a;
    RAM16(0x10004u + r->x) = r->a;
    RAM16(0x10006u + r->x) = r->a;
    r->a = soe_adc16(r, r->a, 8u);
    r->x = r->a;
    SOE_LOAD(0x9B96, r->x);
    r->y--;
    soe_nz16(r, r->y);
    if ((int16_t)r->y >= 0) {
        goto at_9B87;
    }
    SOE_AT(0x9B9A);
    r->db = caller_db;
    r->a = ABS16(r, ROOM_METATILE_LAYER_BIT_DEPTH_ADDR);
    DP16(r, 0x0Eu) = r->a;
    soe_carry(r, ((r->a << 2) & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(r->a << 3), DP16(r, 0x06u));
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x10u) = 1u;
    DP16(r, 0x14u) = 0u;
    r->a = ABS16(r, ROOM_METATILE_LAYER_BIT_DEPTH_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_9BBA;
    }
at_9BB3:
    SOE_AT_LOOP(0x9BB3, r);
    DP16(r, 0x10u) = (uint16_t)(DP16(r, 0x10u) << 1);
    DP16(r, 0x14u)++;
    kept = (r->a & 1u) != 0;
    r->a = r->a >> 1;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    if (r->a != 0) {
        goto at_9BB3;
    }
at_9BBA:
    SOE_AT(0x9BBA);
    DP16(r, 0x0Au) = 0u;
    r->a = ABS16(r, ROOM_TILE_WIDTH_ADDR);
    DP16(r, 0x2Eu) = r->a;
    caller_db_2 = r->db;
    r->db = 0x7Fu;
    r->y = 0u;
    soe_nz8(r, 0x7Fu);
at_9BCA:
    SOE_AT_LOOP(0x9BCA, r);
    soe_cmp16(r, r->y, DP16(r, 0x06u));
    if (r->y == DP16(r, 0x06u)) {
        goto at_9BDB;
    }
    SOE_AT(0x9BCE);
    soe_call_rts(0x8C9BDDu, r);   /* map_tilemap_decompress_markov_node_recursive */
    kept_2 = ((((r->a << 8 | r->a >> 8) & 0x00F8u) >> 1) & 1u) != 0;
    r->a = ((r->a << 8 | r->a >> 8) & 0x00F8u) >> 2;
    r->x = r->a;
    SOE_LOAD(0x9BD7, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept_2);
    switch (r->x) {
    case 0u: case 2u: case 4u: case 6u: goto at_9C62;
    case 8u: goto at_9C75;
    case 0x000Au: goto at_9C88;
    case 0x000Cu: case 0x000Eu: goto at_9C30;
    case 0x0010u: case 0x0012u: case 0x0014u: case 0x0016u: case 0x0018u: case 0x001Au: case 0x001Cu: case 0x001Eu: goto at_9C9B;
    case 0x0020u: case 0x0022u: case 0x0024u: case 0x0026u: case 0x0028u: case 0x002Au: case 0x002Cu: case 0x002Eu:
    case 0x0030u: case 0x0032u: case 0x0034u: case 0x0036u: case 0x0038u: case 0x003Au: case 0x003Cu: case 0x003Eu: goto at_9C55;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9CF7u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9C55:
    SOE_AT(0x9C55);
    DP16(r, 0x0Au)++;
    r->x = DP16(r, 0x26u);
    SOE_LOAD(0x9C57, r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    RAM16(ROOM_METATILE_GRID_ADDR + r->y) = r->a;
    goto at_9BF3;
at_9C9B:
    SOE_AT(0x9C9B);
    DP16(r, 0x0Au)++;
    DP16(r, 0x0Au)++;
    saved_y = r->y;
    SOE_PUSH(0x9C9F, saved_y);
    soe_nz16(r, DP16(r, 0x0Au));
    soe_call_rts(0x8C9BDDu, r);   /* map_tilemap_decompress_markov_node_recursive */
    r->y = r->a & 0xFF00u;
    r->a = DP16(r, 0x14u);
    if (r->a >= 9u) {
        goto at_9CC0;
    }
    SOE_AT(0x9CAE);
    DP16(r, 0x0Au) = (uint16_t)(r->a + DP16(r, 0x0Au));
    soe_carry(r, true);
    r->a = soe_sbc16(r, 8u, DP16(r, 0x14u));
    r->x = (uint16_t)(r->a << 1);
    SOE_LOAD(0x9CBA, r->x);
    kept_3 = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->y << 8 | r->y >> 8);
    soe_nz8(r, (uint8_t)(r->y >> 8));
    soe_carry(r, kept_3);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9D9Fu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9CC0:
    SOE_AT(0x9CC0);
    DP16(r, 0x28u) = r->y;
    soe_carry(r, false);
    r->a = soe_adc16(r, 8u, DP16(r, 0x0Au));
    DP16(r, 0x0Au) = r->a;
    soe_call_rts(0x8C9BDDu, r);   /* map_tilemap_decompress_markov_node_recursive */
    r->x = (uint16_t)((0x0010u - DP16(r, 0x14u)) << 1);
    SOE_LOAD(0x9CDB, r->x);
    soe_carry(r, false);
    r->y = (uint16_t)(((r->a & 0xFF00u) << 8 | (r->a & 0xFF00u) >> 8) | DP16(r, 0x28u));
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x14u) - 8u), DP16(r, 0x0Au));
    DP16(r, 0x0Au) = r->a;
    r->a = r->y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9D9Fu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9C30:
    SOE_AT(0x9C30);
    DP16(r, 0x0Au) += 4u;
    r->a = DP16(r, 0x0Cu);
    RAM16(ROOM_METATILE_GRID_ADDR + r->y) = r->a;
    DP16(r, 0x0Cu) = (uint16_t)(r->a + 8u);
    DP16(r, 0x0Eu)++;
    if ((DP16(r, 0x0Eu) & DP16(r, 0x10u)) == 0) {
        goto at_9C4F;
    }
    SOE_AT(0x9C4B);
    DP16(r, 0x10u) = (uint16_t)(DP16(r, 0x10u) << 1);
    DP16(r, 0x14u)++;
at_9C4F:
    SOE_AT(0x9C4F);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->y);
    goto at_9BF3;
at_9C88:
    SOE_AT(0x9C88);
    DP16(r, 0x0Au) += 5u;
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0x9C90, r->x);
    r->a = RAM16(0x10006u + r->x);
    RAM16(ROOM_METATILE_GRID_ADDR + r->y) = r->a;
    goto at_9BF3;
at_9C75:
    SOE_AT(0x9C75);
    DP16(r, 0x0Au) += 5u;
    r->x = DP16(r, 0x26u);
    SOE_LOAD(0x9C7D, r->x);
    r->a = RAM16(0x10004u + r->x);
    RAM16(ROOM_METATILE_GRID_ADDR + r->y) = r->a;
    goto at_9BF3;
at_9C62:
    SOE_AT(0x9C62);
    DP16(r, 0x0Au) += 3u;
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0x9C6A, r->x);
    r->a = RAM16(0x10002u + r->x);
    RAM16(ROOM_METATILE_GRID_ADDR + r->y) = r->a;
at_9BF3:
    SOE_AT(0x9BF3);
    if (r->y < DP16(r, 0x2Eu)) {
        goto at_9C0A;
    }
    SOE_AT(0x9BF7);
    r->x = DP16(r, 0x26u);
    SOE_LOAD(0x9BF7, r->x);
    if (r->a == RAM16(0x10004u + r->x)) {
        goto at_9C07;
    }
    SOE_AT(0x9BFE);
    RAM16(0x10004u + r->x) = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->y);
at_9C07:
    SOE_AT(0x9C07);
    RAM16(ROOM_METATILE_GRID_ADDR + r->x) = r->a;
at_9C0A:
    SOE_AT(0x9C0A);
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0x9C0A, r->x);
    if (r->a == RAM16(0x10006u + r->x)) {
        goto at_9C1A;
    }
    SOE_AT(0x9C11);
    RAM16(0x10006u + r->x) = RAM16(0x10002u + r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->y);
at_9C1A:
    SOE_AT(0x9C1A);
    RAM16(0x10002u + r->x) = r->a;
    DP16(r, 0x12u) = r->a;
    r->y += 2u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->y, DP16(r, 0x2Eu));
    if (r->p & SOE_N) {
        goto at_9BCA;
    }
    SOE_AT(0x9C27);
    r->x = r->a;
    SOE_LOAD(0x9C27, r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    DP16(r, 0x26u) = r->a;
    soe_nz16(r, r->a);
    goto at_9BCA;
at_9BDB:
    SOE_AT(0x9BDB);
    r->db = caller_db_2;
    soe_nz8(r, caller_db_2);
}
