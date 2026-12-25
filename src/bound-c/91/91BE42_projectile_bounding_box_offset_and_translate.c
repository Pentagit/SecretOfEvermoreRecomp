/*
 * $91:BE42 projectile_bounding_box_offset_and_translate, RTS, 16-bit A, 16-bit X and Y.
 * Translates projectile collision bounding box vertices by spatial coordinate offsets.
 *
 * Low confidence — Translates projectile collision bounding box vertices by spatial coordinate offsets.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_bounding_box_offset_and_translate, 0x91BE42, RTS)
{
    SOE_AT(0xBE42);
    soe_set_a8(r, (uint8_t)(ABS8(r, WEATHER_PARAMS_ALIGN_PAD_ADDR) - ABS8(r, WEATHER_PARTICLE_PREV_Y_ADDR) + 0x0Cu));
    r->x = (uint16_t)(ABS16(r, WEATHER_PARTICLE_SLOT_INDEX_ADDR) + 1u);
    ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x));
    ABSI8(r, 0x0004u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0004u, r->x));
    ABSI8(r, 0x0008u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0008u, r->x));
    ABSI8(r, 0x000Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x000Cu, r->x));
    ABSI8(r, 0x0010u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0010u, r->x));
    ABSI8(r, 0x0014u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0014u, r->x));
    ABSI8(r, 0x0018u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0018u, r->x));
    ABSI8(r, 0x001Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x001Cu, r->x));
    ABSI8(r, 0x0020u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0020u, r->x));
    ABSI8(r, 0x0024u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0024u, r->x));
    ABSI8(r, 0x0028u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0028u, r->x));
    ABSI8(r, 0x002Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x002Cu, r->x));
    ABSI8(r, 0x0030u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0030u, r->x));
    ABSI8(r, 0x0034u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0034u, r->x));
    ABSI8(r, 0x0038u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0038u, r->x));
    ABSI8(r, 0x003Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x003Cu, r->x));
    ABSI8(r, 0x0040u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0040u, r->x));
    ABSI8(r, 0x0044u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0044u, r->x));
    ABSI8(r, 0x0048u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0048u, r->x));
    ABSI8(r, 0x004Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x004Cu, r->x));
    ABSI8(r, 0x0050u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0050u, r->x));
    ABSI8(r, 0x0054u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0054u, r->x));
    ABSI8(r, 0x0058u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0058u, r->x));
    ABSI8(r, 0x005Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x005Cu, r->x));
    ABSI8(r, 0x0060u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0060u, r->x));
    ABSI8(r, 0x0064u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0064u, r->x));
    ABSI8(r, 0x0068u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0068u, r->x));
    ABSI8(r, 0x006Cu, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x006Cu, r->x));
    ABSI8(r, 0x0070u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0070u, r->x));
    ABSI8(r, 0x0074u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0074u, r->x));
    ABSI8(r, 0x0078u, r->x) = (uint8_t)(((uint8_t)r->a) + ABSI8(r, 0x0078u, r->x));
    soe_carry(r, false);
    r->y = r->a;
    soe_set_a8(r, soe_adc8(r, (uint8_t)r->a, ABSI8(r, 0x007Cu, r->x)));
    ABSI8(r, 0x007Cu, r->x) = SOE_A8(r);
}
