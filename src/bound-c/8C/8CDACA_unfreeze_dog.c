/**
 * Routine: $8C:DACA (unfreeze_dog)
 * Bank: $8C (ROM Offset: $0CDACA)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_dp.h"
#include "soe_ram.h"

void entity_unfreeze_mobilize_bind(soe_regs r);   /* $8F:CD4D */

#define ENTITY_SELECT_BOY_BIT   0x0001u
#define ENTITY_SELECT_DOG_BIT   0x0002u
#define ENTITY_SELECT_CHILD_BIT 0x0008u


SOE_ENTRY_DB(unfreeze_characters, 0x8FCD4D)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(unfreeze_characters, 0x8CDADB, RTS)
{
    SOE_AT(0xDADB);
    DP16(r, 0x02u) = r->a;
    if ((r->a & 8u) != 0) {
        SOE_AT(0xDAE2);
        r->x = DP16(r, 0x7Eu);
        r->y = ABSI16(r, 0x000Du, r->x);
        soe_nz16(r, r->y);
        if (r->y != 0) {
            SOE_AT(0xDAE9);
            DP16(r, 0x4Cu) = r->y;
            entity_unfreeze_mobilize_bind(soe_pass(r));
            r->a = DP16(r, 0x02u);
            soe_nz16(r, r->a);
        }
    }
    SOE_AT(0xDAF1);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xDAF6);
        DP16(r, 0x4Cu) = 0x4E89u;
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        entity_unfreeze_mobilize_bind(soe_pass(r));
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
    }
    SOE_AT(0xDB01);
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) == 0) {
        SOE_AT(0xDB0F);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xDB06);
    DP16(r, 0x4Cu) = 0x4F37u;
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    entity_unfreeze_mobilize_bind(soe_pass(r));
    SOE_AT(0xDB0F);
    soe_carry(r, true);
}

SOE_ENTRY_DB(unfreeze_dog, 0x8CDADB)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(unfreeze_dog, 0x8CDACA, RTS)
{
    SOE_AT(0xDACA);
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_call_rts(0x8CDADBu, r);   /* unfreeze_characters */
}
