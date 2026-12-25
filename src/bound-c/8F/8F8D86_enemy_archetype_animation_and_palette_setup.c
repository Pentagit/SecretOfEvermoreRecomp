/*
 * $8F:8D86 enemy_archetype_animation_and_palette_setup, RTL, 16-bit A, 16-bit X and Y.
 * Enemy archetype animation sequence indices and palette assignment setup.
 *
 * Enemy archetype animation and appearance initialization routine: - Reads animation sequence indices from the archetype
 * record at `$008E,Y`. - Unpacks default idle, walking, running, and attack animation descriptors into entity record
 * offsets `+$34`, `+$36`, `+$38`, `+$3A`. - Jumps to `$90:BE4C` to register initial sprite frames with the graphics
 * compositor.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(enemy_archetype_animation_and_palette_setup, 0x8F8D86, RTL)
{
    uint16_t before;
    uint8_t pulled;
    uint8_t pulled_2;
    bool kept;

    SOE_AT(0x8D86);
    if (r->p & SOE_Z) {
        SOE_AT(0x8D8B);
        r->x = ABSI16(r, 0x008Eu, r->y);
        SOE_LOAD(0x8D8B, r->x);
        DP16(r, 0x2Eu) = ABSI16(r, 0x0006u, r->x);
        r->a = ABSI16(r, 0x0004u, r->x);
        DP16(r, 0x26u) = r->a;
        DP16(r, 0x28u) = 0x007Eu;
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a) = r->d;
        ABSI16(r, 0x000Eu, r->a) = r->d;
        ABSI16(r, 0x0010u, r->a) = r->d;
        ABSI16(r, 0x001Eu, r->a) = r->d;
        ABSI16(r, 0x0020u, r->a) = r->d;
        ABSI16(r, 0x002Eu, r->a) = r->d;
        ABSI16(r, 0x0030u, r->a) = r->d;
        ABSI16(r, 0x003Eu, r->a) = r->d;
        ABSI16(r, 0x0002u, r->a) = 0xFF00u;
        ABSI16(r, 0x000Cu, r->a) = 0xFF00u;
        ABSI16(r, 0x0012u, r->a) = 0xFF00u;
        ABSI16(r, 0x001Cu, r->a) = 0xFF00u;
        ABSI16(r, 0x0022u, r->a) = 0xFF00u;
        ABSI16(r, 0x002Cu, r->a) = 0xFF00u;
        ABSI16(r, 0x0032u, r->a) = 0xFF00u;
        ABSI16(r, 0x003Cu, r->a) = 0xFF00u;
        ABSI16(r, 0x0004u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0006u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0008u, r->a) = 0xFFFFu;
        ABSI16(r, 0x000Au, r->a) = 0xFFFFu;
        ABSI16(r, 0x0014u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0016u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0018u, r->a) = 0xFFFFu;
        ABSI16(r, 0x001Au, r->a) = 0xFFFFu;
        ABSI16(r, 0x0024u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0026u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0028u, r->a) = 0xFFFFu;
        ABSI16(r, 0x002Au, r->a) = 0xFFFFu;
        ABSI16(r, 0x0034u, r->a) = 0xFFFFu;
        ABSI16(r, 0x003Au, r->a) = 0xFFFFu;
        ABSI16(r, 0x0038u, r->a) = 0xFFFFu;
        ABSI16(r, 0x0036u, r->a) = 0xFFFFu;
        r->y = r->a;
        r->a = 0xFFFFu;
    } else {
        SOE_AT(0x8D88);
        SOE_AT(0x8F22);
        soe_cmp16(r, r->a, 0x1000u);
        if ((int16_t)(r->a - 0x1000u) >= 0) {
            SOE_AT(0x8F2A);
            DP16(r, 0x4Cu) = r->y;
            r->x = ABSI16(r, 0x008Eu, r->y);
            SOE_LOAD(0x8F2C, r->x);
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
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a) = 0xFF00u;
            ABSI16(r, 0x000Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0010u, r->a) = 0xFF00u;
            ABSI16(r, 0x001Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0020u, r->a) = 0xFF00u;
            ABSI16(r, 0x002Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0030u, r->a) = 0xFF00u;
            ABSI16(r, 0x003Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0002u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0004u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0006u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0008u, r->a) = 0xFFFFu;
            ABSI16(r, 0x000Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x000Cu, r->a) = 0xFFFFu;
            ABSI16(r, 0x0012u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0014u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0016u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0018u, r->a) = 0xFFFFu;
            ABSI16(r, 0x001Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x001Cu, r->a) = 0xFFFFu;
            ABSI16(r, 0x0022u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0024u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0026u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0028u, r->a) = 0xFFFFu;
            ABSI16(r, 0x002Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x002Cu, r->a) = 0xFFFFu;
            ABSI16(r, 0x0032u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0034u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0036u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0038u, r->a) = 0xFFFFu;
            ABSI16(r, 0x003Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x003Cu, r->a) = 0xFFFFu;
            r->y = r->a;
            r->a = 0xFFFFu;
        } else {
            SOE_AT(0x8F27);
            SOE_AT(0x8FD9);
            r->a = (r->a >> 2) & 0x00FFu;
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x42u) = r->a >> 6;
            DP16(r, 0x4Cu) = r->y;
            r->x = ABSI16(r, 0x008Eu, r->y);
            SOE_LOAD(0x8FEA, r->x);
            DP16(r, 0x2Eu) = ABSI16(r, 0x0006u, r->x);
            kept = ((r->a >> 5) & 1u) != 0;
            r->a = ABSI16(r, 0x0004u, r->x);
            DP16(r, 0x26u) = r->a;
            DP16(r, 0x28u) = 0x007Eu;
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a) = 0xFF00u;
            ABSI16(r, 0x000Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0010u, r->a) = 0xFF00u;
            ABSI16(r, 0x001Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0020u, r->a) = 0xFF00u;
            ABSI16(r, 0x002Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0030u, r->a) = 0xFF00u;
            ABSI16(r, 0x003Eu, r->a) = 0xFF00u;
            ABSI16(r, 0x0002u, r->a) = 0xFF00u;
            ABSI16(r, 0x000Cu, r->a) = 0xFF00u;
            ABSI16(r, 0x0012u, r->a) = 0xFF00u;
            ABSI16(r, 0x001Cu, r->a) = 0xFF00u;
            ABSI16(r, 0x0022u, r->a) = 0xFF00u;
            ABSI16(r, 0x002Cu, r->a) = 0xFF00u;
            ABSI16(r, 0x0032u, r->a) = 0xFF00u;
            ABSI16(r, 0x003Cu, r->a) = 0xFF00u;
            ABSI16(r, 0x0004u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0006u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0008u, r->a) = 0xFFFFu;
            ABSI16(r, 0x000Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x0014u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0016u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0018u, r->a) = 0xFFFFu;
            ABSI16(r, 0x001Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x0024u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0026u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0028u, r->a) = 0xFFFFu;
            ABSI16(r, 0x002Au, r->a) = 0xFFFFu;
            ABSI16(r, 0x0034u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0036u, r->a) = 0xFFFFu;
            ABSI16(r, 0x0038u, r->a) = 0xFFFFu;
            ABSI16(r, 0x003Au, r->a) = 0xFFFFu;
            r->y = r->a;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            soe_carry(r, kept);
            for (;;) {
                SOE_AT_LOOP(0x9063, r);
                DP16(r, 0x42u)--;
                if ((int16_t)DP16(r, 0x42u) < 0) {
                    break;
                }
                SOE_AT(0x9067);
                ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFF00u;
                ABSI16(r, 0x000Eu, r->y) = 0xFF00u;
                ABSI16(r, 0x0002u, r->y) = 0x00FFu;
                ABSI16(r, 0x0004u, r->y) = 0x00FFu;
                ABSI16(r, 0x0006u, r->y) = 0x00FFu;
                ABSI16(r, 0x0008u, r->y) = 0x00FFu;
                ABSI16(r, 0x000Au, r->y) = 0x00FFu;
                ABSI16(r, 0x000Cu, r->y) = 0x00FFu;
                soe_carry(r, false);
                r->a = soe_adc16(r, r->y, 0x0010u);
                r->y = r->a;
                soe_nz16(r, r->y);
            }
            SOE_AT(0x908D);
            r->a = (DP16(r, 0x02u) >> 3) & 7u;
            before = r->a;
            r->x = (uint16_t)(before << 1);
            SOE_LOAD(0x9096, r->x);
            r->a = ROM16(0x8F9104u + r->x);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
            ABSI16(r, 0x000Eu, r->y) = r->a;
            r->a = ROM16(0x8F9124u + r->x);
            ABSI16(r, 0x0002u, r->y) = r->a;
            ABSI16(r, 0x000Cu, r->y) = r->a;
            r->a = ROM16(0x8F9134u + r->x);
            ABSI16(r, 0x0004u, r->y) = r->a;
            ABSI16(r, 0x0006u, r->y) = r->a;
            ABSI16(r, 0x0008u, r->y) = r->a;
            ABSI16(r, 0x000Au, r->y) = r->a;
            soe_carry(r, (before & 0x8000u) != 0);
        }
    }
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
