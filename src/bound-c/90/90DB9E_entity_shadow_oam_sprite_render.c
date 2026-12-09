/*
 * $90:DB9E entity_shadow_oam_sprite_render (knowledge/routines/entity_shadow_oam_sprite_render.md), RTL, 16-bit A, X, Y.
 *
 * The old name is wrong: this is the projectile pool's sprite pass. With DB = $7E (the caller's restored at the end),
 * for each of the 8 projectile records ($2C bytes from $6387 to $64E7) that is live (+$10, the owner, not 0) and has a
 * sprite (+$07 not 0), it fills the sprite node the free list $1276 offers and inserts it in depth order ($80:960A):
 *   node +$0D = the sprite word +$07, then +$0C = the record's +$06 word (the two stores overlap at +$0D, as in the asm);
 *   node +$0A = +$0C | $C030 (attributes);
 *   node +$04 = the depth key: ((+$12 & $30) ^ $30) x 2 + $40 + (+$16 >> 4) - camera y (DP $5B), + $80; a key that
 *               leaves -$80..$17F (bits 9-15 before the + $80) skips the record (off screen);
 *   node +$06 = (+$14 >> 4) - camera x (DP $59): the screen x;
 *   node +$08 = ((+$16 - +$18) >> 4) - camera y: the screen y (the height +$18 lifts it).
 * The ADC chain of the key keeps the asm's carries (ASL into ADC #$40, into ADC $12).
 *
 * Leaves A = $64E7 (Z C from the last CMP, then N Z from the PLB), X the last record, Y the insert's.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_shadow_oam_sprite_render ($90DB9E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  66 instructions (131 bytes)
 * - Compiled C ASM:   685 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      58b48ee4c2fdfe17
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define PROJECTILE_POOL_FIRST    0x6387u
#define PROJECTILE_RECORD_SIZE   0x002Cu
#define PROJECTILE_POOL_END      PROJECTILE_POOL_POST_BUFFER_ADDR
#define PROJECTILE_OWNER_OFF     0x10u
#define PROJECTILE_SPRITE_OFF    0x07u
#define PROJECTILE_TILE_OFF      0x06u
#define PROJECTILE_ATTR_OFF      0x0Cu
#define PROJECTILE_STATE_OFF     0x12u   /* bits 5-4: the layer, inverted into the key */
#define PROJECTILE_X_OFF         0x14u   /* 1/16 pixel */
#define PROJECTILE_Y_OFF         0x16u
#define PROJECTILE_HEIGHT_OFF    0x18u

#define NODE_KEY_OFF    0x04u
#define NODE_X_OFF      0x06u
#define NODE_Y_OFF      0x08u
#define NODE_ATTR_OFF   0x0Au
#define NODE_TILE_OFF   0x0Cu
#define NODE_SPRITE_OFF 0x0Du

#define SPRITE_ATTR_BITS 0xC030u
#define KEY_OFF_SCREEN   0xFE00u

#define DP_CAMERA_X 0x59
#define DP_CAMERA_Y 0x5B
#define DP_SCRATCH  0x12

SOE_BIND(entity_shadow_oam_sprite_render, 0x90DB9E, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t slot = PROJECTILE_POOL_FIRST, a, node, sprite;

    SOE_AT(0xDB9E);
    r->db = 0x7E;                                            /* PHB; PEA $7E7E; PLB; PLB */
    for (;;) {
        SOE_AT(0xDBA7);
        r->a = slot;
        r->x = slot;                                         /* TAX */
        a = ABSI16(r, PROJECTILE_OWNER_OFF, slot);
        r->y = a;
        soe_nz16(r, a);
        if (a == 0) { SOE_AT(0xDC13); goto next; }
        SOE_AT(0xDBAD);
        sprite = ABSI16(r, PROJECTILE_SPRITE_OFF, slot);
        r->y = sprite;
        soe_nz16(r, sprite);
        if (sprite == 0) { SOE_AT(0xDC13); goto next; }
        SOE_AT(0xDBB2);

        node = ABS16(r, SPRITE_FREE_LIST_HEAD_ADDR);
        r->y = node;
        ABSI16(r, NODE_SPRITE_OFF, node) = sprite;
        ABSI16(r, NODE_TILE_OFF, node) = ABSI16(r, PROJECTILE_TILE_OFF, slot);
        ABSI16(r, NODE_ATTR_OFF, node) = (uint16_t)(ABSI16(r, PROJECTILE_ATTR_OFF, slot) | SPRITE_ATTR_BITS);
        DP16(r, DP_SCRATCH) = (uint16_t)(ABSI16(r, PROJECTILE_Y_OFF, slot) >> 4);

        /* the depth key */
        a = (uint16_t)((ABSI16(r, PROJECTILE_STATE_OFF, slot) & 0x0030) ^ 0x0030);
        soe_carry(r, (a & 0x8000) != 0);                     /* ASL A */
        a = (uint16_t)(a << 1);
        a = soe_adc16(r, a, 0x0040);
        a = soe_adc16(r, a, DP16(r, DP_SCRATCH));
        soe_carry(r, true);
        a = soe_sbc16(r, a, DP16(r, DP_CAMERA_Y));
        r->a = a;
        if (a & KEY_OFF_SCREEN) {                            /* BIT #$FE00; BNE */
            SOE_AT(0xDC1E);
            r->a = slot;                                     /* TXA; BRA $DC13 */
            soe_nz16(r, slot);
            goto next;
        }
        SOE_AT(0xDBE8);
        soe_carry(r, false);
        ABSI16(r, NODE_KEY_OFF, node) = soe_adc16(r, a, 0x0080);

        /* the screen position */
        soe_carry(r, true);
        ABSI16(r, NODE_X_OFF, node) = soe_sbc16(r, (uint16_t)(ABSI16(r, PROJECTILE_X_OFF, slot) >> 4),
                                                DP16(r, DP_CAMERA_X));
        soe_carry(r, true);
        a = soe_sbc16(r, ABSI16(r, PROJECTILE_Y_OFF, slot), ABSI16(r, PROJECTILE_HEIGHT_OFF, slot));
        soe_carry(r, true);
        a = soe_sbc16(r, (uint16_t)(a >> 4), DP16(r, DP_CAMERA_Y));
        r->a = a;
        ABSI16(r, NODE_Y_OFF, node) = a;

        SOE_PUSH(0xDC0D, slot);                              /* PHX */
        soe_call_rtl(0x80960Au, r);                          /* oam_depth_sorted_sprite_insert_node: through the ROM,
                                                                the recomp's hook HleOamInsertNode */
        r->a = slot;                                         /* PLA */
    next:
        soe_carry(r, false);
        slot = soe_adc16(r, slot, PROJECTILE_RECORD_SIZE);
        r->a = slot;
        soe_cmp16(r, slot, PROJECTILE_POOL_END);
        if (slot == PROJECTILE_POOL_END) break;              /* BNE $DBA7 */
    }
    r->db = caller_db;                                       /* PLB */
    soe_nz8(r, caller_db);
}
