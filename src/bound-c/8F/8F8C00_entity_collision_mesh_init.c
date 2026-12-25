/*
 * $8F:8C00 entity_collision_mesh_init, RTL, 16-bit A, 16-bit X and Y.
 * Initialize 64-byte entity bounding box and collision perimeter mesh.
 *
 * Initializes the 64-byte collision bounding box mesh for actors and projectiles. Sets minimum extents to `0xFF00` and
 * maximum extents to `0xFFFF` to prepare for subsequent tile collision and entity intersection tests. Full disassembly
 * and clean C reconstruction: `docs/disassembly/entities/enemy-spawn-matrix.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(entity_collision_mesh_init, 0x8F8C00, RTL)
{
    uint8_t pulled;
    uint8_t pulled_2;

    SOE_AT(0x8C00);
    DP16(r, 0x2Eu) = ABSI16(r, 0x0006u, r->x);
    r->a = ABSI16(r, 0x0004u, r->x);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x28u) = 0x007Eu;
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a) = r->d;
    ABSI16(r, 0x0002u, r->a) = r->d;
    ABSI16(r, 0x000Cu, r->a) = r->d;
    ABSI16(r, 0x000Eu, r->a) = r->d;
    ABSI16(r, 0x0010u, r->a) = r->d;
    ABSI16(r, 0x0012u, r->a) = r->d;
    ABSI16(r, 0x001Cu, r->a) = r->d;
    ABSI16(r, 0x001Eu, r->a) = r->d;
    ABSI16(r, 0x0020u, r->a) = r->d;
    ABSI16(r, 0x0022u, r->a) = r->d;
    ABSI16(r, 0x002Cu, r->a) = r->d;
    ABSI16(r, 0x002Eu, r->a) = r->d;
    ABSI16(r, 0x0030u, r->a) = r->d;
    ABSI16(r, 0x0032u, r->a) = r->d;
    ABSI16(r, 0x003Cu, r->a) = r->d;
    ABSI16(r, 0x003Eu, r->a) = r->d;
    ABSI16(r, 0x0004u, r->a) = 0xFF00u;
    ABSI16(r, 0x000Au, r->a) = 0xFF00u;
    ABSI16(r, 0x0014u, r->a) = 0xFF00u;
    ABSI16(r, 0x001Au, r->a) = 0xFF00u;
    ABSI16(r, 0x0024u, r->a) = 0xFF00u;
    ABSI16(r, 0x002Au, r->a) = 0xFF00u;
    ABSI16(r, 0x0034u, r->a) = 0xFF00u;
    ABSI16(r, 0x003Au, r->a) = 0xFF00u;
    ABSI16(r, 0x0006u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0008u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0016u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0018u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0026u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0028u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0036u, r->a) = 0xFFFFu;
    ABSI16(r, 0x0038u, r->a) = 0xFFFFu;
    r->y = r->a;
    r->a = 0xFFFFu;
    SOE_AT(0x90BE);
    r->x = 0x0040u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->a = DP16(r, 0x4Cu);
    if (r->a != 0x4E89u) {
        SOE_AT(0x90E8);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR), 0x0B41u);
        DP16(r, 0x2Eu) = r->a;
        DP16(r, 0x26u) = 0x0569u;
        DP16(r, 0x28u) = 0u;
        r->a = 0u;
        r->x = 0x0010u;
        soe_nz16(r, r->x);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        pulled_2 = soe_pull8(0x8F9102u);
        r->db = pulled_2;
        soe_nz8(r, pulled_2);
        return;
    }
    SOE_AT(0x90CC);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR), 0x0B41u);
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x26u) = 0x0525u;
    DP16(r, 0x28u) = 0u;
    r->a = 0u;
    r->x = 0x0010u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    pulled = soe_pull8(0x8F90E6u);
    r->db = pulled;
    soe_nz8(r, pulled);
}
