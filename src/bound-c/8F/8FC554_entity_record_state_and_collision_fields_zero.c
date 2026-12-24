/*
 * $8F:C554 entity_record_state_and_collision_fields_zero, RTS, 16-bit A, 16-bit X and Y.
 * Clears and zeroes all 40 bytes of an entity record structure, resetting position, state, and hitboxes.
 *
 * Low confidence — Clears and zeroes all 40 bytes of an entity record structure, resetting position, state, and
 * hitboxes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_record_state_and_collision_fields_zero, 0x8FC554, RTS)
{
    SOE_AT(0xC554);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0u;
    ABSI16(r, 0x0002u, r->x) = 0u;
    ABSI16(r, 0x0004u, r->x) = 0u;
    ABSI16(r, 0x0006u, r->x) = 0u;
    ABSI16(r, 0x0008u, r->x) = 0u;
    ABSI16(r, 0x000Au, r->x) = 0u;
    ABSI16(r, 0x000Cu, r->x) = 0u;
    ABSI16(r, 0x000Eu, r->x) = 0u;
    ABSI16(r, 0x0010u, r->x) = 0u;
    ABSI16(r, 0x0012u, r->x) = 0u;
    ABSI16(r, 0x0014u, r->x) = 0u;
    ABSI16(r, 0x0016u, r->x) = 0u;
    ABSI16(r, 0x0018u, r->x) = 0u;
    ABSI16(r, 0x001Au, r->x) = 0u;
    ABSI16(r, 0x001Cu, r->x) = 0u;
    ABSI16(r, 0x001Eu, r->x) = 0u;
    ABSI16(r, 0x0020u, r->x) = 0u;
    ABSI16(r, 0x0022u, r->x) = 0u;
    ABSI16(r, 0x0024u, r->x) = 0u;
    ABSI16(r, 0x0026u, r->x) = 0u;
    ABSI16(r, 0x0028u, r->x) = 0u;
    ABSI16(r, 0x002Au, r->x) = 0u;
    ABSI16(r, 0x002Cu, r->x) = 0u;
    ABSI16(r, 0x002Eu, r->x) = 0u;
    ABSI16(r, 0x0030u, r->x) = 0u;
    ABSI16(r, 0x0032u, r->x) = 0u;
    ABSI16(r, 0x0034u, r->x) = 0u;
    ABSI16(r, 0x0036u, r->x) = 0u;
    ABSI16(r, 0x0038u, r->x) = 0u;
    ABSI16(r, 0x003Au, r->x) = 0u;
    ABSI16(r, 0x003Cu, r->x) = 0u;
    ABSI16(r, 0x003Eu, r->x) = 0u;
    ABSI16(r, 0x0040u, r->x) = 0u;
    ABSI16(r, 0x0042u, r->x) = 0u;
    ABSI16(r, 0x0044u, r->x) = 0u;
    ABSI16(r, 0x0046u, r->x) = 0u;
    ABSI16(r, 0x0048u, r->x) = 0u;
    ABSI16(r, 0x004Au, r->x) = 0u;
    ABSI16(r, 0x004Cu, r->x) = 0u;
    ABSI16(r, 0x004Eu, r->x) = 0u;
    ABSI16(r, 0x0050u, r->x) = 0u;
    ABSI16(r, 0x0052u, r->x) = 0u;
    ABSI16(r, 0x0054u, r->x) = 0u;
    ABSI16(r, 0x0056u, r->x) = 0u;
    ABSI16(r, 0x0058u, r->x) = 0u;
    ABSI16(r, 0x005Au, r->x) = 0u;
    ABSI16(r, 0x005Cu, r->x) = 0u;
    ABSI16(r, 0x005Eu, r->x) = 0u;
    ABSI16(r, 0x0060u, r->x) = 0u;
    ABSI16(r, 0x0062u, r->x) = 0u;
    ABSI16(r, 0x0064u, r->x) = 0u;
    ABSI16(r, 0x0066u, r->x) = 0u;
    ABSI16(r, 0x0068u, r->x) = 0u;
    ABSI16(r, 0x006Au, r->x) = 0u;
    ABSI16(r, 0x006Cu, r->x) = 0u;
    ABSI16(r, 0x006Eu, r->x) = 0u;
    ABSI16(r, 0x0070u, r->x) = 0u;
    ABSI16(r, 0x0072u, r->x) = 0u;
    ABSI16(r, 0x0074u, r->x) = 0u;
    ABSI16(r, 0x0076u, r->x) = 0u;
    ABSI16(r, 0x0078u, r->x) = 0u;
    ABSI16(r, 0x007Au, r->x) = 0u;
    ABSI16(r, 0x007Cu, r->x) = 0u;
    ABSI16(r, 0x007Eu, r->x) = 0u;
    ABSI16(r, 0x0080u, r->x) = 0u;
}
