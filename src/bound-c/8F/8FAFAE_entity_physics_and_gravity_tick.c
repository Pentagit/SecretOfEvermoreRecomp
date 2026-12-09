/*
 * $8F:AFAE entity_physics_and_gravity_tick (knowledge/routines/entity_physics_and_gravity_tick.md), RTL, 16-bit A, X, Y.
 *
 * The field's per-frame entity pass. With DB = $7E (the caller's DB restored at the end):
 *   1. the party's frame work: equipment sync ($8F:9210), the charge gauges ($8F:946B), the Dog's foraging dice
 *      ($8F:DDBB) and sniff timer ($8F:DC34), $8F:AC83 (empty), the minimap blips ($90:A650);
 *   2. the step dither $0F36 = $8F:B090[$0F36] (3, 2, 0, 1, ...);
 *   3. every entity of the active list ($3DDF, linked by +$5E), with DP $4C = the entity:
 *        +$3C = the collision word of the tile under it ($7F:0004 + the tile record at $7F:0000 + +$3A);
 *        the height +$1E falls by the vertical speed +$20 - 1, and the speed grows by one step, until both are 0
 *        (the label $8F:AFF5 "gravity");
 *        the attacker memory +$36 / +$38 counts down and is forgotten at the end;
 *        unless +$10 bit 12 (frozen): +$12 bit 3 runs the hit reaction ($8F:C1F0), bit 6 the landing ($8F:C1BB);
 *        +$10 bit 13 without bit 0 becomes bit 0 (and bit 13 cleared); with bit 0 the entity is skipped; else its
 *        tick ($8F:CC1E) and its animation frame step ($90:80D2) run;
 *   4. the projectiles ($90:DE5E); then for the camera's actor $0F42, unless +$10 & $21: with +$3C bit 14 the step-on
 *      trigger search ($8F:ACB1, DP $4C = the actor), else $2429 = $FFFF.
 *
 * The entity loop's head $AFDF is a SOE_AT_LOOP: the registers there are the asm's (the recomp may hand the rest of
 * the list to the ROM). Leaves A, X, Y and C V as the last callee left them, DB the caller's, N Z from the PLB.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_physics_and_gravity_tick ($8FAFAE) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  85 instructions (226 bytes)
 * - Compiled C ASM:   977 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   11.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      0a03a10fc0913b21
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void equipment_weapon_equip_and_buff_sync_bind(soe_regs r);
void companion_dog_sniff_and_forage_timer_tick_bind(soe_regs r);
void minimap_poi_blip_project_bind(soe_regs r);
void entity_gravity_and_ground_contact_tick_bind(soe_regs r);

#define STEP_DITHER_TABLE         0x8FB090u   /* byte: the next dither step, indexed by the current one */
#define TILE_RECORD_BANK          0x7F0000u   /* +$3A indexes the tile records; record + 4 = the collision word */

#define ENTITY_RECORD_ATTACKER_TIMER_OFF ENTITY_RECORD_ATTACKER_COOLDOWN_OFF

#define FLAG_FROZEN               0x1000u     /* +$10 */
#define FLAG_SKIP_TICK            0x0001u     /* +$10 */
#define FLAG_SKIP_NEXT_TICK       0x2000u     /* +$10: becomes bit 0 */
#define STATE_HIT_REACTION        0x0008u     /* +$12 */
#define STATE_LANDING             0x0040u     /* +$12 */
#define ACTOR_NO_TRIGGERS         0x0021u     /* +$10 of the camera's actor */
#define TILE_STEP_TRIGGERS        0x4000u     /* +$3C */

#define REC16(off) ABSI16(r, (off), y)

/* LDA; BIT #imm: A, N Z from the load, then Z from the test. */
static inline uint16_t load_and_test(soe_regs r, uint16_t v, uint16_t imm)
{
    r->a = v;
    soe_nz16(r, v);
    soe_bit_imm(r, v, imm);
    return v;
}

/* LDY $4C */
static inline uint16_t reload_entity(soe_regs r)
{
    uint16_t y = DP16(r, 0x4C);
    r->y = y;
    soe_nz16(r, y);
    return y;
}

SOE_BIND(entity_physics_and_gravity_tick, 0x8FAFAE, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t x, y, a, next;

    SOE_AT(0xAFAE);
    r->db = 0x7E;                                            /* PHB; PEA $7E7E; PLB; PLB */
    soe_nz8(r, 0x7E);

    /* 1. */
    equipment_weapon_equip_and_buff_sync_bind(r);
    soe_call_rtl(0x8F946Bu, r);                              /* combat_player_charge_attack_gauge_tick */
    soe_call_rtl(0x8FDDBBu, r);                              /* dog_foraging_ingredient_node_spawn_dice_roll: through the ROM,
                                                                the recomp hooks it (widescreen spawns) */
    companion_dog_sniff_and_forage_timer_tick_bind(r);       /* JSR $DC34 */
    soe_call_rts(0x8FAC83u, r);                              /* entity_mover_noop_stub */
    minimap_poi_blip_project_bind(r);

    /* 2. */
    x = ABS16(r, STEP_DITHER_COUNTER_ADDR);
    r->x = x;
    a = (uint16_t)(LONG16(STEP_DITHER_TABLE + x) & 0x00FF);
    ABS16(r, STEP_DITHER_COUNTER_ADDR) = a;
    r->a = a;

    /* 3. */
    y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    r->y = y;
    soe_nz16(r, y);
    if (y != 0) {
        for (;;) {
            SOE_AT_LOOP(0xAFDF, r);
            DP16(r, 0x4C) = y;
            next = REC16(ENTITY_RECORD_NEXT_OFF);
            SOE_PUSH(0xAFE4, next);
            x = REC16(ENTITY_RECORD_TILE_UNDER_OFF);
            x = LONG16(TILE_RECORD_BANK + x);                /* LDA $7F0000,x; TAX */
            a = LONG16(TILE_RECORD_BANK + 4u + x);
            REC16(ENTITY_RECORD_TILE_COLLISION_OFF) = a;
            x = y;                                           /* TYX */
            r->x = x;

            /* height and vertical speed */
            a = (uint16_t)(ABSI16(r, ENTITY_RECORD_VSPEED_OFF, x) - 1u);
            soe_carry(r, false);
            a = soe_adc16(r, a, ABSI16(r, ENTITY_RECORD_HEIGHT_OFF, x));
            r->a = a;
            if (a == 0 || (a & 0x8000)) {
                if (a == 0) SOE_AT(0xB001);                  /* BEQ; a negative height falls in from the BPL */
                ABSI16(r, ENTITY_RECORD_VSPEED_OFF, x) = 0;
                ABSI16(r, ENTITY_RECORD_HEIGHT_OFF, x) = 0;
            } else {
                SOE_AT(0xB009);
                ABSI16(r, ENTITY_RECORD_HEIGHT_OFF, x) = a;
                a = (uint16_t)(ABSI16(r, ENTITY_RECORD_VSPEED_OFF, x) - 1u);
                ABSI16(r, ENTITY_RECORD_VSPEED_OFF, x) = a;
                soe_nz16(r, a);
            }

            /* the attacker memory */
            a = ABSI16(r, ENTITY_RECORD_LAST_ATTACKER_OFF, x);
            r->a = a;
            soe_nz16(r, a);
            if (a == 0) {
                SOE_AT(0xB01F);
            } else {
                uint16_t t;
                SOE_AT(0xB014);                              /* the BPL at $B017 shares $B01F */
                t = (uint16_t)(ABSI16(r, ENTITY_RECORD_ATTACKER_TIMER_OFF, x) - 1u);
                ABSI16(r, ENTITY_RECORD_ATTACKER_TIMER_OFF, x) = t;
                soe_nz16(r, t);
                if (!(t & 0x8000)) {
                    SOE_AT(0xB01F);
                } else {
                    ABSI16(r, ENTITY_RECORD_LAST_ATTACKER_OFF, x) = 0;
                    ABSI16(r, ENTITY_RECORD_ATTACKER_TIMER_OFF, x) = 0;
                }
            }

            /* the entity's tick */
            if (load_and_test(r, REC16(ENTITY_RECORD_FLAGS_OFF), FLAG_FROZEN) & FLAG_FROZEN) {
                SOE_AT(0xB063);
            } else {
                SOE_AT(0xB027);                              /* the BNE at $B04E shares $B063 */
                a = load_and_test(r, REC16(ENTITY_RECORD_STATE_OFF), STATE_HIT_REACTION);
                if (a & STATE_HIT_REACTION) {
                    soe_call_rtl(0x8FC1F0u, r);              /* entity_damage_reaction_or_death_cleanup */
                    y = reload_entity(r);
                    a = REC16(ENTITY_RECORD_STATE_OFF);
                    r->a = a;
                    soe_nz16(r, a);
                } else {
                    SOE_AT(0xB038);
                }
                soe_bit_imm(r, a, STATE_LANDING);
                if (a & STATE_LANDING) {
                    soe_call_rtl(0x8FC1BBu, r);              /* entity_land_on_ground_effect */
                    y = reload_entity(r);
                } else {
                    SOE_AT(0xB043);
                }
                a = load_and_test(r, REC16(ENTITY_RECORD_FLAGS_OFF), FLAG_SKIP_TICK | FLAG_SKIP_NEXT_TICK);
                if (a & (FLAG_SKIP_TICK | FLAG_SKIP_NEXT_TICK)) {
                    soe_bit_imm(r, a, FLAG_SKIP_TICK);
                    if (a & FLAG_SKIP_TICK) {
                        SOE_AT(0xB063);
                        goto next_entity;
                    }
                    a = (uint16_t)((a | FLAG_SKIP_TICK) & (uint16_t)~FLAG_SKIP_NEXT_TICK);
                    r->a = a;
                    soe_nz16(r, a);
                    REC16(ENTITY_RECORD_FLAGS_OFF) = a;
                } else {
                    SOE_AT(0xB059);
                }
                entity_gravity_and_ground_contact_tick_bind(r);
                y = reload_entity(r);
                soe_call_rtl(0x9080D2u, r);                  /* entity_anim_frame_advance_step */
            }
        next_entity:
            y = next;                                        /* PLY */
            r->y = y;
            soe_nz16(r, y);
            if (y == 0) {
                SOE_AT(0xB069);
                break;
            }
        }
    } else {
        SOE_AT(0xAFDC);                                      /* JMP $B069, never recorded */
    }

    /* 4. */
    soe_call_rtl(0x90DE5Eu, r);                              /* projectile_pool_update */
    y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    r->y = y;
    if (load_and_test(r, REC16(ENTITY_RECORD_FLAGS_OFF), ACTOR_NO_TRIGGERS) & ACTOR_NO_TRIGGERS) {
        SOE_AT(0xB08E);
    } else {
        SOE_AT(0xB078);                                      /* the BRA at $B086 goes to $B08E too */
        if (load_and_test(r, REC16(ENTITY_RECORD_TILE_COLLISION_OFF), TILE_STEP_TRIGGERS) & TILE_STEP_TRIGGERS) {
            SOE_AT(0xB088);
            DP16(r, 0x4C) = y;
            soe_call_rtl(0x8FACB1u, r);                      /* step_on_trigger_search */
        } else {
            r->a = 0xFFFF;
            soe_nz16(r, 0xFFFF);
            ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR) = 0xFFFF;
        }
    }
    r->db = caller_db;                                       /* PLB */
    soe_nz8(r, caller_db);
}
