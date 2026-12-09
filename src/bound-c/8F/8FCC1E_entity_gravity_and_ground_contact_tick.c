/*
 * $8F:CC1E entity_gravity_and_ground_contact_tick (knowledge/routines/entity_gravity_and_ground_contact_tick.md), RTL,
 * 16-bit A, X, Y. The name is old: the routine is the front of an entity's tick, no gravity in it.
 *
 * Y = the entity record. In order:
 *   1. latches the flag words +$10 (to $0EB6), +$12 (to $0EB8), clears +$10 bit 11 and +$12 bits 0-2, and sets +$64 to
 *      5, or to D (0 in the game) when +$12 bit 12 is set;
 *   2. charges the meter +$2E (piece $8F:CC40 entity_tick_charge_and_ai, $8F:CC5D recharge_entity_stamina): a dead
 *      entity's is set to 0; a living one whose mode +$16 has neither bit $10 nor $08 gains the character record's +$2E
 *      up to $400; reaching $400 as the camera's actor sets $0B47 = $0F (the full-charge sound);
 *   3. the Boy or Dog that is not the camera's actor charges past $400 by its stats' speed - 3, up to the cap its AI
 *      setting ($0B0B Boy, $0B0F Dog) picks from $8F:DDB3;
 *   4. when +$10 bit 6 was set, returns. Else latches +$14 (to $0EBA) and clears its bit 10, and forgets the target
 *      +$80 when that entity's mode +$16 lost bit 4 (writes D);
 *   5. +$6C bit 15 clear: +$6C goes to DP $4E, $8F:9C15 (entity_set_flag_0800_target_lock) runs, and the tick ends in
 *      the walk animation ($90:824B) or, with +$14 bit 11, $90:8279;
 *      +$10 bit 0 or 5 set: ends in the default action animation ($90:828E);
 *      a party member (Y < $4E89) with any of +$14 bits 12-15: ends in $8F:D2DA;
 *      else the behaviour: DP $5D..$5F = the animation pointer +$00..+$02, A = its first byte, X = the character
 *      record's behaviour (+$03), JMP ($CBE0,x) (ai_behaviour_table).
 *
 * The tails end the routine (their RTL returns to this one's caller): the C does nothing after them.
 * Leaves (when it returns itself, +$10 bit 6) A = the latched +$10, N from it, Z clear.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_gravity_and_ground_contact_tick ($8FCC1E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  156 instructions (416 bytes)
 * - Compiled C ASM:   1081 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      73e2eb0cc6c96673
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void entity_start_default_action_anim_bind(soe_regs r);
void entity_anim_set_walk_bind(soe_regs r);
void sub_908279_bind(soe_regs r);

#define AI_BEHAVIOUR_TABLE               0xCBE0u     /* bank $8F: JMP ($CBE0,x), x = the record's behaviour */
#define CHARGE_CAP_TABLE                 0x8FDDB3u   /* the charge caps by AI setting (word, index = setting) */

#define CHARACTER_RECORD_BANK_BASE       0x8E0000u   /* character records: bank $8E, +$60 is the offset */
#define CHARACTER_BEHAVIOUR_OFF          0x03u
#define CHARACTER_CHARGE_SPEED_OFF       0x2Eu

#define ENTITY_RECORD_COUNTDOWN_OFF      0x64u       /* set to 5 (or D) each tick */
#define ENTITY_RECORD_AI_LINK_OFF        0x6Cu       /* bit 15 clear: a target to lock (to DP $4E) */
#define ENTITY_RECORD_TARGET_OFF         0x80u

#define BOY_AI_SETTING_ADDR              0x0B0Bu     /* index into the cap table */
#define DOG_AI_SETTING_ADDR              0x0B0Fu
#define BOY_CHARGE_SPEED_ADDR            0x0A54u
#define DOG_CHARGE_SPEED_ADDR            0x0A9Eu
#define FULL_CHARGE_SOUND_ADDR           WEAPON_CHARGE_PERCENTAGE_ADDR   /* $0B47 = $0F when the actor's meter fills */

#define CHARGE_FULL                      0x0400u
#define DP_ANIM_PTR                      0x5D

/* abs,y on the entity record */
#define REC16(off) ABSI16(r, (off), y)

/*
 * The Boy's or Dog's charge past full while the player does not control it (from $8F:CC86 or $8F:CCAE).
 * @return nothing; the walk's marks for the exits are here ($CCD4 on the taken exits, $CCA9 / $CCD1 on the BMI).
 */
static inline void ally_overcharge(soe_regs r, bool dog)
{
    uint16_t charge_addr = dog ? ENTITY_COMPANION_DOG_ADDR + ENTITY_RECORD_STAMINA_OFF
                               : ENTITY_PLAYER_BOY_ADDR + ENTITY_RECORD_STAMINA_OFF;
    uint16_t a = ABS16(r, charge_addr), x, cap;

    soe_cmp16(r, a, CHARGE_FULL);
    if (r->p & SOE_N) {
        SOE_AT(0xCCD4);
        r->a = a;
        return;
    }
    if (dog) SOE_AT(0xCCB6); else SOE_AT(0xCC8E);           /* a later branch shares $CCD4 */
    x = ABS16(r, dog ? DOG_AI_SETTING_ADDR : BOY_AI_SETTING_ADDR);
    r->x = x;
    cap = LONG16(CHARGE_CAP_TABLE + x);
    soe_cmp16(r, a, cap);
    if (!(r->p & SOE_N)) {
        SOE_AT(0xCCD4);
        r->a = a;
        return;
    }
    if (dog) SOE_AT(0xCCBF); else SOE_AT(0xCC97);
    soe_carry(r, false);
    a = soe_adc16(r, a, ABS16(r, dog ? DOG_CHARGE_SPEED_ADDR : BOY_CHARGE_SPEED_ADDR));
    soe_carry(r, false);
    a = soe_adc16(r, a, 0xFFFD);
    soe_cmp16(r, a, cap);
    if (r->p & SOE_N) {
        if (dog) SOE_AT(0xCCD1); else SOE_AT(0xCCA9);
    } else {
        a = cap;
        soe_nz16(r, a);
    }
    ABS16(r, charge_addr) = a;
    r->a = a;
    if (!dog) SOE_AT(0xCCD4);                                /* BRA $CCD4; the Dog's falls in */
}

SOE_BIND(entity_gravity_and_ground_contact_tick, 0x8FCC1E, RTL)
{
    uint16_t y = r->y, a, x;

    SOE_AT(0xCC1E);
    /* 1. latches */
    a = REC16(ENTITY_RECORD_FLAGS_OFF);
    ABS16(r, ENTITY_TICK_FLAGS_10_ADDR) = a;
    REC16(ENTITY_RECORD_FLAGS_OFF) = (uint16_t)(a & 0xF7FF);
    a = REC16(ENTITY_RECORD_STATE_OFF);
    ABS16(r, ENTITY_TICK_FLAGS_12_ADDR) = a;
    a = (uint16_t)(a & 0xFFF8);
    REC16(ENTITY_RECORD_STATE_OFF) = a;
    if (a & 0x1000) {
        a = r->d;                                            /* TDC */
    } else {
        SOE_AT(0xCC3E);
        a = 0x0005;
    }
    soe_nz16(r, a);
    REC16(ENTITY_RECORD_COUNTDOWN_OFF) = a;

    /* 2. the meter */
    a = REC16(ENTITY_RECORD_HP_OFF);
    soe_nz16(r, a);
    if (a == 0) {
        SOE_AT(0xCC74);
        REC16(ENTITY_RECORD_STAMINA_OFF) = a;
    } else {
        SOE_AT(0xCC49);                                      /* the BMI at $CC64 shares $CC74 */
        x = REC16(ENTITY_RECORD_CHARACTER_OFF);
        r->x = x;
        a = REC16(ENTITY_RECORD_MODE_OFF);
        soe_nz16(r, a);
        soe_bit_imm(r, a, 0x0018);
        if (a & 0x0018) {
            SOE_AT(0xCC77);
        } else {
            SOE_AT(0xCC54);                                  /* the BPL at $CC5A shares $CC77 */
            a = REC16(ENTITY_RECORD_STAMINA_OFF);
            soe_cmp16(r, a, CHARGE_FULL);
            if (!(r->p & SOE_N)) {
                SOE_AT(0xCC77);
            } else {
                soe_carry(r, false);
                a = soe_adc16(r, a, LONG16(CHARACTER_RECORD_BANK_BASE + CHARACTER_CHARGE_SPEED_OFF + x));
                soe_cmp16(r, a, CHARGE_FULL);
                if (r->p & SOE_N) {
                    SOE_AT(0xCC74);
                } else {
                    soe_cmp16(r, y, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
                    if (!(r->p & SOE_Z)) {
                        SOE_AT(0xCC71);
                    } else {
                        ABS16(r, FULL_CHARGE_SOUND_ADDR) = 0x000F;
                    }
                    a = CHARGE_FULL;
                    soe_nz16(r, a);
                }
                REC16(ENTITY_RECORD_STAMINA_OFF) = a;
            }
        }
    }
    r->a = a;

    /* 3. the ally the player does not control */
    soe_cmp16(r, y, ENTITY_PLAYER_BOY_ADDR);
    if (!(r->p & SOE_C)) {
        SOE_AT(0xCCD4);
    } else {
        SOE_AT(0xCC7C);                                      /* later branches share $CCD4 */
        soe_cmp16(r, y, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
        if (r->p & SOE_Z) {
            SOE_AT(0xCCD4);
        } else {
            SOE_AT(0xCC81);
            soe_cmp16(r, y, ENTITY_COMPANION_DOG_ADDR);
            if (r->p & SOE_Z) {
                SOE_AT(0xCCAE);
                ally_overcharge(r, true);
            } else {
                ally_overcharge(r, false);
            }
        }
    }

    /* 4. return early, or latch +$14 and check the target */
    a = ABS16(r, ENTITY_TICK_FLAGS_10_ADDR);
    soe_nz16(r, a);
    soe_bit_imm(r, a, 0x0040);
    r->a = a;
    if (a & 0x0040) return;
    SOE_AT(0xCCDD);
    a = REC16(ENTITY_RECORD_CLOSED_STATES_OFF);
    ABS16(r, ENTITY_TICK_FLAGS_14_ADDR) = a;
    a = (uint16_t)(a & 0xFBFF);
    REC16(ENTITY_RECORD_CLOSED_STATES_OFF) = a;
    r->a = a;
    x = REC16(ENTITY_RECORD_TARGET_OFF);
    r->x = x;
    soe_nz16(r, x);
    if (x == 0) {
        SOE_AT(0xCCFA);
    } else {
        SOE_AT(0xCCEE);                                      /* the BNE at $CCF4 shares $CCFA */
        a = ABSI16(r, ENTITY_RECORD_MODE_OFF, x);
        soe_nz16(r, a);
        soe_bit_imm(r, a, 0x0010);
        if (a & 0x0010) {
            SOE_AT(0xCCFA);
        } else {
            a = r->d;                                        /* TDC */
            soe_nz16(r, a);
            REC16(ENTITY_RECORD_TARGET_OFF) = a;
        }
        r->a = a;
    }

    /* 5. the AI */
    a = REC16(ENTITY_RECORD_AI_LINK_OFF);
    soe_nz16(r, a);
    r->a = a;
    if (!(a & 0x8000)) {
        SOE_AT(0xCD35);
        DP16(r, 0x4E) = a;
        soe_call_rtl(0x8F9C15u, r);                         /* entity_set_flag_0800_target_lock */
        y = DP16(r, 0x4C);
        r->y = y;
        a = REC16(ENTITY_RECORD_CLOSED_STATES_OFF);
        soe_nz16(r, a);
        soe_bit_imm(r, a, 0x0800);
        r->a = a;
        if (a & 0x0800) {
            SOE_AT(0xCD49);
            sub_908279_bind(r);                              /* JML $90:8279 */
        } else {
            entity_anim_set_walk_bind(r);                    /* JML $90:824B */
        }
        return;
    }
    a = REC16(ENTITY_RECORD_FLAGS_OFF);
    soe_nz16(r, a);
    soe_bit_imm(r, a, 0x0021);
    r->a = a;
    if (a & 0x0021) {
        SOE_AT(0xCD31);
        entity_start_default_action_anim_bind(r);            /* JML $90:828E */
        return;
    }
    soe_cmp16(r, y, ENTITY_PLAYER_BOY_ADDR);
    if (r->p & SOE_C) {
        SOE_AT(0xCD17);
    } else {
        SOE_AT(0xCD0C);                                      /* the BEQ at $CD12 shares $CD17 */
        a = REC16(ENTITY_RECORD_CLOSED_STATES_OFF);
        soe_nz16(r, a);
        soe_bit_imm(r, a, 0xF000);
        r->a = a;
        if (a & 0xF000) {
            soe_call_rtl(0x8FD2DAu, r);                     /* JMP $D2DA: a party member with +$14 bits 12-15 */
            return;
        }
        SOE_AT(0xCD17);
    }
    x = REC16(ENTITY_RECORD_CHARACTER_OFF);
    a = LONG16(CHARACTER_RECORD_BANK_BASE + CHARACTER_BEHAVIOUR_OFF + x);
    SOE_LOAD(0xCD1A, a);                                     /* the walk's X at the JMP ($CBE0,x) */
    x = a;                                                   /* TAX */
    r->x = x;
    DP16(r, DP_ANIM_PTR) = REC16(ENTITY_RECORD_ANIM_PTR_OFF);
    DP16(r, DP_ANIM_PTR + 1) = REC16(ENTITY_RECORD_ANIM_PTR_OFF + 1);
    a = (uint16_t)(LONG16(SOE_DPPTR(r, DP_ANIM_PTR)) & 0x00FF);
    soe_nz16(r, a);
    r->a = a;
    soe_call_rtl(0x8F0000u | LONG16(0x8F0000u | (uint16_t)(AI_BEHAVIOUR_TABLE + x)), r);   /* JMP ($CBE0,x) */
}
