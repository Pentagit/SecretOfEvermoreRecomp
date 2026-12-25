/*
 * $8F:C2E4 entity_set_position_with_z, RTL, 16-bit A, 16-bit X and Y.
 * Set entity world coordinates with explicit Z and compute map tile collision.
 *
 * Updates an entity's complete 3D world position (X, Y, Z) and refreshes map tile collision: 1. Writes Z (`+$18`), X
 * (`+$1A`), and Y (`+$1C`). 2. Calculates tile coordinates `tile_x = x >> 4` and `tile_y = y >> 4`. 3. Verifies
 * coordinates are within room dimensions (`$7E:08EE` width, `$7E:08EF` height). 4. Employs SNES hardware multiplier
 * registers `$004202` / `$004216` to compute linear tile index: `(tile_y * map_width + tile_x) * 2`. 5. Stores linear
 * tile byte offset at `entity->tile_offset` (`+$3A`). 6. Looks up tile collision word from `$7F:0000 + offset` and
 * terrain surface flags from `$7F:0004 + collision_word`, storing in `entity->surface_flags` (`+$3C`). 7.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(entity_set_position_with_z, 0x8FA7D3)

SOE_BIND(entity_set_position_with_z, 0x8FC2E4, RTL)
{
    uint16_t io_value;
    bool kept;
    bool kept_2;

    SOE_AT(0xC2E4);
    r->y = DP16(r, 0x4Cu);
    ABSI16(r, 0x0018u, r->y) = DP16(r, 0x44u);
    r->a = DP16(r, 0x46u);
    ABSI16(r, 0x001Au, r->y) = r->a;
    r->a = (r->a >> 4) & 0x00FFu;
    DP16(r, 0x12u) = r->a;
    if (r->a >= ABS16(r, ROOM_METATILE_WIDTH_ADDR)) {
        SOE_AT(0xC311);
        r->a = DP16(r, 0x48u);
        ABSI16(r, 0x001Cu, r->y) = r->a;
        kept = ((r->a << 3) & 0x8000u) != 0;
        r->a = (r->a << 4) & 0xFF00u;
        soe_carry(r, kept);
    } else {
        SOE_AT(0xC2FE);
        r->a = DP16(r, 0x48u);
        ABSI16(r, 0x001Cu, r->y) = r->a;
        r->a = (r->a << 4) & 0xFF00u;
        soe_cmp16(r, r->a, ABS16(r, ROOM_METATILE_WIDTH_ADDR + 1u));
        if (r->a < ABS16(r, ROOM_METATILE_WIDTH_ADDR + 1u)) {
            SOE_AT(0xC324);
            r->a |= DP16(r, 0x12u);
            ABSI16(r, 0x0062u, r->y) = r->a;
            soe_io_write16(WRMPYA, (r->a & 0xFF00u) | ABS16(r, ROOM_METATILE_WIDTH_ADDR));
            io_value = soe_io_read16(RDMPYL);
            r->a = soe_adc16(r, DP16(r, 0x12u), io_value);
            kept_2 = (r->a & 0x8000u) != 0;
            r->a = (uint16_t)(r->a << 1);
            ABSI16(r, 0x003Au, r->y) = r->a;
            r->x = r->a;
            SOE_LOAD(0xC33D, r->x);
            r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
            SOE_LOAD(0xC342, r->x);
            ABSI16(r, 0x003Cu, r->y) = RAM16(0x10004u + r->x);
            soe_carry(r, kept_2);
            goto at_C34A;
        }
        SOE_AT(0xC30F);
    }
    SOE_AT(0xC31D);
    ABSI16(r, 0x0062u, r->y) = r->a | DP16(r, 0x12u);
at_C34A:
    SOE_AT(0xC34A);
    r->a = ABSI16(r, 0x006Au, r->y);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xC34F);
        DP16(r, 0x4Eu) = r->a;
        soe_call_rtl(0x8FA7D3u, r);   /* entity_child_reposition */
        r->y = DP16(r, 0x4Cu);
    }
    SOE_AT(0xC357);
    r->a = ABSI16(r, 0x006Cu, r->y);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xC35C);
        DP16(r, 0x4Eu) = r->a;
        soe_call_rtl(0x8FA7D3u, r);   /* entity_child_reposition */
        r->y = DP16(r, 0x4Cu);
    }
    SOE_AT(0xC364);
    soe_cmp16(r, r->y, 0x4E89u);
    if (r->y < 0x4E89u) {
        SOE_AT(0xC376);
        return;
    }
    SOE_AT(0xC369);
    r->a = ABSI16(r, 0x0098u, r->y);
    soe_nz16(r, r->a);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xC376);
        return;
    }
    SOE_AT(0xC36E);
    DP16(r, 0x4Eu) = r->a;
    soe_call_rtl(0x8FA7D3u, r);   /* entity_child_reposition */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    SOE_AT(0xC376);
}
