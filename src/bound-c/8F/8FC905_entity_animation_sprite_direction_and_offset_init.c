/*
 * $8F:C905 entity_animation_sprite_direction_and_offset_init, RTL, 16-bit A, 16-bit X and Y.
 * Initializes entity directional animation offsets and frame strides from facing angle words.
 *
 * Low confidence — Initializes entity directional animation offsets and frame strides from facing angle words.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_animation_sprite_direction_and_offset_init, 0x8FC905, RTL)
{
    SOE_AT(0xC905);
    DP16(r, 0x42u) = ABSI16(r, 0x0002u, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 4u);
    r->d = 0x2100u;
    r->y = r->a;
    r->a = 0x2100u;
    soe_nz16(r, 0x2100u);
    for (;;) {
        SOE_AT_LOOP(0xC914, r);
        r->a = 0u;
        r->p |= SOE_M;
        soe_set_a8(r, ABSI8(r, 0x0004u, r->y));
        if (SOE_A8(r) >= 3u) {
            SOE_AT(0xC930);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
            ABSI8(r, 0x0004u, r->y) = SOE_A8(r);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
            r->x = r->a;
            SOE_LOAD(0xC935, r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCB18u + r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCB19u + r->x);
            DP8(r, 0x1Cu) = (uint8_t)(ABSI8(r, 0x000Cu, r->y) - ABSI8(r, 0x0007u, r->y));
            ABS16(r, 0x0016u) = DP16(r, 0x35u);
            soe_set_a8(r, (uint8_t)(ABSI8(r, 0x0004u, r->y) << 1));
            r->x = r->a;
            SOE_LOAD(0xC954, r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCA50u + r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCA51u + r->x);
            DP8(r, 0x1Cu) = ABSI8(r, 0x000Au, r->y);
            soe_set_a8(r, ABSI8(r, 0x000Au, r->y));
            r->p &= (uint8_t)~SOE_M;
            r->a = (uint16_t)(DP16(r, 0x35u) + ABS16(r, 0x0016u));
            ABSI16(r, 0x0006u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x0006u, r->y));
            r->x = r->a;
            r->a = ((uint16_t)((r->a >> 3) + 1u) >> 1) & 0x00FFu;
            r->p |= SOE_M;
            ABSI8(r, 0x000Au, r->y) = SOE_A8(r);
        } else {
            SOE_AT(0xC920);
            ABSI8(r, 0x0007u, r->y) = ABSI8(r, 0x000Cu, r->y);
            ABSI8(r, 0x0006u, r->y) = 0u;
            ABSI8(r, 0x000Au, r->y) = 0u;
        }
        SOE_AT(0xC983);
        soe_set_a8(r, ABSI8(r, 0x0005u, r->y));
        if (SOE_A8(r) >= 3u) {
            SOE_AT(0xC99A);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
            ABSI8(r, 0x0005u, r->y) = SOE_A8(r);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
            r->x = r->a;
            SOE_LOAD(0xC99F, r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCB18u + r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCB19u + r->x);
            DP8(r, 0x1Cu) = (uint8_t)(ABSI8(r, 0x000Du, r->y) - ABSI8(r, 0x0009u, r->y));
            ABS16(r, 0x0016u) = DP16(r, 0x35u);
            soe_set_a8(r, (uint8_t)(ABSI8(r, 0x0005u, r->y) << 1));
            r->x = r->a;
            SOE_LOAD(0xC9BE, r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCA50u + r->x);
            DP8(r, 0x1Bu) = ROM8(0x8FCA51u + r->x);
            DP8(r, 0x1Cu) = ABSI8(r, 0x000Bu, r->y);
            soe_set_a8(r, ABSI8(r, 0x000Bu, r->y));
            r->p &= (uint8_t)~SOE_M;
            r->a = (uint16_t)(DP16(r, 0x35u) + ABS16(r, 0x0016u));
            ABSI16(r, 0x0008u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x0008u, r->y));
            r->p |= SOE_M;
            ABSI8(r, 0x000Bu, r->y) = (uint8_t)(((uint16_t)((r->a >> 3) + 1u) >> 1) & 0x00FFu);
            r->x = r->a;
        } else {
            SOE_AT(0xC98A);
            ABSI8(r, 0x0009u, r->y) = ABSI8(r, 0x000Du, r->y);
            ABSI8(r, 0x0008u, r->y) = 0u;
            ABSI8(r, 0x000Bu, r->y) = 0u;
        }
        SOE_AT(0xC9ED);
        r->p &= (uint8_t)~SOE_M;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x000Eu);
        ABS16(r, 0x0042u)--;
        r->y = r->a;
        soe_nz16(r, ABS16(r, 0x0042u));
        if (ABS16(r, 0x0042u) == 0) {
            SOE_AT(0xC9FD);
            r->d = 0u;
            r->a = 0u;
            soe_nz16(r, 0u);
            return;
        }
        SOE_AT(0xC9FA);
    }
}
