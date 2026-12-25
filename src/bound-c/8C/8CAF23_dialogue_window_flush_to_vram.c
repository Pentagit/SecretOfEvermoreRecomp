/*
 * $8C:AF23 dialogue_window_flush_to_vram, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue/menu window tilemap VRAM flush coordinator.
 *
 * Coordinates flushing dialogue and menu window tilemaps to PPU VRAM. Invokes `$8C:AFEB` to position and format window
 * borders in staging RAM, and jumps to `dialogue_window_vram_blit_fullscreen` (`$8C:AFD0`) to commit the 1792-byte
 * tilemap buffer from `$7F:C800` into VRAM address `$0800`. Called across all 20 UI menu screens and interactive
 * dialogue systems.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_window_flush_to_vram, 0x8CAFEB, 0x8CAFD0)

SOE_BIND(dialogue_window_flush_to_vram, 0x8CAF23, RTL)
{
    SOE_AT(0xAF23);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
}
