/*
 * $8D:99FE dog_ring_menu_update_item_slot, RTS, 16-bit A, 16-bit X and Y.
 * Update Dog ring menu item slot icon graphic and availability.
 *
 * Companion dog ring menu counterpart to `$8D:9713`. Indexes dog items at `$8D:99DA`, enqueues icon tile DMA via
 * `$90:CFB8`, checks unlock bitmask at `$C4:59C0`, toggles availability flag `$10` in `$D15`, and binds dog cursor
 * animation `$5996` via `func_90817B`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_ENTRY_DB(dog_ring_menu_update_item_slot, 0x90817B)

SOE_BIND(dog_ring_menu_update_item_slot, 0x8D99FE, RTS)
{
    uint16_t saved_x;

    SOE_AT(0x99FE);
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x99FE, r->x);
    r->a = ROM16(0x8D99DAu + r->x);
    r->x = r->a;
    SOE_LOAD(0x9A06, r->x);
    saved_x = r->x;
    SOE_PUSH(0x9A07, saved_x);
    r->x = ROM16(0xC43874u + r->x);
    SOE_LOAD(0x9A0C, r->x);
    r->a = ROM16(0xC40004u + r->x);
    r->x = 4u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    DP16(r, 0x12u) = ROM16(0xC459C0u + saved_x);
    r->x = ROM16(0xC459A4u + saved_x);
    SOE_LOAD(0x9A23, r->x);
    if ((RAM16(r->x) & DP16(r, 0x12u)) == 0) {
        SOE_AT(0x9A3D);
        soe_bit_imm(r, ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR), 0x0010u);
        ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 0x0010u;
        r->a = 0x0010u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        return;
    }
    SOE_AT(0x9A2C);
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) &= (uint16_t)~0x0010u;
    r->a = 0x0010u;
    r->x = 0x5996u;
    r->y = 0x06A3u;
    soe_nz16(r, r->y);
    anim_record_init_from_script_ref_bind(soe_pass(r));
}
