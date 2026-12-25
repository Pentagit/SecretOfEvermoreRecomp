/*
 * $90:A5BA hud_minimap_vram_blit_flush_loop, RTS, 16-bit A, 16-bit X and Y.
 * Synchronous flush loop for minimap radar tile blit queue.
 *
 * Synchronously flushes all pending minimap radar tile blits to VRAM. Repeatedly invokes `hud_minimap_vram_blit`
 * (`$90:A4A6`), sets the remaining chunk budget `$7E:116E` to 30 (`0x001E`), and halts CPU thread execution across
 * vertical blanking intervals via `wait_for_frame` (`$80:858C`) until the Carry flag returns clear, ensuring all queued
 * radar cell tile DMA transfers are committed before terrain mutation or script execution advances.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(hud_minimap_vram_blit_flush_loop, 0x80858C)

SOE_BIND(hud_minimap_vram_blit_flush_loop, 0x90A5BA, RTS)
{
    for (;;) {
        SOE_AT_LOOP(0xA5BA, r);
        soe_call_rts(0x90A4A6u, r);   /* hud_minimap_vram_blit */
        if (!(r->p & SOE_C)) {
            SOE_AT(0xA5CF);
            return;
        }
        SOE_AT(0xA5BF);
        ABS16(r, VRAM_SINGLE_TILE_RATE_LIMIT_ADDR) = 0x001Eu;
        r->a = 0x001Eu;
        soe_nz16(r, r->a);
        soe_call_rts(0x90A4A6u, r);   /* hud_minimap_vram_blit */
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    }
}
