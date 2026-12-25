/*
 * $91:AB40 spell_duration_and_periodic_tick, RTS, 16-bit A, 16-bit X and Y.
 * Spell buff duration and periodic status effect tick.
 *
 * Ticks down remaining duration for temporary alchemy buffs (Defend, Speed, Atlas) and status ailments, clearing the
 * effect when the timer reaches zero.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(spell_duration_and_periodic_tick, 0x9080D2, 0x9081BD)

SOE_BIND(spell_duration_and_periodic_tick, 0x91AB40, RTS)
{
    uint16_t pushed;
    uint16_t saved_a;
    uint16_t io_value;
    uint16_t saved_a_2;
    uint16_t io_value_4;
    uint16_t saved_x;

    SOE_AT(0xAB40);
    if ((int16_t)ABSI16(r, 0x001Eu, r->y) >= 0) {
        SOE_AT(0xAB56);
        pushed = 0u;
        if (ABSI16(r, 0x001Cu, r->y) == 0) {
            SOE_AT(0xAB5E);
            pushed = 1u;
        }
        SOE_AT(0xAB62);
        r->a = ABSI16(r, 0x0022u, r->y);
        r->x = r->y;
        if (r->a != 0) {
            SOE_AT(0xAB68);
            soe_cmp16(r, r->a, 2u);
            if (r->a != 2u) {
                SOE_AT(0xAB6D);
                r->a--;
                ABSI16(r, 0x0022u, r->y) = r->a;
                soe_nz16(r, r->a);
            }
            SOE_AT(0xAB71);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        }
        SOE_AT(0xAB75);
        r->y = ABSI16(r, 0x002Cu, r->x);
        r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xAB7B, r);
            r->y = r->a;
            r->a = (uint16_t)(((ABSI16(r, 0x001Au, r->a) - DP16(r, 0x59u)) << 8 | (uint16_t)(ABSI16(r, 0x001Au, r->a) - DP16(r,
                0x59u)) >> 8) | 0x0051u);
            soe_io_write16(WRMPYA, (uint16_t)(r->a - ABSI16(r, 0x001Eu, r->x)));
            SOE_AT(0xAB90);
            r->a = soe_io_read16(RDMPYL);
            saved_a = r->a;
            SOE_PUSH(0xAB95, saved_a);
            r->a = (uint16_t)(((ABSI16(r, 0x0016u, r->x) - DP16(r, 0x59u)) << 8 | (uint16_t)(ABSI16(r, 0x0016u, r->x) - DP16(r,
                0x59u)) >> 8) | ABSI16(r, 0x001Eu, r->x));
            soe_io_write16(WRMPYA, r->a);
            io_value = soe_io_read16(RDMPYL);
            soe_io_write16(WRDIVL, (uint16_t)(saved_a + io_value));
            r->p |= SOE_M;
            soe_io_write8(WRDIVB, 0x51u);
            soe_set_a8(r, 0x51u);
            r->p &= (uint8_t)~SOE_M;
            DP16(r, 0x08u) = ABSI16(r, 0x001Au, r->x) >> 2;
            r->a = soe_io_read16(RDDIVL);
            DP16(r, 0x02u) = r->a;
            r->a = (uint16_t)(((ABSI16(r, 0x001Eu, r->y) ^ 0x7FFFu) >> 4) - 0x0800u + ABSI16(r, 0x001Cu, r->y) - DP16(r, 0x5Bu));
            soe_io_write16(WRMPYA, (uint16_t)(((r->a << 8 | r->a >> 8) | 0x0051u) - ABSI16(r, 0x001Eu, r->x)));
            SOE_AT(0xABE8);
            r->a = soe_io_read16(RDMPYL);
            saved_a_2 = r->a;
            SOE_PUSH(0xABED, saved_a_2);
            r->a = (uint16_t)(((ABSI16(r, 0x0018u, r->x) - DP16(r, 0x5Bu)) << 8 | (uint16_t)(ABSI16(r, 0x0018u, r->x) - DP16(r,
                0x5Bu)) >> 8) | ABSI16(r, 0x001Eu, r->x));
            soe_io_write16(WRMPYA, r->a);
            io_value_4 = soe_io_read16(RDMPYL);
            soe_io_write16(WRDIVL, (uint16_t)(saved_a_2 + io_value_4));
            r->p |= SOE_M;
            soe_io_write8(WRDIVB, 0x51u);
            soe_set_a8(r, 0x51u);
            r->p &= (uint8_t)~SOE_M;
            DP16(r, 0x06u) = 0x0030u;
            SOE_AT(0xAC17);
            r->a = soe_io_read16(RDDIVL);
            soe_carry(r, true);
            r->a = soe_sbc16(r, r->a, DP16(r, 0x08u));
            DP16(r, 0x04u) = r->a;
            saved_x = r->x;
            SOE_PUSH(0xAC20, saved_x);
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
            ABSI16(r, 0x002Cu, saved_x)++;
            ABSI16(r, 0x002Cu, saved_x)++;
            r->y = ABSI16(r, 0x002Cu, saved_x);
            r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
            r->x = saved_x;
            soe_nz16(r, r->a);
            if (r->a == 0) {
                break;
            }
            SOE_AT(0xAC34);
        }
        SOE_AT(0xAC37);
        ABSI16(r, 0x002Cu, r->x) = (uint16_t)(r->x + 0x002Eu);
        ABSI16(r, 0x001Eu, r->x)--;
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->x), ABSI16(r, 0x001Cu, r->x));
        ABSI16(r, 0x001Au, r->x) = r->a;
        ABSI16(r, 0x001Cu, r->x)--;
        r->a = pushed;
        r->y = r->x;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xAC56);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xAC53);
    }
    SOE_AT(0xAB45);
    ABSI16(r, 0x0022u, r->y)--;
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
