/*
 * $8C:89DF dialogue_window_render_speaker_name, RTS, 16-bit A, 16-bit X and Y.
 * Render dialogue speaker name string into dialogue window.
 *
 * Formats and draws the speaker's name header into dialogue sub-window `$034D`. Resolves character string pointers from
 * `$8E:0000` or fallback string `$8C:8A1C`, initializes window tilemap bounds via `$8C:AF2B`, and appends formatted
 * glyphs via `dialogue_format_and_append_line` (`$8C:9E03`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(dialogue_window_render_speaker_name, 0x8C89DF, RTS)
{
    uint8_t caller_db;

    SOE_AT(0x89DF);
    r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
    if ((r->a & 1u) == 0) {
        SOE_AT(0x89F3);
        r->y = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
        r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        SOE_LOAD(0x89F6, r->x);
        r->x = ABSI16(r, 0x0060u, r->x);
        SOE_LOAD(0x89FC, r->x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        r->a = LONG16(0x8E0001u + r->x);
        DP16(r, 0x23u) = r->a;
    } else {
        SOE_AT(0x89E7);
        DP16(r, 0x22u) = 0x8A1Cu;
        DP16(r, 0x24u) = 0x008Cu;
        r->a = 0x008Cu;
    }
    SOE_AT(0x8A09);
    caller_db = r->db;
    r->db = 0x80u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
