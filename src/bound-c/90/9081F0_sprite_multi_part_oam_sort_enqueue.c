/*
 * $90:81F0 sprite_multi_part_oam_sort_enqueue, RTL, 16-bit A, 16-bit X and Y.
 * Inserts multi-part composite sprite sub-cels into the depth-sorted OAM rendering queue.
 *
 * Low confidence — Inserts multi-part composite sprite sub-cels into the depth-sorted OAM rendering queue.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(sprite_multi_part_oam_sort_enqueue, 0x8095F9)

SOE_BIND(sprite_multi_part_oam_sort_enqueue, 0x9081F0, RTL)
{
    uint16_t saved_x;

    SOE_AT(0x81F0);
    r->a = ABSI16(r, 0x0006u, r->x);
    if (r->a != 0) {
        SOE_AT(0x81F5);
        r->y = ABS16(r, SPRITE_FREE_LIST_HEAD_ADDR);
        ABSI16(r, 0x000Cu, r->y) = r->a;
        ABSI16(r, 0x000Du, r->y) = ABSI16(r, 0x0007u, r->x);
        ABSI16(r, 0x0006u, r->y) = DP16(r, 0x02u);
        ABSI16(r, 0x0008u, r->y) = DP16(r, 0x04u);
        ABSI16(r, 0x000Au, r->y) = DP16(r, 0x06u) | ABSI16(r, 0x000Cu, r->x);
        r->a = DP16(r, 0x08u);
        ABSI16(r, 0x0004u, r->y) = r->a;
        saved_x = r->x;
        SOE_PUSH(0x8218, saved_x);
        soe_nz16(r, r->a);
        soe_call_rtl(0x80960Au, r);   /* oam_depth_sorted_sprite_insert_node */
        r->x = saved_x;
    }
    SOE_AT(0x821E);
    r->a = ABSI16(r, 0x0009u, r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x824A);
        return;
    }
    SOE_AT(0x8223);
    r->y = ABS16(r, SPRITE_FREE_LIST_HEAD_ADDR);
    ABSI16(r, 0x000Cu, r->y) = r->a;
    ABSI16(r, 0x000Du, r->y) = ABSI16(r, 0x000Au, r->x);
    ABSI16(r, 0x0006u, r->y) = DP16(r, 0x02u);
    ABSI16(r, 0x0008u, r->y) = DP16(r, 0x04u);
    ABSI16(r, 0x000Au, r->y) = DP16(r, 0x06u) | ABSI16(r, 0x000Cu, r->x);
    r->a = DP16(r, 0x08u);
    ABSI16(r, 0x0004u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8095F9u, r);
}
