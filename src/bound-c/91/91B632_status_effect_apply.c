/*
 * $91:B632 status_effect_apply, RTL, 16-bit A, 16-bit X and Y.
 * Status Effect Applicator & Slot Arbitrator.
 *
 * Core routine applying a beneficial buff or harmful ailment to an entity: - Scans the 4 entity status slots (`+$46`,
 * `+$4C`, `+$52`, `+$58`). - Refreshes matching active status duration if already present. - Allocates first empty slot
 * (`$FFFF`). - If full, evicts oldest non-recent buff. The vanilla code at `$91:B7FA` famously misidentified the slot
 * ID, causing the permanent 5-status buff stacking bug. Full clean C decompilation:
 * `docs/disassembly/combat/status-effects.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(status_effect_apply)

SOE_BIND(status_effect_apply, 0x91B632, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xB632);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x02u) = r->x;
    DP16(r, 0x16u) = 0u;
    RAM16(STATUS_EFFECTS_FRAME_COUNTER_ADDR) = 1u;
    r->a = r->d;
    soe_cmp16(r, RAM16(0x0046u + r->y), 0xFFFFu);
    if (RAM16(0x0046u + r->y) == 0xFFFFu) {
        SOE_AT(0xB652);
        r->a |= 0x0010u;
    } else {
        SOE_AT(0xB64B);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xB64D);
            r->a |= 0x0100u;
        }
    }
    SOE_AT(0xB655);
    soe_cmp16(r, RAM16(0x004Cu + r->y), 0xFFFFu);
    if (RAM16(0x004Cu + r->y) == 0xFFFFu) {
        SOE_AT(0xB664);
        r->a |= 0x0020u;
    } else {
        SOE_AT(0xB65D);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xB65F);
            r->a |= 0x0200u;
        }
    }
    SOE_AT(0xB667);
    soe_cmp16(r, RAM16(0x0052u + r->y), 0xFFFFu);
    if (RAM16(0x0052u + r->y) == 0xFFFFu) {
        SOE_AT(0xB676);
        r->a |= 0x0040u;
    } else {
        SOE_AT(0xB66F);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xB671);
            r->a |= 0x0400u;
        }
    }
    SOE_AT(0xB679);
    r->x = RAM16(0x0058u + r->y);
    soe_cmp16(r, r->x, 0xFFFFu);
    if (r->x == 0xFFFFu) {
        SOE_AT(0xB688);
        r->a |= 0x0080u;
    } else {
        SOE_AT(0xB681);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xB683);
            r->a |= 0x0800u;
        }
    }
    SOE_AT(0xB68B);
    DP16(r, 0x16u) = r->a;
    r->a = RAM16(0x0046u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB695);
        r->a &= 0x7FFFu;
        r->x = r->a;
        SOE_LOAD(0xB698, r->x);
        if (r->a == DP16(r, 0x02u)) {
            SOE_AT(0xB69D);
            DP16(r, 0x16u) |= 1u;
        }
        SOE_AT(0xB6A4);
        r->a = ROM16(0x91AE37u + r->x);
        if (r->a != 2u) {
            SOE_AT(0xB6AD);
            DP16(r, 0x16u) |= 0x1000u;
        }
    }
    SOE_AT(0xB6B4);
    r->a = RAM16(0x004Cu + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB6BC);
        r->a &= 0x7FFFu;
        r->x = r->a;
        SOE_LOAD(0xB6BF, r->x);
        if (r->a == DP16(r, 0x02u)) {
            SOE_AT(0xB6C4);
            DP16(r, 0x16u) |= 2u;
        }
        SOE_AT(0xB6CB);
        r->a = ROM16(0x91AE37u + r->x);
        if (r->a != 2u) {
            SOE_AT(0xB6D4);
            DP16(r, 0x16u) |= 0x2000u;
        }
    }
    SOE_AT(0xB6DB);
    r->a = RAM16(0x0052u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB6E3);
        r->a &= 0x7FFFu;
        r->x = r->a;
        SOE_LOAD(0xB6E6, r->x);
        if (r->a == DP16(r, 0x02u)) {
            SOE_AT(0xB6EB);
            DP16(r, 0x16u) |= 4u;
        }
        SOE_AT(0xB6F2);
        r->a = ROM16(0x91AE37u + r->x);
        if (r->a != 2u) {
            SOE_AT(0xB6FB);
            DP16(r, 0x16u) |= 0x4000u;
        }
    }
    SOE_AT(0xB702);
    r->a = RAM16(0x0058u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB70A);
        r->a &= 0x7FFFu;
        r->x = r->a;
        SOE_LOAD(0xB70D, r->x);
        if (r->a == DP16(r, 0x02u)) {
            SOE_AT(0xB712);
            DP16(r, 0x16u) |= 8u;
        }
        SOE_AT(0xB719);
        r->a = ROM16(0x91AE37u + r->x);
        if (r->a != 2u) {
            SOE_AT(0xB722);
            DP16(r, 0x16u) |= 0x8000u;
        }
    }
    SOE_AT(0xB729);
    if (((DP16(r, 0x16u) & 0x1001u) ^ 0x1001u) != 0) {
        SOE_AT(0xB736);
        if (((DP16(r, 0x16u) & 0x2002u) ^ 0x2002u) != 0) {
            SOE_AT(0xB743);
            if (((DP16(r, 0x16u) & 0x4004u) ^ 0x4004u) != 0) {
                SOE_AT(0xB750);
                if (((DP16(r, 0x16u) & 0x8008u) ^ 0x8008u) != 0) {
                    SOE_AT(0xB75D);
                    r->x = DP16(r, 0x02u);
                    SOE_LOAD(0xB75D, r->x);
                    r->a = ROM16(0x91AE37u + r->x);
                    if (r->a == 2u) {
                        SOE_AT(0xB768);
                        r->a = DP16(r, 0x16u) & 0xF0FFu;
                        DP16(r, 0x18u) = r->a;
                        if (((r->a & 1u) ^ 1u) == 0) {
                            SOE_AT(0xB777);
                            goto at_B815;
                        }
                        SOE_AT(0xB77A);
                        if (((DP16(r, 0x18u) & 2u) ^ 2u) == 0) {
                            SOE_AT(0xB784);
                            goto at_B81F;
                        }
                        SOE_AT(0xB787);
                        if (((DP16(r, 0x18u) & 4u) ^ 4u) == 0) {
                            SOE_AT(0xB791);
                            goto at_B829;
                        }
                        SOE_AT(0xB794);
                        if (((DP16(r, 0x18u) & 8u) ^ 8u) == 0) {
                            SOE_AT(0xB79E);
                            goto at_B834;
                        }
                    }
                    SOE_AT(0xB7A1);
                    r->a = DP16(r, 0x16u);
                    if ((r->a & 0x0010u) != 0) {
                        SOE_AT(0xB7A8);
                        goto at_B83F;
                    }
                    SOE_AT(0xB7AB);
                    if ((r->a & 0x0020u) != 0) {
                        SOE_AT(0xB7B0);
                        goto at_B899;
                    }
                    SOE_AT(0xB7B3);
                    if ((r->a & 0x0040u) != 0) {
                        SOE_AT(0xB7B8);
                        goto at_B8F3;
                    }
                    SOE_AT(0xB7BB);
                    if ((r->a & 0x0080u) != 0) {
                        SOE_AT(0xB7C0);
                        goto at_B94D;
                    }
                    SOE_AT(0xB7C3);
                    if (((DP16(r, 0x16u) & 0x1100u) ^ 0x1100u) == 0) {
                        SOE_AT(0xB7CD);
                        goto at_B815;
                    }
                    SOE_AT(0xB7D0);
                    if (((DP16(r, 0x16u) & 0x2200u) ^ 0x2200u) == 0) {
                        SOE_AT(0xB7DA);
                        goto at_B81F;
                    }
                    SOE_AT(0xB7DD);
                    if (((DP16(r, 0x16u) & 0x4400u) ^ 0x4400u) == 0) {
                        SOE_AT(0xB7E7);
                        goto at_B829;
                    }
                    SOE_AT(0xB7EA);
                    r->a = (DP16(r, 0x16u) & 0x8800u) ^ 0x8800u;
                    if (r->a != 0) {
                        SOE_AT(0xB7F7);
                        r->db = caller_db;
                        soe_nz8(r, caller_db);
                        soe_carry(r, false);
                        return;
                    }
                    SOE_AT(0xB7F4);
                } else {
                    SOE_AT(0xB75A);
                }
            at_B834:
                SOE_AT(0xB834);
                soe_carry(r, false);
                r->a = soe_adc16(r, r->y, 0x005Au);
                soe_call_rts(0x91B7FAu, r);   /* indirect_action_vector_dispatch_with_lock */
            at_B94D:
                SOE_AT(0xB94D);
                RAM16(0x0058u + r->y) = DP16(r, 0x02u) | 0x8000u;
                RAM16(0x005Au + r->y) = r->d;
                RAM16(0x005Cu + r->y) = r->d;
                r->a = RAM16(0x004Cu + r->y);
                if (r->a != 0xFFFFu) {
                    SOE_AT(0xB964);
                    RAM16(0x004Cu + r->y) = r->a & 0x7FFFu;
                }
                SOE_AT(0xB96A);
                r->a = RAM16(0x0052u + r->y);
                if (r->a != 0xFFFFu) {
                    SOE_AT(0xB972);
                    RAM16(0x0052u + r->y) = r->a & 0x7FFFu;
                }
                SOE_AT(0xB978);
                r->a = RAM16(0x0046u + r->y);
                if (r->a != 0xFFFFu) {
                    SOE_AT(0xB980);
                    r->a &= 0x7FFFu;
                    RAM16(0x0046u + r->y) = r->a;
                }
                SOE_AT(0xB986);
                soe_cmp16(r, r->y, RAM16(ENTITY_PTR_BOY_ADDR));
                if (r->y != RAM16(ENTITY_PTR_BOY_ADDR)) {
                    SOE_AT(0xB98B);
                    soe_cmp16(r, r->y, RAM16(ENTITY_PTR_DOG_ADDR));
                    if (r->y != RAM16(ENTITY_PTR_DOG_ADDR)) {
                        SOE_AT(0xB990);
                        SOE_AT(0xB9A4);
                        r->db = caller_db;
                        soe_nz8(r, caller_db);
                        soe_carry(r, true);
                        return;
                    }
                }
                SOE_AT(0xB992);
                r->x = RAM16(0x0058u + r->y) & 0x7FFFu;
                SOE_LOAD(0xB998, r->x);
                r->a = ROM16(0x91AE35u + r->x);
                if (r->a == 0) {
                    SOE_AT(0xB9A4);
                    r->db = caller_db;
                    soe_nz8(r, caller_db);
                    soe_carry(r, true);
                    return;
                }
                SOE_AT(0xB99F);
                r->x = r->y;
                soe_nz16(r, r->x);
                soe_call_rtl(0x90C9ABu, r);   /* dp_offset_or_mask_at_x_plus_9a */
                SOE_AT(0xB9A4);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                soe_carry(r, true);
                return;
            }
            SOE_AT(0xB74D);
        at_B829:
            SOE_AT(0xB829);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0054u);
            soe_call_rts(0x91B7FAu, r);   /* indirect_action_vector_dispatch_with_lock */
        at_B8F3:
            SOE_AT(0xB8F3);
            RAM16(0x0052u + r->y) = DP16(r, 0x02u) | 0x8000u;
            RAM16(0x0054u + r->y) = r->d;
            RAM16(0x0056u + r->y) = r->d;
            r->a = RAM16(0x004Cu + r->y);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xB90A);
                RAM16(0x004Cu + r->y) = r->a & 0x7FFFu;
            }
            SOE_AT(0xB910);
            r->a = RAM16(0x0046u + r->y);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xB918);
                RAM16(0x0046u + r->y) = r->a & 0x7FFFu;
            }
            SOE_AT(0xB91E);
            r->a = RAM16(0x0058u + r->y);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xB926);
                r->a &= 0x7FFFu;
                RAM16(0x0058u + r->y) = r->a;
            }
            SOE_AT(0xB92C);
            soe_cmp16(r, r->y, RAM16(ENTITY_PTR_BOY_ADDR));
            if (r->y != RAM16(ENTITY_PTR_BOY_ADDR)) {
                SOE_AT(0xB931);
                soe_cmp16(r, r->y, RAM16(ENTITY_PTR_DOG_ADDR));
                if (r->y != RAM16(ENTITY_PTR_DOG_ADDR)) {
                    SOE_AT(0xB936);
                    SOE_AT(0xB94A);
                    r->db = caller_db;
                    soe_nz8(r, caller_db);
                    soe_carry(r, true);
                    return;
                }
            }
            SOE_AT(0xB938);
            r->x = RAM16(0x0052u + r->y) & 0x7FFFu;
            SOE_LOAD(0xB93E, r->x);
            r->a = ROM16(0x91AE35u + r->x);
            if (r->a == 0) {
                SOE_AT(0xB94A);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                soe_carry(r, true);
                return;
            }
            SOE_AT(0xB945);
            r->x = r->y;
            soe_nz16(r, r->x);
            soe_call_rtl(0x90C9ABu, r);   /* dp_offset_or_mask_at_x_plus_9a */
            SOE_AT(0xB94A);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xB740);
    at_B81F:
        SOE_AT(0xB81F);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x004Eu);
        soe_call_rts(0x91B7FAu, r);   /* indirect_action_vector_dispatch_with_lock */
    at_B899:
        SOE_AT(0xB899);
        RAM16(0x004Cu + r->y) = DP16(r, 0x02u) | 0x8000u;
        RAM16(0x004Eu + r->y) = r->d;
        RAM16(0x0050u + r->y) = r->d;
        r->a = RAM16(0x0046u + r->y);
        if (r->a != 0xFFFFu) {
            SOE_AT(0xB8B0);
            RAM16(0x0046u + r->y) = r->a & 0x7FFFu;
        }
        SOE_AT(0xB8B6);
        r->a = RAM16(0x0052u + r->y);
        if (r->a != 0xFFFFu) {
            SOE_AT(0xB8BE);
            RAM16(0x0052u + r->y) = r->a & 0x7FFFu;
        }
        SOE_AT(0xB8C4);
        r->a = RAM16(0x0058u + r->y);
        if (r->a != 0xFFFFu) {
            SOE_AT(0xB8CC);
            r->a &= 0x7FFFu;
            RAM16(0x0058u + r->y) = r->a;
        }
        SOE_AT(0xB8D2);
        soe_cmp16(r, r->y, RAM16(ENTITY_PTR_BOY_ADDR));
        if (r->y != RAM16(ENTITY_PTR_BOY_ADDR)) {
            SOE_AT(0xB8D7);
            soe_cmp16(r, r->y, RAM16(ENTITY_PTR_DOG_ADDR));
            if (r->y != RAM16(ENTITY_PTR_DOG_ADDR)) {
                SOE_AT(0xB8DC);
                SOE_AT(0xB8F0);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                soe_carry(r, true);
                return;
            }
        }
        SOE_AT(0xB8DE);
        r->x = RAM16(0x004Cu + r->y) & 0x7FFFu;
        SOE_LOAD(0xB8E4, r->x);
        r->a = ROM16(0x91AE35u + r->x);
        if (r->a == 0) {
            SOE_AT(0xB8F0);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xB8EB);
        r->x = r->y;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90C9ABu, r);   /* dp_offset_or_mask_at_x_plus_9a */
        SOE_AT(0xB8F0);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB733);
at_B815:
    SOE_AT(0xB815);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x0048u);
    soe_call_rts(0x91B7FAu, r);   /* indirect_action_vector_dispatch_with_lock */
at_B83F:
    SOE_AT(0xB83F);
    RAM16(0x0046u + r->y) = DP16(r, 0x02u) | 0x8000u;
    RAM16(0x0048u + r->y) = r->d;
    RAM16(0x004Au + r->y) = r->d;
    r->a = RAM16(0x004Cu + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB856);
        RAM16(0x004Cu + r->y) = r->a & 0x7FFFu;
    }
    SOE_AT(0xB85C);
    r->a = RAM16(0x0052u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB864);
        RAM16(0x0052u + r->y) = r->a & 0x7FFFu;
    }
    SOE_AT(0xB86A);
    r->a = RAM16(0x0058u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xB872);
        r->a &= 0x7FFFu;
        RAM16(0x0058u + r->y) = r->a;
    }
    SOE_AT(0xB878);
    soe_cmp16(r, r->y, RAM16(ENTITY_PTR_BOY_ADDR));
    if (r->y != RAM16(ENTITY_PTR_BOY_ADDR)) {
        SOE_AT(0xB87D);
        soe_cmp16(r, r->y, RAM16(ENTITY_PTR_DOG_ADDR));
        if (r->y != RAM16(ENTITY_PTR_DOG_ADDR)) {
            SOE_AT(0xB882);
            SOE_AT(0xB896);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_carry(r, true);
            return;
        }
    }
    SOE_AT(0xB884);
    r->x = RAM16(0x0046u + r->y) & 0x7FFFu;
    SOE_LOAD(0xB88A, r->x);
    r->a = ROM16(0x91AE35u + r->x);
    if (r->a == 0) {
        SOE_AT(0xB896);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB891);
    r->x = r->y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90C9ABu, r);   /* dp_offset_or_mask_at_x_plus_9a */
    SOE_AT(0xB896);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
