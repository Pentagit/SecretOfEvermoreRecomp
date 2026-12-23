/*
 * $8F:946B combat_player_charge_attack_gauge_tick
 * (knowledge/routines/combat_player_charge_attack_gauge_tick.md), RTL, 16-bit A, X, Y.
 *
 * Checks DOG_FORM_REQUEST ($7E:2443); if non-zero, tail-jumps into dog_load_form ($8F:9471)
 * to apply the requested dog form. Otherwise returns.
 */
#include "soe.h"
#include "soe_ram.h"

#define DOG_FORM_REQUEST_ADDR 0x2443u

SOE_BIND(combat_player_charge_attack_gauge_tick, 0x8F946B, RTL)
{
    SOE_AT(0x946B);
    uint16_t form = ABS16(r, DOG_FORM_REQUEST_ADDR);
    r->x = form;
    soe_nz16(r, form);
    if (form != 0u) {
        SOE_AT(0x9471);
        soe_call_rtl(0x8F9471u, r);
        return;
    }
}
