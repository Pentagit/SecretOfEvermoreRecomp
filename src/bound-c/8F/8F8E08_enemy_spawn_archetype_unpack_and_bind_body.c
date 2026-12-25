/*
 * $8F:8E08 enemy_spawn_archetype_unpack_and_bind_body, RTL, 16-bit A, 16-bit X and Y.
 * Unpack spawn parameters and initialize entity record slots.
 *
 * Body reached by the entry at `$8F:8D80`. The indexed table fields and entity-record offsets are documented as raw
 * values because their higher-level meanings are not established by this routine's disassembly.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(enemy_spawn_archetype_unpack_and_bind_body, 0x8F8E08, RTL)
{
    uint16_t saved_y;
    uint8_t caller_db;
    uint16_t before;
    uint16_t before_2;
    uint8_t pulled;
    uint8_t pulled_2;

    SOE_AT(0x8E08);
    r->a = (r->a >> 2) & 0x00FFu;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x42u) = r->a >> 6;
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0x8E17, r->x);
    soe_cmp16(r, r->x, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
    if (r->x == ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0x8E1E);
        r->a = 0x0B11u;
        if (r->x != 0x4E89u) {
            SOE_AT(0x8E28);
            r->a += 2u;
        } else {
            SOE_AT(0x8E26);
        }
        SOE_AT(0x8E2A);
        DP16(r, 0x0Au) = r->a;
        r->a = (uint16_t)(ABS16(r, DP16(r, 0x0Au)) + 1u);
        ABS16(r, DP16(r, 0x0Au)) = r->a;
        soe_cmp16(r, r->a, 0x000Eu);
        if (r->a >= 0x000Eu) {
            SOE_AT(0x8E36);
            saved_y = r->y;
            SOE_PUSH(0x8E36, saved_y);
            ABS16(r, DP16(r, 0x0Au)) = r->d;
            caller_db = r->db;
            r->db = 0x8Fu;
            r->a = RAM16(0x002Eu + r->x) >> 1;
            before = r->a;
            r->a = 0x0030u;
            r->y = before >> 1;
            soe_nz16(r, r->a);
            soe_carry(r, (before & 1u) != 0);
            soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
            r->a = 4u;
            r->y = ROM16(0x8C8426u);
            soe_nz16(r, r->a);
            soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
            r->db = caller_db;
            r->y = saved_y;
        }
    }
    SOE_AT(0x8E59);
    r->x = ABSI16(r, 0x008Eu, r->y);
    SOE_LOAD(0x8E59, r->x);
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
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x8ED3, r);
        DP16(r, 0x42u)--;
        if ((int16_t)DP16(r, 0x42u) < 0) {
            break;
        }
        SOE_AT(0x8ED7);
        ABSI16(r, 0x0002u, r->y) = 0xFF00u;
        ABSI16(r, 0x000Cu, r->y) = 0xFF00u;
        ABSI16(r, 0x0004u, r->y) = 0x00FFu;
        ABSI16(r, 0x0006u, r->y) = 0x00FFu;
        ABSI16(r, 0x0008u, r->y) = 0x00FFu;
        ABSI16(r, 0x000Au, r->y) = 0x00FFu;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0010u);
        r->y = r->a;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x8EF7);
    r->a = (DP16(r, 0x02u) >> 3) & 7u;
    before_2 = r->a;
    r->x = (uint16_t)(before_2 << 1);
    SOE_LOAD(0x8F00, r->x);
    r->a = ROM16(0x8F9104u + r->x);
    ABSI16(r, 0x0002u, r->y) = r->a;
    ABSI16(r, 0x000Cu, r->y) = r->a;
    r->a = ROM16(0x8F9124u + r->x);
    ABSI16(r, 0x0004u, r->y) = r->a;
    ABSI16(r, 0x000Au, r->y) = r->a;
    r->a = ROM16(0x8F9134u + r->x);
    ABSI16(r, 0x0006u, r->y) = r->a;
    ABSI16(r, 0x0008u, r->y) = r->a;
    soe_carry(r, (before_2 & 0x8000u) != 0);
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
