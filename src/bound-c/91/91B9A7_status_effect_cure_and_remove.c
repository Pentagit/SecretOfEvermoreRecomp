/*
 * $91:B9A7 status_effect_cure_and_remove, RTL, 16-bit A, 16-bit X and Y.
 * Status condition cure and debuff flag remover.
 *
 * Core status condition removal routine. Clears active status ailment flags on the target character or companion,
 * restoring standard palette shading and movement animations.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_apply_palette_slot_bind(soe_regs r);   /* $90:CDDC */

SOE_OWN_DB(status_effect_cure_and_remove)

SOE_BIND(status_effect_cure_and_remove, 0x91B9A7, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    bool kept;

    SOE_AT(0xB9A7);
    caller_db = r->db;
    r->db = 0x7Eu;
    kept = r->p & SOE_C;
    soe_nz8(r, 0x7Eu);
    if (!kept) {
        SOE_AT(0xB9B2);
        DP16(r, 0x12u) = r->x;
        DP16(r, 0x02u) = 0u;
        soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
        r->a = RAM16(0x0046u + r->y);
        soe_cmp16(r, r->a, 0xFFFFu);
        if (r->a != 0xFFFFu) {
            SOE_AT(0xB9C1);
            r->a &= 0x7FFFu;
            soe_cmp16(r, r->a, DP16(r, 0x12u));
            if (r->a == DP16(r, 0x12u)) {
                SOE_AT(0xB9C8);
                DP16(r, 0x02u)++;
                RAM16(0x0046u + r->y) = 0xFFFFu;
                RAM16(0x0048u + r->y) = r->d;
                RAM16(0x004Au + r->y) = r->d;
            }
        }
        SOE_AT(0xB9D7);
        if (DP16(r, 0x02u) == 0) {
            SOE_AT(0xB9DB);
            r->a = RAM16(0x004Cu + r->y);
            soe_cmp16(r, r->a, 0xFFFFu);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xB9E3);
                r->a &= 0x7FFFu;
                soe_cmp16(r, r->a, DP16(r, 0x12u));
                if (r->a == DP16(r, 0x12u)) {
                    SOE_AT(0xB9EA);
                    DP16(r, 0x02u)++;
                    RAM16(0x004Cu + r->y) = 0xFFFFu;
                    RAM16(0x004Eu + r->y) = r->d;
                    RAM16(0x0050u + r->y) = r->d;
                }
            }
        }
        SOE_AT(0xB9F9);
        if (DP16(r, 0x02u) == 0) {
            SOE_AT(0xB9FD);
            r->a = RAM16(0x0052u + r->y);
            soe_cmp16(r, r->a, 0xFFFFu);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xBA05);
                r->a &= 0x7FFFu;
                soe_cmp16(r, r->a, DP16(r, 0x12u));
                if (r->a == DP16(r, 0x12u)) {
                    SOE_AT(0xBA0C);
                    DP16(r, 0x02u)++;
                    RAM16(0x0052u + r->y) = 0xFFFFu;
                    RAM16(0x0054u + r->y) = r->d;
                    RAM16(0x0056u + r->y) = r->d;
                }
            }
        }
        SOE_AT(0xBA1B);
        if (DP16(r, 0x02u) == 0) {
            SOE_AT(0xBA1F);
            r->a = RAM16(0x0058u + r->y);
            soe_cmp16(r, r->a, 0xFFFFu);
            if (r->a != 0xFFFFu) {
                SOE_AT(0xBA27);
                r->a &= 0x7FFFu;
                soe_cmp16(r, r->a, DP16(r, 0x12u));
                if (r->a == DP16(r, 0x12u)) {
                    SOE_AT(0xBA2E);
                    DP16(r, 0x02u)++;
                    RAM16(0x0058u + r->y) = 0xFFFFu;
                    RAM16(0x005Au + r->y) = r->d;
                    RAM16(0x005Cu + r->y) = r->d;
                }
            }
        }
        SOE_AT(0xBA3D);
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xBA44);
            saved_y = r->y;
            SOE_PUSH(0xBA44, saved_y);
            entity_apply_palette_slot_bind(soe_pass(r));
            r->db = caller_db;
            r->y = saved_y;
            soe_nz8(r, caller_db);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xBA41);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB9AF);
    SOE_AT(0xBA4D);
    DP16(r, 0x12u) = 0u;
    r->a = RAM16(0x0046u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBA57);
        r->x = r->a & 0x7FFFu;
        SOE_LOAD(0xBA5A, r->x);
        r->a = ROM16(0x91AE37u + r->x) & 0x00FFu;
        soe_cmp16(r, r->a, 2u);
        if (r->a == 2u) {
            SOE_AT(0xBA67);
            soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
            RAM16(0x0046u + r->y) = 0xFFFFu;
            RAM16(0x0048u + r->y) = r->d;
            RAM16(0x004Au + r->y) = r->d;
            DP16(r, 0x12u)++;
        }
    }
    SOE_AT(0xBA79);
    r->a = RAM16(0x004Cu + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBA81);
        r->x = r->a & 0x7FFFu;
        SOE_LOAD(0xBA84, r->x);
        r->a = ROM16(0x91AE37u + r->x) & 0x00FFu;
        soe_cmp16(r, r->a, 2u);
        if (r->a == 2u) {
            SOE_AT(0xBA91);
            soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
            RAM16(0x004Cu + r->y) = 0xFFFFu;
            RAM16(0x004Eu + r->y) = r->d;
            RAM16(0x0050u + r->y) = r->d;
            DP16(r, 0x12u)++;
        }
    }
    SOE_AT(0xBAA3);
    r->a = RAM16(0x0052u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBAAB);
        r->x = r->a & 0x7FFFu;
        SOE_LOAD(0xBAAE, r->x);
        r->a = ROM16(0x91AE37u + r->x) & 0x00FFu;
        soe_cmp16(r, r->a, 2u);
        if (r->a == 2u) {
            SOE_AT(0xBABB);
            soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
            RAM16(0x0052u + r->y) = 0xFFFFu;
            RAM16(0x0054u + r->y) = r->d;
            RAM16(0x0056u + r->y) = r->d;
            DP16(r, 0x12u)++;
        }
    }
    SOE_AT(0xBACD);
    r->a = RAM16(0x0058u + r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBAD5);
        r->x = r->a & 0x7FFFu;
        SOE_LOAD(0xBAD8, r->x);
        r->a = ROM16(0x91AE37u + r->x) & 0x00FFu;
        soe_cmp16(r, r->a, 2u);
        if (r->a == 2u) {
            SOE_AT(0xBAE5);
            soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
            RAM16(0x0058u + r->y) = 0xFFFFu;
            RAM16(0x005Au + r->y) = r->d;
            RAM16(0x005Cu + r->y) = r->d;
            DP16(r, 0x12u)++;
        }
    }
    SOE_AT(0xBAF7);
    r->a = DP16(r, 0x12u);
    if (r->a != 0) {
        SOE_AT(0xBAFE);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xBAFB);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, false);
}
