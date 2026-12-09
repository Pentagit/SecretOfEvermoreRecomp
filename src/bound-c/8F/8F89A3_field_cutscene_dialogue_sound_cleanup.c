/*
 * $8F:89A3 field_cutscene_dialogue_sound_cleanup (knowledge/routines/field_cutscene_dialogue_sound_cleanup.md), RTL,
 * 16-bit A, X, Y.
 *
 * The old name is wrong: this is the field HUD's frame step (no sound here). With DB = $7E, on the HUD flags $0B29:
 *   - bit 0 clear (HUD off): when bit 1 (drawn) is set, it is cleared and the HUD rows are blanked: DP $02..$08 =
 *     3, $18, $1C, 4 and $8C:AFE6, $8C:AFD0 (with DB = $8F);
 *   - else, for $2261 bit 1 and then bit 0: the word $0561 (bit 1) / $051D (bit 0) is $0B the first frame the bit is
 *     seen (flag 4 / 8 in $0B29 set by TSB, bit 1 cleared to redraw), else $13 / 3 (flag 4 / 8 cleared; when it was
 *     set, bit 1 cleared to redraw);
 *     bit 1 set by TSB: when it was clear, $8F:87FE redraws the meters;
 *     the charge gauge $8F:8A72 runs for $0F3E (the Boy) when it exists and $2261 bit 1 is 0, then for $0F40 (the
 *     Dog) when it exists and bit 0 is 0 (Y = the record).
 * Which of the two words is whose: $0561 goes with bit 1, which also gates the Boy's gauge, though its WRAM name says
 * Dog; not settled.
 * TSB and TRB set only Z (from A & the old value), as the asm's branches read it.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   field_cutscene_dialogue_sound_cleanup ($8F89A3) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  79 instructions (207 bytes)
 * - Compiled C ASM:   473 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      d27fed31582e3a12
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define HUD_ON          0x0001u
#define HUD_DRAWN       0x0002u
#define HUD_SEEN_1      0x0004u   /* $0B29: $2261 bit 1 seen */
#define HUD_SEEN_0      0x0008u   /* $0B29: $2261 bit 0 seen */
#define PARTY_FLAG_1    0x0002u   /* $2261: gates $0561 and the Boy's gauge */
#define PARTY_FLAG_0    0x0001u   /* $2261: gates $051D and the Dog's gauge */
#define METER_FIRST     0x000Bu
#define METER_OFF_1     0x0013u
#define METER_OFF_0     0x0003u

static uint16_t lda(soe_regs r, uint16_t v)
{
    r->a = v;
    soe_nz16(r, v);
    return v;
}

/** LDA #bits; TSB $0B29: true when one of them was set already (Z clear). */
static bool tsb_hud(soe_regs r, uint16_t bits)
{
    uint16_t old = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);

    lda(r, bits);
    ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) = (uint16_t)(old | bits);
    r->p = (uint8_t)((r->p & ~SOE_Z) | ((old & bits) == 0 ? SOE_Z : 0));
    return (old & bits) != 0;
}

/** LDA #bits; TRB $0B29: true when one of them was set (Z clear). */
static bool trb_hud(soe_regs r, uint16_t bits)
{
    uint16_t old = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);

    lda(r, bits);
    ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) = (uint16_t)(old & (uint16_t)~bits);
    r->p = (uint8_t)((r->p & ~SOE_Z) | ((old & bits) == 0 ? SOE_Z : 0));
    return (old & bits) != 0;
}

SOE_BIND(field_cutscene_dialogue_sound_cleanup, 0x8F89A3, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t a, member;

    SOE_AT(0x89A3);
    r->db = 0x7E;                                            /* PHB; PEA $7E7E; PLB; PLB */
    a = lda(r, ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR));
    soe_bit_imm(r, a, HUD_ON);
    if (!(a & HUD_ON)) {
        /* $8A4A: the HUD is off */
        SOE_AT(0x89B1);
        a = lda(r, (uint16_t)(a & HUD_DRAWN));
        if (a == 0) { SOE_AT(0x8A48); goto out; }
        SOE_AT(0x8A4F);
        trb_hud(r, a);
        r->db = 0x8F;                                        /* PHK; PLB */
        soe_nz8(r, 0x8F);
        DP16(r, 0x02) = 0x0003;
        DP16(r, 0x04) = 0x0018;
        DP16(r, 0x06) = 0x001C;
        DP16(r, 0x08) = lda(r, 0x0004);
        soe_call_rtl(0x8CAFE6u, r);                          /* mode7_stream_dialogue_window_rows (its own I/O under DB $8F) */
        soe_call_rtl(0x8CAFD0u, r);                          /* dialogue_window_vram_blit_fullscreen */
        goto out;
    }
    SOE_AT(0x89B4);

    /* $2261 bit 1: $0561 */
    a = lda(r, ABS16(r, CHARM_FLAGS_ADDR));
    soe_bit_imm(r, a, PARTY_FLAG_1);
    if (a & PARTY_FLAG_1) {
        SOE_AT(0x89BC);
        if (tsb_hud(r, HUD_SEEN_1)) { SOE_AT(0x89E6); }
        else {
            SOE_AT(0x89C4);
            ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR) = lda(r, METER_FIRST);
            trb_hud(r, HUD_DRAWN);
        }
    } else {
        SOE_AT(0x89D2);
        ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR) = lda(r, METER_OFF_1);
        if (!trb_hud(r, HUD_SEEN_1)) { SOE_AT(0x89E6); }
        else { SOE_AT(0x89E0); trb_hud(r, HUD_DRAWN); }
    }

    /* $2261 bit 0: $051D */
    a = lda(r, ABS16(r, CHARM_FLAGS_ADDR));
    soe_bit_imm(r, a, PARTY_FLAG_0);
    if (a & PARTY_FLAG_0) {
        SOE_AT(0x89EE);
        if (tsb_hud(r, HUD_SEEN_0)) { SOE_AT(0x8A18); }
        else {
            SOE_AT(0x89F6);
            trb_hud(r, HUD_DRAWN);
            ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR) = lda(r, METER_FIRST);
        }
    } else {
        SOE_AT(0x8A04);
        ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR) = lda(r, METER_OFF_0);
        if (!trb_hud(r, HUD_SEEN_0)) { SOE_AT(0x8A18); }
        else { SOE_AT(0x8A12); trb_hud(r, HUD_DRAWN); }
    }

    /* redraw */
    if (tsb_hud(r, HUD_DRAWN)) { SOE_AT(0x8A24); }
    else {
        SOE_AT(0x8A20);
        soe_call_rtl(0x8F87FEu, r);                          /* field_hud_meters_refresh_and_reactivate */
    }

    /* the charge gauges */
    member = ABS16(r, ENTITY_PTR_BOY_ADDR);
    r->y = member;
    soe_nz16(r, member);
    if (member == 0) { SOE_AT(0x8A36); }
    else {
        SOE_AT(0x8A29);
        a = lda(r, (uint16_t)(PARTY_FLAG_1 & LONG16(0x7E0000u | CHARM_FLAGS_ADDR)));
        if (a != 0) { SOE_AT(0x8A36); }
        else { SOE_AT(0x8A32); soe_call_rtl(0x8F8A72u, r); }  /* the charge gauge */
    }
    member = ABS16(r, ENTITY_PTR_DOG_ADDR);
    r->y = member;
    soe_nz16(r, member);
    if (member == 0) { SOE_AT(0x8A48); }
    else {
        SOE_AT(0x8A3B);
        a = lda(r, (uint16_t)(PARTY_FLAG_0 & LONG16(0x7E0000u | CHARM_FLAGS_ADDR)));
        if (a != 0) { SOE_AT(0x8A48); }
        else { SOE_AT(0x8A44); soe_call_rtl(0x8F8A72u, r); }
    }

out:
    r->db = caller_db;                                       /* PLB */
    soe_nz8(r, caller_db);
}

/* DB is $7E before every DB-relative access (PEA $7E7E at the entry); the later PHK; PLB is followed by none. */
SOE_DB_GATE(field_cutscene_dialogue_sound_cleanup) { (void)r; return true; }
