/*
 * $80:8F85 vram_oam_buffer_dma_commit_on_nmi (knowledge/routines/vram_oam_buffer_dma_commit_on_nmi.md), RTL, 16-bit A, X, Y.
 *
 * Flushes dynamic VRAM and OAM tile allocation LRU queues upon V-Blank:
 * 1. Checks frame dirty flag DP $D9. If zero, returns immediately with RTL.
 * 2. Clears DP $D9 = 0.
 * 3. Sets DB = $7E (preserving entry DB).
 * 4. Clears DMA staging pointers: DP $CB, $CD, $CF, $D1 = 0.
 * 5. Switches to 8-bit mode (SEP #$30).
 * 6. Flushes OBJ tile LRU queue: if tail $9726 != $81, unlinks/resets active node.
 * 7. Flushes VRAM tile LRU queue: if tail $AB79 != $61, unlinks/resets active node.
 * 8. Resets queue sentinels: $9726 = $81, $97A8 = $81, $AB79 = $61, $ABDB = $61.
 * 9. Sets active VRAM tile page DP $D8 = $96.
 * 10. Restores 16-bit mode (REP #$30) and entry DB (PLB), returning via RTL.
 */

#include "soe.h"
#include "soe_ram.h"

void vram_tile_lru_queues_reset_bind(soe_regs r);   /* $80:8F8C */

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(vram_oam_buffer_dma_commit_on_nmi, 0x808F85, RTL)
{
    SOE_AT(0x8F85);
    r->a = DP16(r, 0xD9u);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x8F8A);
        DP16(r, 0xD9u) = 0u;
        vram_tile_lru_queues_reset_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x8F89);
}
