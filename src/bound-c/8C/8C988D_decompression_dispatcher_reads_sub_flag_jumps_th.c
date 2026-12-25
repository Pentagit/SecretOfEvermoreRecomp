/*
 * $8C:988D decompression_dispatcher_reads_sub_flag_jumps_th, RTL, 16-bit A, 16-bit X and Y.
 * Master asset decompression dispatcher and method table router.
 *
 * Master streaming asset decompression router: inspects the stream's leading method byte (`sub_flag`) and dispatches via
 * jump table `$8C:98A1` to the appropriate decompression algorithm (Raw copy, RLE, Huffman, LZSS, or 2D Markov). Full
 * disassembly and clean C reconstruction: `docs/disassembly/engine-core/lzss-decompression.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(decompression_dispatcher_reads_sub_flag_jumps_th, 0x8C98C9)

SOE_BIND(decompression_dispatcher_reads_sub_flag_jumps_th, 0x8C988D, RTL)
{
    uint16_t before;
    uint8_t caller_db;
    uint8_t caller_db_2;
    bool kept;
    bool kept_2;

    SOE_AT(0x988D);
    r->a = LONG16(SOE_DPPTR(r, 0x36u) + 0u) & 0x00FFu;
    before = r->a;
    r->x = (uint16_t)(before << 1);
    SOE_LOAD(0x9897, r->x);
    r->a = LONG16(SOE_DPPTR(r, 0x36u) + 1u);
    DP16(r, 0x34u) = r->a;
    r->y = 3u;
    soe_nz16(r, r->y);
    soe_carry(r, (before & 0x8000u) != 0);
    switch (r->x) {
    case 0u: goto at_98B1;
    case 6u: goto at_98C9;
    case 0x000Eu: goto at_9B65;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x98A1u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9B65:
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
    soe_cmp16(r, 0u, DP16(r, 0x06u));
    if (0u == DP16(r, 0x06u)) {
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
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9CF7u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9BDB:
    SOE_AT(0x9BDB);
    r->db = caller_db_2;
    soe_nz8(r, caller_db_2);
    return;
at_98C9:
    SOE_AT(0x98C9);
    soe_call_rtl(0x8C98C9u, r);   /* method_0x03_lzss_window */
    return;
at_98B1:
    SOE_AT(0x98B1);
    soe_carry(r, false);
    r->x = (uint16_t)(r->a + 1u) >> 1;
    r->a = soe_adc16(r, r->y, DP16(r, 0x36u));
    DP16(r, 0x36u) = r->a;
    r->y = 0u;
    soe_nz16(r, r->y);
at_98BD:
    SOE_AT_LOOP(0x98BD, r);
    r->a = LONG16(SOE_DPPTR(r, 0x36u) + r->y);
    LONG16(SOE_DPPTR(r, 0x3Au) + r->y) = r->a;
    r->x--;
    r->y += 2u;
    soe_nz16(r, r->x);
    if (r->x != 0) {
        goto at_98BD;
    }
    SOE_AT(0x98C6);
}
