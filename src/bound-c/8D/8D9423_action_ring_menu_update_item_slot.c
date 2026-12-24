/*
 * $8D:9423 action_ring_menu_update_item_slot, RTS, 16-bit A, 16-bit X and Y.
 * Update action ring menu item slot icon graphic and availability.
 *
 * Action/item ring menu slot loader. Indexes table `$8D:93FF` using cursor index `$D11`, loads icon graphic offset from
 * `$C4:3874`, enqueues VRAM DMA upload via `sprite_tile_vram_dma_enqueue` (`$90:CFB8`), checks unlock mask at
 * `$C4:59C0`/`$C4:59A4`, updates disabled flag bit `$10` in `$D15`, and binds cursor animation `$8D:93F7,X` via
 * `func_90817B`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_ENTRY_DB(action_ring_menu_update_item_slot, 0x90817B)

SOE_BIND(action_ring_menu_update_item_slot, 0x8D9423, RTS)
{
    uint16_t saved_x;

    SOE_AT(0x9423);
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x9423, r->x);
    r->x = ROM16(0x8D93FFu + r->x);
    SOE_LOAD(0x942A, r->x);
    saved_x = r->x;
    SOE_PUSH(0x942B, saved_x);
    r->x = ROM16(0xC43874u + r->x);
    SOE_LOAD(0x9430, r->x);
    r->a = ROM16(0xC40004u + r->x);
    r->x = 4u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    DP16(r, 0x12u) = ROM16(0xC459C0u + saved_x);
    r->x = ROM16(0xC459A4u + saved_x);
    SOE_LOAD(0x9447, r->x);
    if ((RAM16(r->x) & DP16(r, 0x12u)) == 0) {
        SOE_AT(0x9466);
        soe_bit_imm(r, ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR), 0x0010u);
        ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 0x0010u;
        r->a = 0x0010u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        return;
    }
    SOE_AT(0x9450);
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) &= (uint16_t)~0x0010u;
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x9456, r->x);
    r->a = ROM16(0x8D93F7u + r->x);
    r->x = r->a;
    r->y = 0x06A3u;
    soe_nz16(r, r->y);
    anim_record_init_from_script_ref_bind(soe_pass(r));
}
