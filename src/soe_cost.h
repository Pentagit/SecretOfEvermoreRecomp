#ifndef SOE_COST_H
#define SOE_COST_H
#include <stdbool.h>
#include <stdint.h>

#define SOE_COST_DEPTH 8

/* A path through a routine so far: see soe_cost.c. */
typedef struct {
    uint64_t cycles, fetches, data;
    uint32_t pc, ret[SOE_COST_DEPTH];
    uint16_t d, s, want;
    uint8_t db;
    int depth;
    bool m16, x16, started, done;
    /* Register values the walk knows (from the entry, immediates, transfers, pulls and returned calls), so the bytes
     * PHA/PHX/PHY/PHP/PHD leave below S can be written as the asm writes them; a push of an unknown value counts. */
    uint16_t a, x, y;
    uint8_t p;
    bool ka, kx, ky, kp;
    /* A load from memory leaves its register unknown (the C may have written that memory since), but the value the walk
     * reads there after the C's block is the one the asm loaded unless the C did: a guess, used only to find which region
     * an indexed operand hits (its speed), never for pushes, flags or branches. */
    bool ga, gx, gy;
    unsigned unknown_pushes;
    bool marked;                /* the walk stands on the mark the C gave last (soe_at): a call to that address is a tail */
    bool landed;
    uint16_t note_pc[4], note_val[4];   /* SOE_PUSH: values the C gives for pushes the walk cannot know */
    unsigned notes;   /* at s_t.pc by a returned call or an I/O step, not by walking: a mark here is reached as it is */
    bool moved_s;     /* the C's soe_tcs: S is on another stack, the routine returns through the frame found there */
} SoeCostTrace;

void soe_cost_begin(uint32_t pc24, uint16_t d, uint8_t db, bool m16, bool x16, uint16_t s);
/* The entry's registers, after soe_cost_begin: the pushes of known values are written. */
void soe_cost_regs(uint16_t a, uint16_t x, uint16_t y, uint8_t p);
/* A call from C to ROM code: walks to the JSL/JSR to target in the current block, charges it and writes its return
 * frame, without walking the callee. *site = its PC, *frame = 3 (JSL) or 2 (JSR). Then soe_cost_returned. */
/* frame 3 (JSL) or 2 (JSR); 0 for a tail (JMP, JML, BRA, BRL to the target): the ROM code finishes the routine. */
void soe_cost_call(uint32_t target, uint32_t *site, unsigned *frame);
/* After the callee: S, widths, DB, D and the registers as the callee left them, on at the instruction behind the call. */
void soe_cost_returned(uint16_t s, bool m16, bool x16, uint8_t db, uint16_t d, uint16_t a, uint16_t x, uint16_t y, uint8_t p);
/* An I/O access from C: walks to the instruction in the current block whose operand is addr (low 16 bits), stops
 * before it and gives its PC, cycles, length and data bytes; the caller charges it on the bus. Then soe_cost_skip. */
void soe_cost_io(uint16_t addr, uint32_t *pc, unsigned *cycles, unsigned *len, unsigned *bytes);
void soe_cost_skip(unsigned len);
/* Walks on to the next STP ($DB) and stops in front of it, giving its PC (soe_stp: the C reached the asm's STP). */
uint32_t soe_cost_to_stp(void);
/* soe_tcs from C: walks to the asm's TCS at pc (low 16 bits) and through it with A = a, so S moves where the asm's does
 * (moved_s). Pulls, calls and pushes after it use that stack. */
void soe_cost_tcs(uint16_t pc, uint16_t a);
/* Walks on to the routine's own RTL/RTS (depth 0) and stops in front of it, giving its PC. */
uint32_t soe_cost_to_return(void);
void soe_cost_save(SoeCostTrace *out);
void soe_cost_restore(const SoeCostTrace *in);
void soe_cost_take(SoeCostTrace *out);
void soe_at(uint16_t pc);
void soe_cost_end(SoeCostTrace *out);
extern uint64_t g_soe_cost_insns;
#endif
