/*
 * $90:8725 spawn_projectile_from_entity_launch_offset, RTS, 8-bit A, 16-bit X and Y.
 * Spawns a projectile entity at relative muzzle/launch offsets from the launching entity.
 *
 * Low confidence — Spawns a projectile entity at relative muzzle/launch offsets from the launching entity.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spawn_projectile_from_entity_launch_offset, 0x90DCA4)

SOE_BIND(spawn_projectile_from_entity_launch_offset, 0x908725, RTS)
{
    SOE_AT(0x8725);
    r->x = r->y;
    r->y = DP16(r, 0x5Du);
    SOE_LOAD(0x8728, r->y);
    DP16(r, 0x5Du) = 0u;
    DP16(r, 0x06u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    r->y += 2u;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) | 0xFF00u;
    r->y++;
    if ((r->a & 0x0080u) == 0) {
        SOE_AT(0x873D);
        r->a &= 0x00FFu;
    }
    SOE_AT(0x8740);
    DP16(r, 0x46u) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->x));
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) | 0xFF00u;
    r->y++;
    if ((r->a & 0x0080u) == 0) {
        SOE_AT(0x8751);
        r->a &= 0x00FFu;
    }
    SOE_AT(0x8754);
    DP16(r, 0x48u) = (uint16_t)(r->a + ABSI16(r, 0x001Cu, r->x));
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) | 0xFF00u;
    r->y++;
    if ((r->a & 0x0080u) == 0) {
        SOE_AT(0x8765);
        r->a &= 0x00FFu;
    }
    SOE_AT(0x8768);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a << 4), ABSI16(r, 0x001Eu, r->x));
    DP16(r, 0x4Au) = r->a;
    DP16(r, 0x5Du) = r->y;
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x90DCA4u, r);   /* spawn_projectile */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
