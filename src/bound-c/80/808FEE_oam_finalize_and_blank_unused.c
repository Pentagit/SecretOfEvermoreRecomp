/*
 * $80:8FEE oam_finalize_and_blank_unused (knowledge/routines/oam_finalize_and_blank_unused.md), RTL, 16-bit A, X, Y.
 *
 * Finalizes OAM buffers for the current frame:
 * 1. Pushes DB, sets DB = $7E.
 * 2. Compares active OAM cursor DP $D3 with previous frame high-water mark at $1438.
 * 3. If $D3 < $1438, loops backwards filling unused OAM slots in $ABDE.. with $E0E0 (offscreen Y = 224).
 * 4. Updates $1438 with the new high-water mark.
 * 5. Clears dynamic tile DMA queues: $15D6 + $CB = 0, $163C + $CD = 0.
 * 6. Resets OAM state: DP $D3 = 0, DP $D5 = $01FF, DP $D7 = $40.
 * 7. Sets OAM frame-ready latch DP $D9 = 1 for NMI transfer.
 * 8. Restores entry DB.
 * Leaves A = 1, X = $40, N Z from restored DB.
 */

#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(oam_finalize_and_blank_unused)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(oam_finalize_and_blank_unused, 0x808FEE, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x8FEE);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = DP16(r, 0xD3u);
    soe_cmp16(r, r->x, RAM16(OAM_HIGH_WATER_MARK_ADDR));
    if (r->x < RAM16(OAM_HIGH_WATER_MARK_ADDR)) {
        SOE_AT(0x8FFB);
        r->a = 0xE0E0u;
        r->x = RAM16(OAM_HIGH_WATER_MARK_ADDR);
        soe_nz16(r, r->a);
        do {
            SOE_AT_LOOP(0x9001, r);
            r->x -= 2u;
            RAM16(LOW_OAM_TABLE_BUF_ADDR + r->x) = r->a;
            r->x -= 2u;
            RAM16(LOW_OAM_TABLE_BUF_ADDR + r->x) = r->a;
            soe_cmp16(r, r->x, DP16(r, 0xD3u));
        } while (r->x != DP16(r, 0xD3u));
    }
    SOE_AT(0x900F);
    RAM16(OAM_HIGH_WATER_MARK_ADDR) = r->x;
    r->p |= SOE_X;
    r->x = DP8(r, 0xCBu);
    SOE_LOAD(0x9014, r->x);
    RAM16(BG_TILEMAP_DMA_DEST_ADDR + r->x) = 0u;
    r->x = DP8(r, 0xCDu);
    SOE_LOAD(0x9019, r->x);
    RAM16(VRAM_TILE_DMA_QUEUE_ADDR + r->x) = 0u;
    DP16(r, 0xD3u) = 0u;
    DP16(r, 0xD5u) = 0x01FFu;
    DP8(r, 0xD7u) = 0x40u;
    r->p &= (uint8_t)~SOE_X;
    DP16(r, 0xD9u) = 1u;
    r->db = caller_db;
    r->a = 1u;
    r->x = 0x40u;
    r->y &= 0x00FFu;
    soe_nz8(r, caller_db);
}
