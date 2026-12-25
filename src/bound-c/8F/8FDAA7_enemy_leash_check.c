/*
 * $8F:DAA7 enemy_leash_check, RTS, 16-bit A, 16-bit X and Y.
 * Leash — an enemy that strays too far from its spawn point walks back.
 *
 * The roam limit of an enemy. Entity `+$40` holds a distance in pixels, measured as |dx| + |dy| from the place it
 * spawned (`+$26`, `+$28`). Once the enemy is that far away, it gives up and walks back. While it walks back the limit
 * is halved, so it really returns before it can chase again. 0 means no leash.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void spawn_eval_tile_plane_elevation_bind(soe_regs r);   /* $8F:A933 */
void waypoint_set_target_coordinates_bind(soe_regs r);   /* $8F:A7AA */
void entity_set_flag_0800_target_lock_bind(soe_regs r);   /* $8F:9C15 */

SOE_ENTRY_DB(enemy_leash_check, 0x8F9877, 0x8FA7AA, 0x8F9C15, 0x90824B)

SOE_BIND(enemy_leash_check, 0x8FDAA7, RTS)
{
    uint16_t pulled;

    SOE_AT(0xDAA7);
    r->a = ABSI16(r, 0x0040u, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xDB0B);
        return;
    }
    SOE_AT(0xDAAC);
    r->x = ABSI16(r, 0x0078u, r->y);
    if (r->x == 6u) {
        SOE_AT(0xDAB4);
        r->a = r->a >> 1;
    }
    SOE_AT(0xDAB5);
    DP16(r, 0x14u) = r->a;
    r->a = (uint16_t)(ABSI16(r, 0x001Au, r->y) - ABSI16(r, 0x0026u, r->y));
    if ((int16_t)r->a < 0) {
        SOE_AT(0xDAC0);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xDAC4);
    DP16(r, 0x12u) = r->a;
    r->a = (uint16_t)(ABSI16(r, 0x001Cu, r->y) - ABSI16(r, 0x0028u, r->y));
    if ((int16_t)r->a < 0) {
        SOE_AT(0xDACF);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xDAD3);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x12u));
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if ((int16_t)(r->a - DP16(r, 0x14u)) < 0) {
        SOE_AT(0xDB0B);
        return;
    }
    SOE_AT(0xDADA);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0400u);
    if ((r->a & 0x0400u) == 0) {
        SOE_AT(0xDAE2);
        multipart_child_get_or_create_primary_bind(soe_pass(r));
        if (r->p & SOE_N) {
            SOE_AT(0xDB0B);
            return;
        }
        SOE_AT(0xDAE8);
        DP16(r, 0x46u) = ABSI16(r, 0x0026u, r->y);
        r->a = ABSI16(r, 0x0028u, r->y);
        DP16(r, 0x48u) = r->a;
        soe_nz16(r, r->a);
        spawn_eval_tile_plane_elevation_bind(soe_pass(r));
        waypoint_set_target_coordinates_bind(soe_pass(r));
        r->y = DP16(r, 0x4Cu);
    }
    SOE_AT(0xDAFC);
    pulled = soe_pull16(0x8FDAFCu);
    ABSI16(r, 0x0078u, r->y) = 6u;
    r->a = 6u;
    soe_nz16(r, r->a);
    entity_set_flag_0800_target_lock_bind(soe_pass(r));
    soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
}
