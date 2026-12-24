/*
 * What a path through a routine costs, from the ROM's own bytes. A bound C routine marks its basic blocks with
 * SOE_AT(pc) (a no-op outside this build); this walks the instructions between two marks and adds up what bus-exact
 * code charges: 6 master clocks per CPU cycle, each code fetch and data access at its speed. Which way a branch went
 * follows from the next mark (a branch is taken when its target is that mark), so a binding needs no cost code of its
 * own. A mark the bytes do not reach is an error in the C's marks, and stops the run.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "common_rtl.h"
#include "cpu_state.h"
#include "soe_cost.h"

static SoeCostTrace s_t;
static void walk_traced(void);

static uint8_t rom8(uint32_t pc) { return g_rom[((pc & 0x3F0000u) | (pc & 0xFFFFu))]; }
static uint16_t rom16(uint32_t pc) { return (uint16_t)(rom8(pc) | rom8(pc + 1) << 8); }
static void stop_at(const char *why, uint32_t pc);
/* A byte as the CPU reads it: WRAM (and its low mirror in the system banks) or ROM; I/O is not data the walk reads. */
static uint8_t bus8(uint32_t a) {
    a &= 0xFFFFFFu;
    const uint32_t bank = a >> 16, off = a & 0xFFFF;
    if (bank == 0x7E || bank == 0x7F) return g_ram[a & 0x1FFFF];
    if (!(bank & 0x40) && off < 0x2000) return g_ram[off];
    if ((bank & 0x40) || (off & 0x8000)) return rom8(a);
    stop_at("pointer read from I/O", a);
    return 0;
}
static uint16_t bus16(uint32_t a) { return (uint16_t)(bus8(a) | bus8(a + 1) << 8); }

static void stop_at(const char *why, uint32_t pc) {
    fprintf(stderr, "soe_cost: %s at $%06X (next mark $%04X)\n", why, (unsigned)pc, (unsigned)s_t.want);
    abort();
}

static uint32_t speed(uint32_t addr24) { return cpu_region_speed(addr24 & 0xFFFFFFu) - 6u; }
static void data(uint32_t addr24, unsigned bytes) { for (unsigned i = 0; i < bytes; i++) s_t.data += speed(addr24 + i); }
static void wram(unsigned bytes) { s_t.data += 2u * bytes; }      /* direct page, stack, pointers: all WRAM here */
static void step(unsigned cycles, unsigned len) { s_t.cycles += cycles; s_t.fetches += len; }
static unsigned dl(void) { return (s_t.d & 0xFF) ? 1u : 0u; }

/* Known register values: what a push writes. */
static void push_byte(uint8_t v) { g_ram[s_t.s] = v; s_t.s = (uint16_t)(s_t.s - 1); }
/* A value the C gave for the push at this PC (SOE_PUSH), used once. */
static bool noted(uint16_t pc, uint16_t *v) {
    for (unsigned i = 0; i < s_t.notes; i++)
        if (s_t.note_pc[i] == pc) { *v = s_t.note_val[i]; s_t.note_pc[i] = s_t.note_pc[--s_t.notes]; s_t.note_val[i] = s_t.note_val[s_t.notes]; return true; }
    return false;
}
void soe_push_value(uint16_t pc, uint16_t value) {
    if (s_t.notes == 4) stop_at("more than 4 SOE_PUSH values pending", pc);
    s_t.note_pc[s_t.notes] = pc;
    s_t.note_val[s_t.notes++] = value;
}
static void push_val(bool known, uint16_t v, unsigned bytes) {
    if (noted((uint16_t)s_t.pc, &v)) known = true;
    if (!known) { s_t.unknown_pushes++; s_t.s = (uint16_t)(s_t.s - bytes); return; }
    if (bytes == 2) push_byte((uint8_t)(v >> 8));
    push_byte((uint8_t)v);
}
static uint16_t pull_val(unsigned bytes) {
    uint16_t v = g_ram[(uint16_t)(s_t.s + 1)];
    if (bytes == 2) v |= (uint16_t)(g_ram[(uint16_t)(s_t.s + 2)] << 8);
    s_t.s = (uint16_t)(s_t.s + bytes);
    return v;
}
static void set_widths_from_p(void) {
    s_t.m16 = !(s_t.p & 0x20);
    s_t.x16 = !(s_t.p & 0x10);
    if (!s_t.x16) { s_t.x &= 0xFF; s_t.y &= 0xFF; }
}
static void nz(uint16_t v, unsigned w) {
    if (!s_t.kp) return;
    const uint16_t m = w == 2 ? 0xFFFF : 0xFF, n = w == 2 ? 0x8000 : 0x80;
    s_t.p = (uint8_t)((s_t.p & ~0x82) | ((v & m) ? 0 : 0x02) | ((v & n) ? 0x80 : 0));
}
/* A load or transfer into A, X or Y with the width that applies (8-bit A keeps B; 8-bit index clears the high byte). */
static void set_a(bool known, uint16_t v) {
    if (s_t.m16) { s_t.ka = known; s_t.a = v; } else { if (!known) s_t.ka = false; s_t.a = (uint16_t)((s_t.a & 0xFF00) | (v & 0xFF)); }
    if (known) nz(v, s_t.m16 ? 2 : 1); else s_t.kp = false;
}
static void set_x(bool known, uint16_t v) { s_t.kx = known; s_t.x = s_t.x16 ? v : (uint16_t)(v & 0xFF); if (known) nz(v, s_t.x16 ? 2 : 1); else s_t.kp = false; }
static void set_y(bool known, uint16_t v) { s_t.ky = known; s_t.y = s_t.x16 ? v : (uint16_t)(v & 0xFF); if (known) nz(v, s_t.x16 ? 2 : 1); else s_t.kp = false; }
/* What an instruction the walk does not follow in detail does to the known registers. */
static void forget(uint8_t op) {
    if ((op & 0x03) == 0x01 || (op & 0x03) == 0x03 || (op & 0x1F) == 0x12) {  /* the ALU group, (dp) included */
        const uint8_t g = op & 0xE0;
        if (g == 0x80) return;                                               /* STA: nothing */
        s_t.kp = false;
        if (g != 0xC0) s_t.ka = s_t.ga = false;                              /* CMP only sets flags */
        return;
    }
    switch (op) {
    case 0xA6: case 0xAE: case 0xB6: case 0xBE: s_t.kx = s_t.gx = false; s_t.kp = false; break;  /* LDX mem */
    case 0xA4: case 0xAC: case 0xB4: case 0xBC: s_t.ky = s_t.gy = false; s_t.kp = false; break;  /* LDY mem */
    case 0x0A: case 0x2A: case 0x4A: case 0x6A: s_t.ka = s_t.ga = false; s_t.kp = false; break;  /* shifts on A */
    case 0x86: case 0x84: case 0x8E: case 0x8C: case 0x96: case 0x94: case 0x64: case 0x74: case 0x9C: case 0x9E:
    case 0x80: case 0x82: case 0x4C: case 0x5C: case 0x7C: case 0x22: case 0x20: case 0xFC: case 0x6B: case 0x60:
    case 0xEA: case 0x8B: case 0x4B: case 0x0B: case 0xF4: case 0x48: case 0xDA: case 0x5A: case 0x08:
    case 0x10: case 0x30: case 0x50: case 0x70: case 0x90: case 0xB0: case 0xD0: case 0xF0:
        break;                                                                                 /* registers unchanged */
    default: s_t.kp = false; break;              /* flags (RMW memory, BIT, CPX, ...) */
    }
}

/* The 16-bit pointer at a direct page offset, as an indirect mode reads it (the walk runs after the C's block, so
 * the pointer is the one the C left there, which a G1-exact C has not changed after the instruction). */
static uint16_t dp_word(uint16_t offset) {
    const uint16_t a = (uint16_t)(s_t.d + offset);
    return (uint16_t)(g_ram[a] | g_ram[(uint16_t)(a + 1)] << 8);
}
/* An index register for forming a load's address (load_guess): known, or itself a guess. */
static bool vx(void) { return s_t.kx || s_t.gx; }
static bool vy(void) { return s_t.ky || s_t.gy; }
/* An indexed operand's address: base + index with the carry into the bank, as the CPU forms it. With the index unknown,
 * the base alone (its region's speed: right unless the index crosses into another region), except where the base says
 * nothing: a system bank's low half ($00-$3F/$80-$BF, offset < $8000: WRAM mirror, I/O) is the base of a table that
 * lies wherever the index points (`LDA $8E000D,x` with X a ROM template pointer is FastROM). There a guessed index
 * (SoeCostTrace.gx) is taken. Elsewhere a guess is not: it can be wrong (script_op_3c_spawn: `LDA [$82]` walked after
 * the C advanced $82), and the base is right anyway. */
static uint32_t indexed(uint32_t base24, bool known, bool guessed, uint16_t index) {
    const uint32_t bank = (base24 >> 16) & 0xFF, off = base24 & 0xFFFF;
    const bool low_half = bank != 0x7E && bank != 0x7F && !(bank & 0x40) && off < 0x8000;
    return known || (guessed && low_half) ? ((base24 + index) & 0xFFFFFFu) : base24;
}
/* The extra cycle of an indexed read: always with a 16-bit index, with an 8-bit one only when base + index leaves the
 * base's page (a store always takes it; the callers add that). An 8-bit index the walk does not know stops it. */
static unsigned page_cross(uint16_t base, bool known, uint16_t index, uint32_t pc) {
    if (s_t.x16) return 1;
    if (!known) stop_at("8-bit index: its page cross needs the index", pc);
    return ((base & 0xFF) + (index & 0xFF)) > 0xFF ? 1u : 0u;
}
/* The read/write group: ORA AND EOR ADC STA LDA CMP SBC by the low bits of the opcode. */
static void alu(uint8_t op, uint32_t pc, unsigned w) {
    const bool store = (op & 0xE0) == 0x80;
    const uint32_t db = (uint32_t)s_t.db << 16;
    const unsigned m = w - 1;
    switch (op & 0x1F) {
    case 0x01:                                                                           /* (dp,x) */
        step(6 + m + dl(), 2); wram(2);
        if (s_t.kx) data(db | dp_word((uint16_t)(rom8(pc + 1) + s_t.x)), w); else wram(w);
        break;
    case 0x03: {                                                                         /* sr,s */
        uint16_t v;
        if (store && noted((uint16_t)pc, &v)) {      /* STA sr,s: a value written over an earlier push (SOE_PUSH) */
            const uint16_t at = (uint16_t)(s_t.s + rom8(pc + 1));
            g_ram[at] = (uint8_t)v;
            if (w == 2) g_ram[(uint16_t)(at + 1)] = (uint8_t)(v >> 8);
        }
        step(4 + m, 2); wram(w); break;
    }
    case 0x05: step(3 + m + dl(), 2); wram(w); break;                                    /* dp */
    case 0x07: case 0x17: {                                                              /* [dp], [dp],y */
        const uint16_t dp = (uint16_t)(s_t.d + rom8(pc + 1));
        const uint32_t ptr = (uint32_t)g_ram[dp] | (uint32_t)g_ram[(uint16_t)(dp + 1)] << 8 | (uint32_t)g_ram[(uint16_t)(dp + 2)] << 16;
        step(6 + m + dl(), 2); wram(3);
        data(indexed(ptr, (op & 0x1F) == 0x07 || s_t.ky, s_t.gy, (op & 0x1F) == 0x17 ? s_t.y : 0), w);   /* [dp],y: + Y */
        break;
    }
    case 0x09: step(2 + m, 1 + w); break;                                                /* # */
    case 0x0D: step(4 + m, 3); data(db | rom16(pc + 1), w); break;                       /* abs */
    case 0x0F: step(5 + m, 4); data(rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16, w); break;   /* long */
    case 0x11:                                                                           /* (dp),y */
        step(5 + m + dl() + (store ? 1u : page_cross(dp_word(rom8(pc + 1)), s_t.ky, s_t.y, pc)), 2); wram(2);
        if (s_t.ky) data(((db | dp_word(rom8(pc + 1))) + s_t.y) & 0xFFFFFFu, w); else wram(w);
        break;
    case 0x12: step(5 + m + dl(), 2); wram(2); data(db | dp_word(rom8(pc + 1)), w); break;   /* (dp) */
    case 0x13: {                                                                         /* (sr,s),y */
        const uint16_t sp = (uint16_t)(s_t.s + rom8(pc + 1));
        const uint16_t ptr = (uint16_t)(g_ram[sp] | g_ram[(uint16_t)(sp + 1)] << 8);
        step(7 + m, 2); wram(2);
        if (s_t.ky) data(((db | ptr) + s_t.y) & 0xFFFFFFu, w); else wram(w);
        break;
    }
    case 0x15: step(4 + m + dl(), 2); wram(w); break;                                    /* dp,x */
    case 0x19: case 0x1D:                                                                /* abs,y abs,x */
        step(4 + m + (store ? 1u : (op & 0x1F) == 0x19 ? page_cross(rom16(pc + 1), s_t.ky, s_t.y, pc)
                                                       : page_cross(rom16(pc + 1), s_t.kx, s_t.x, pc)), 3);
        data((op & 0x1F) == 0x19 ? indexed(db | rom16(pc + 1), s_t.ky, s_t.gy, s_t.y) : indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x), w);
        break;
    case 0x1F: step(5 + m, 4); data(indexed(rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16, s_t.kx, s_t.gx, s_t.x), w); break;   /* long,x */
    default: stop_at("unknown ALU mode", pc);
    }
}

/* Memory as a load reads it now: WRAM (and its low mirror in the system banks) or ROM; false for I/O and SRAM. */
static bool peek(uint32_t a, unsigned bytes, uint16_t *v) {
    *v = 0;
    for (unsigned i = 0; i < bytes; i++) {
        const uint32_t b = (a + i) & 0xFFFFFFu, bank = b >> 16, off = b & 0xFFFF;
        uint8_t byte;
        if (bank == 0x7E || bank == 0x7F) byte = g_ram[b & 0x1FFFF];
        else if (!(bank & 0x40) && off < 0x2000) byte = g_ram[off];
        else if ((bank & 0x40) || (off & 0x8000)) byte = rom8(b);
        else return false;
        *v |= (uint16_t)(byte << (8 * i));
    }
    return true;
}
/* The register a load from memory (LDA, LDX, LDY) writes and, in *v, the value at its operand now: the guess
 * (SoeCostTrace.ga). 0 when the walk cannot form the address (an index it neither knows nor guessed, stack-relative)
 * or the address is not memory. */
static char load_guess(uint32_t pc, uint8_t op, uint16_t *v) {
    const uint32_t db = (uint32_t)s_t.db << 16, lng = rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16;
    const uint16_t d = s_t.d, o8 = rom8(pc + 1), o16 = rom16(pc + 1);
    uint32_t ea;
    char reg;
    switch (op) {
    case 0xA5: reg = 'a'; ea = (uint16_t)(d + o8); break;                                       /* LDA dp */
    case 0xB5: if (!vx()) return 0; reg = 'a'; ea = (uint16_t)(d + o8 + s_t.x); break;          /* LDA dp,x */
    case 0xAD: reg = 'a'; ea = db | o16; break;                                                 /* LDA abs */
    case 0xBD: if (!vx()) return 0; reg = 'a'; ea = (db | o16) + s_t.x; break;                  /* LDA abs,x */
    case 0xB9: if (!vy()) return 0; reg = 'a'; ea = (db | o16) + s_t.y; break;                  /* LDA abs,y */
    case 0xAF: reg = 'a'; ea = lng; break;                                                      /* LDA long */
    case 0xBF: if (!vx()) return 0; reg = 'a'; ea = lng + s_t.x; break;                         /* LDA long,x */
    case 0xB2: reg = 'a'; ea = db | dp_word(o8); break;                                         /* LDA (dp) */
    case 0xB1: if (!vy()) return 0; reg = 'a'; ea = (db | dp_word(o8)) + s_t.y; break;          /* LDA (dp),y */
    case 0xA7: case 0xB7: {                                                                     /* LDA [dp], [dp],y */
        if (op == 0xB7 && !vy()) return 0;
        const uint16_t at = (uint16_t)(d + o8);
        reg = 'a';
        ea = ((uint32_t)g_ram[at] | (uint32_t)g_ram[(uint16_t)(at + 1)] << 8 | (uint32_t)g_ram[(uint16_t)(at + 2)] << 16)
            + (op == 0xB7 ? s_t.y : 0);
        break;
    }
    case 0xA6: reg = 'x'; ea = (uint16_t)(d + o8); break;                                       /* LDX dp */
    case 0xB6: if (!vy()) return 0; reg = 'x'; ea = (uint16_t)(d + o8 + s_t.y); break;          /* LDX dp,y */
    case 0xAE: reg = 'x'; ea = db | o16; break;                                                 /* LDX abs */
    case 0xBE: if (!vy()) return 0; reg = 'x'; ea = (db | o16) + s_t.y; break;                  /* LDX abs,y */
    case 0xA4: reg = 'y'; ea = (uint16_t)(d + o8); break;                                       /* LDY dp */
    case 0xB4: if (!vx()) return 0; reg = 'y'; ea = (uint16_t)(d + o8 + s_t.x); break;          /* LDY dp,x */
    case 0xAC: reg = 'y'; ea = db | o16; break;                                                 /* LDY abs */
    case 0xBC: if (!vx()) return 0; reg = 'y'; ea = (db | o16) + s_t.x; break;                  /* LDY abs,x */
    default: return 0;
    }
    const unsigned bytes = reg == 'a' ? (s_t.m16 ? 2u : 1u) : (s_t.x16 ? 2u : 1u);
    return peek(ea, bytes, v) ? reg : 0;
}

void soe_cost_pass(uint16_t a, uint16_t x, uint16_t y, uint8_t p) {
    s_t.passed = true; s_t.pass_a = a; s_t.pass_x = x; s_t.pass_y = y; s_t.pass_p = p;
}
void (*g_soe_cost_entered)(uint32_t pc24, uint16_t s, uint16_t d, uint8_t db);
static void passed(void) {
    const uint32_t at = s_t.pc & 0xFFFFFFu;
    if ((at == 0x80859Bu || at == 0x908124u) && g_soe_cost_entered) g_soe_cost_entered(at, s_t.s, s_t.d, s_t.db);
    if (!s_t.passed) return;
    s_t.passed = false;
    soe_cost_know(s_t.pass_a, s_t.pass_x, s_t.pass_y);
    s_t.p = s_t.pass_p; s_t.kp = true;
}
/* One instruction at s_t.pc; the conditional branches are decided by `want`. */
static void walk_core(void);
static void track(uint32_t pc, uint8_t op) {
    const unsigned w = s_t.m16 ? 2 : 1, xw = s_t.x16 ? 2 : 1;
    switch (op) {
    case 0xA9: set_a(true, w == 2 ? rom16(pc + 1) : rom8(pc + 1)); return;                     /* LDA # */
    case 0xA2: set_x(true, xw == 2 ? rom16(pc + 1) : rom8(pc + 1)); return;                    /* LDX # */
    case 0xA0: set_y(true, xw == 2 ? rom16(pc + 1) : rom8(pc + 1)); return;                    /* LDY # */
    case 0xAA: case 0xA8: {                                                                     /* TAX, TAY */
        uint16_t told;
        const bool said = noted((uint16_t)pc, &told);        /* SOE_LOAD: the index, when A was computed */
        if (op == 0xAA) { set_x(said || s_t.ka, said ? told : s_t.a); s_t.gx = !said && s_t.ga; }
        else { set_y(said || s_t.ka, said ? told : s_t.a); s_t.gy = !said && s_t.ga; }
        return;
    }
    case 0x8A: set_a(s_t.kx, s_t.x); s_t.ga = s_t.gx; return;                                                    /* TXA */
    case 0x98: set_a(s_t.ky, s_t.y); s_t.ga = s_t.gy; return;                                                    /* TYA */
    case 0x9B: set_y(s_t.kx, s_t.x); s_t.gy = s_t.gx; return;                                                    /* TXY */
    case 0xBB: set_x(s_t.ky, s_t.y); s_t.gx = s_t.gy; return;                                                    /* TYX */
    case 0x7B: s_t.a = s_t.d; s_t.ka = true; nz(s_t.d, 2); return;                              /* TDC */
    case 0x5B: if (s_t.ka) s_t.d = s_t.a; else stop_at("TCD of an unknown A", pc); nz(s_t.d, 2); return;   /* TCD */
    case 0x3B: s_t.a = s_t.s; s_t.ka = true; nz(s_t.s, 2); return;                              /* TSC */
    case 0xE8: set_x(s_t.kx, (uint16_t)(s_t.x + 1)); return;                                    /* INX */
    case 0xCA: set_x(s_t.kx, (uint16_t)(s_t.x - 1)); return;                                    /* DEX */
    case 0xC8: set_y(s_t.ky, (uint16_t)(s_t.y + 1)); return;                                    /* INY */
    case 0x88: set_y(s_t.ky, (uint16_t)(s_t.y - 1)); return;                                    /* DEY */
    case 0x1A: set_a(s_t.ka, (uint16_t)(s_t.a + 1)); return;                                    /* INC A */
    case 0x3A: set_a(s_t.ka, (uint16_t)(s_t.a - 1)); return;                                    /* DEC A */
    case 0xEB: s_t.a = (uint16_t)(s_t.a << 8 | s_t.a >> 8); nz(s_t.a, 1); return;               /* XBA */
    case 0x18: s_t.p &= (uint8_t)~0x01; return;                                                 /* CLC */
    case 0x38: s_t.p |= 0x01; return;                                                           /* SEC */
    case 0x58: s_t.p &= (uint8_t)~0x04; return;                                                 /* CLI */
    case 0x78: s_t.p |= 0x04; return;                                                           /* SEI */
    case 0xD8: s_t.p &= (uint8_t)~0x08; return;                                                 /* CLD */
    case 0xF8: s_t.p |= 0x08; return;                                                           /* SED */
    case 0xB8: s_t.p &= (uint8_t)~0x40; return;                                                 /* CLV */
    case 0x1B: if (s_t.ka) s_t.s = s_t.a; else stop_at("TCS of an unknown A", pc); return;      /* TCS */
    case 0x9A: if (s_t.kx) s_t.s = s_t.x; else stop_at("TXS of an unknown X", pc); return;      /* TXS */
    case 0xBA: set_x(true, s_t.s); return;                                                      /* TSX */
    case 0xC2: case 0xE2: case 0x48: case 0x68: case 0xDA: case 0x5A: case 0xFA: case 0x7A: case 0x8B: case 0x4B:
    case 0x0B: case 0x2B: case 0x08: case 0xAB: case 0x28:
        return;                                                                                 /* followed in walk_core */
    default: {
        uint16_t v;
        const bool high = s_t.ka || s_t.ga;                  /* an 8-bit LDA keeps B */
        const char reg = load_guess(pc, op, &v);
        forget(op);
        /* SOE_LOAD: the C says what this load read, so the register is known, not guessed (an 8-bit index's page cross).
         * The register comes from the opcode: the walk may not be able to form the address (an index it lost). For the
         * ALU group (ORA AND EOR ADC SBC), the value A holds after it: an index computed from a table (`LDA $68; ADC
         * $97D5,x; TAY; LDA $0000,y` with Y a ROM address) is otherwise priced at the base's region. */
        uint16_t told;
        const uint8_t group = op & 0xE0;
        const bool writes_a = ((op & 0x03) == 0x01 || (op & 0x03) == 0x03 || (op & 0x1F) == 0x12) && group != 0x80 && group != 0xC0;
        const char loads = (op == 0xA4 || op == 0xAC || op == 0xB4 || op == 0xBC) ? 'y'
            : (op == 0xA6 || op == 0xAE || op == 0xB6 || op == 0xBE) ? 'x'
            : writes_a ? 'a' : 0;
        if (loads && noted((uint16_t)pc, &told)) {
            if (loads == 'a') set_a(s_t.m16 || s_t.ka, told);
            if (loads == 'x') set_x(true, told);
            if (loads == 'y') set_y(true, told);
            return;
        }
        if (reg == 'a') { s_t.a = s_t.m16 ? v : (uint16_t)((s_t.a & 0xFF00) | (v & 0xFF)); s_t.ga = s_t.m16 || high; }
        if (reg == 'x') { s_t.x = s_t.x16 ? v : (uint16_t)(v & 0xFF); s_t.gx = true; }
        if (reg == 'y') { s_t.y = s_t.x16 ? v : (uint16_t)(v & 0xFF); s_t.gy = true; }
        return;
    }
    }
}
static void walk_one(void) {
    track(s_t.pc, rom8(s_t.pc));
    walk_core();
}
static void walk_core(void) {
    const uint32_t pc = s_t.pc, bank = pc & 0xFF0000u;
    const uint8_t op = rom8(pc);
    const unsigned w = s_t.m16 ? 2 : 1, xw = s_t.x16 ? 2 : 1;
    const uint32_t db = (uint32_t)s_t.db << 16;
    uint32_t next = 0;
    unsigned len = 0;
    if ((op & 0x03) == 0x01 || (op & 0x03) == 0x03 || (op & 0x1F) == 0x12) {
        if (op == 0x89 || op == 0x0B || op == 0x2B || op == 0x4B || op == 0x6B || op == 0x8B || op == 0xAB || op == 0xCB || op == 0xEB
            || op == 0x1B || op == 0x3B || op == 0x5B || op == 0x7B || op == 0x9B || op == 0xBB || op == 0xDB || op == 0xFB) goto other;
        alu(op, pc, w);
        static const uint8_t lens[32] = { 0,2,0,2,0,2,0,2,0,0,0,0,0,3,0,4,0,2,2,2,0,2,0,2,0,3,0,0,0,3,0,4 };
        len = (op & 0x1F) == 0x09 ? 1 + w : lens[op & 0x1F];
        s_t.pc = pc + len;
        return;
    }
other:
    switch (op) {
    /* implied, 2 cycles */
    case 0x18: case 0x38: case 0x58: case 0x78: case 0xB8: case 0xD8: case 0xF8: case 0xEA: case 0xAA: case 0xA8: case 0x8A: case 0x98: case 0xBB: case 0x9B:
    case 0x5B: case 0x7B: case 0x1B: case 0x3B: case 0xBA: case 0x9A: case 0xE8: case 0xC8: case 0xCA: case 0x88: case 0x1A: case 0x3A: case 0x0A: case 0x4A: case 0x2A: case 0x6A:
        step(2, 1); break;
    case 0xEB: step(3, 1); break;                                                        /* XBA */
    case 0x89: step(2 + w - 1, 1 + w); break;                                            /* BIT # */
    case 0xA2: case 0xA0: case 0xE0: case 0xC0: step(2 + xw - 1, 1 + xw); break;         /* LDX LDY CPX CPY # */
    case 0xC2: case 0xE2: {                                                              /* REP SEP */
        const uint8_t bits = rom8(pc + 1);
        step(3, 2);
        if (bits & 0x20) s_t.m16 = op == 0xC2;
        if (bits & 0x10) s_t.x16 = op == 0xC2;
        s_t.p = op == 0xC2 ? (uint8_t)(s_t.p & ~bits) : (uint8_t)(s_t.p | bits);
        if (!s_t.x16) { s_t.x &= 0xFF; s_t.y &= 0xFF; }
        break;
    }
    case 0xA6: case 0xA4: case 0x86: case 0x84: case 0xE4: case 0xC4:                    /* LDX LDY STX STY CPX CPY dp */
        step(3 + xw - 1 + dl(), 2); wram(xw); break;
    case 0xAE: case 0xAC: case 0x8E: case 0x8C: case 0xEC: case 0xCC:                    /* the same, abs */
        step(4 + xw - 1, 3); data(db | rom16(pc + 1), xw); break;
    case 0xBC: case 0xBE:                                                                /* LDY abs,x LDX abs,y */
        step(4 + xw - 1 + (op == 0xBC ? page_cross(rom16(pc + 1), s_t.kx, s_t.x, pc) : page_cross(rom16(pc + 1), s_t.ky, s_t.y, pc)), 3);
        data(op == 0xBC ? indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x) : indexed(db | rom16(pc + 1), s_t.ky, s_t.gy, s_t.y), xw); break;
    case 0x24: step(3 + w - 1 + dl(), 2); wram(w); break;                                /* BIT dp */
    case 0x2C: step(4 + w - 1, 3); data(db | rom16(pc + 1), w); break;                   /* BIT abs */
    case 0x64: step(3 + w - 1 + dl(), 2); wram(w); break;                                /* STZ dp */
    case 0x74: step(4 + w - 1 + dl(), 2); wram(w); break;                                /* STZ dp,x */
    case 0x9E: step(5 + w - 1, 3); data(indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x), w); break;   /* STZ abs,x */
    case 0x96: case 0x94: case 0xB6: case 0xB4:                                          /* STX dp,y STY dp,x LDX dp,y LDY dp,x */
        step(4 + xw - 1 + dl(), 2); wram(xw); break;
    case 0x34: step(4 + w - 1 + dl(), 2); wram(w); break;                                /* BIT dp,x */
    case 0x3C:                                                                           /* BIT abs,x */
        step(4 + w - 1 + page_cross(rom16(pc + 1), s_t.kx, s_t.x, pc), 3); data(indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x), w); break;
    case 0x16: case 0x36: case 0x56: case 0x76: case 0xD6: case 0xF6:                    /* RMW dp,x */
        step(6 + 2 * (w - 1) + dl(), 2); wram(2 * w); break;
    case 0x9C: step(4 + w - 1, 3); data(db | rom16(pc + 1), w); break;                   /* STZ abs */
    case 0x06: case 0x26: case 0x46: case 0x66: case 0xC6: case 0xE6: case 0x04: case 0x14:   /* RMW dp */
        step(5 + 2 * (w - 1) + dl(), 2); wram(2 * w); break;
    case 0x0E: case 0x2E: case 0x4E: case 0x6E: case 0xCE: case 0xEE: case 0x0C: case 0x1C:   /* RMW abs */
        step(6 + 2 * (w - 1), 3); data(db | rom16(pc + 1), w); data(db | rom16(pc + 1), w); break;
    case 0x1E: case 0x3E: case 0x5E: case 0x7E: case 0xDE: case 0xFE:                    /* RMW abs,x */
        step(7 + 2 * (w - 1), 3); data(indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x), w); data(indexed(db | rom16(pc + 1), s_t.kx, s_t.gx, s_t.x), w); break;
    case 0x48: step(3 + w - 1, 1); wram(w); push_val(s_t.ka, s_t.a, w); break;   /* PHA */
    case 0x68: { step(4 + w - 1, 1); wram(w); const uint16_t v = pull_val(w); set_a(true, v); break; }          /* PLA */
    case 0xDA: step(3 + xw - 1, 1); wram(xw); push_val(s_t.kx, s_t.x, xw); break;                              /* PHX */
    case 0x5A: step(3 + xw - 1, 1); wram(xw); push_val(s_t.ky, s_t.y, xw); break;                              /* PHY */
    case 0xFA: { step(4 + xw - 1, 1); wram(xw); const uint16_t v = pull_val(xw); set_x(true, v); break; }      /* PLX */
    case 0x7A: { step(4 + xw - 1, 1); wram(xw); const uint16_t v = pull_val(xw); set_y(true, v); break; }      /* PLY */
    case 0x8B: step(3, 1); wram(1); push_byte(s_t.db); break;                                                    /* PHB */
    case 0x4B: step(3, 1); wram(1); push_byte((uint8_t)(pc >> 16)); break;                                       /* PHK */
    case 0x0B: step(4, 1); wram(2); push_val(true, s_t.d, 2); break;                                             /* PHD */
    case 0x2B: step(5, 1); wram(2); s_t.d = pull_val(2); nz(s_t.d, 2); break;                                    /* PLD */
    case 0x08: step(3, 1); wram(1); push_val(s_t.kp, s_t.p, 1); break;                                          /* PHP */
    case 0xAB: step(4, 1); wram(1); s_t.db = (uint8_t)pull_val(1); nz(s_t.db, 1); break;                        /* PLB */
    case 0x28: step(4, 1); wram(1); s_t.p = (uint8_t)pull_val(1); s_t.kp = true; set_widths_from_p(); break;    /* PLP */
    case 0xF4:                                                                           /* PEA */
        step(5, 3); wram(2);
        g_ram[s_t.s] = rom8(pc + 2);
        g_ram[(uint16_t)(s_t.s - 1)] = rom8(pc + 1);
        s_t.s = (uint16_t)(s_t.s - 2);
        break;
    case 0x80: step(3, 2); next = (uint32_t)(pc + 2 + (int8_t)rom8(pc + 1)); break;      /* BRA */
    case 0x82: step(4, 3); next = (uint32_t)(pc + 3 + (int16_t)rom16(pc + 1)); break;    /* BRL */
    case 0x5C: step(4, 4);                                                               /* JML */
        s_t.pc = rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16;
        /* From slow bank $00 into FastROM (the vectors' stubs): the fetches are priced at the end by the bank the code is in
         * then, so what the slow ones cost more goes to the data clocks. */
        if (g_memsel && !(pc & 0x800000) && (s_t.pc & 0x800000)) s_t.data += 2 * s_t.fetches;
        return;
    case 0x20:                                                                           /* JSR */
        step(6, 3); wram(2);
        if (s_t.depth == SOE_COST_DEPTH) stop_at("calls too deep", pc);
        s_t.ret[s_t.depth++] = pc + 3;
        push_byte((uint8_t)((pc + 2) >> 8));
        push_byte((uint8_t)(pc + 2));
        s_t.in_s[s_t.depth] = s_t.s; s_t.frame[s_t.depth] = 2;
        passed();
        s_t.pc = bank | rom16(pc + 1);
        return;
    case 0x4C: step(3, 3); next = bank | rom16(pc + 1); break;                           /* JMP */
    case 0x7C: step(6, 3); data(bank | rom16(pc + 1), 2); next = bank | s_t.want; break; /* JMP (abs,x): to the mark */
    case 0x10: case 0x30: case 0x50: case 0x70: case 0x90: case 0xB0: case 0xD0: case 0xF0: {
        const uint32_t target = bank | (uint16_t)(pc + 2 + (int8_t)rom8(pc + 1)), fall = bank | (uint16_t)(pc + 2);
        const bool taken = (target & 0xFFFF) == s_t.want;   /* a mark stands at every target the C takes */
        step(taken ? 3 : 2, 2);
        s_t.pc = taken ? target : fall;
        return;
    }
    case 0x22:                                                                           /* JSL */
        step(8, 4); wram(3);
        if (s_t.depth == SOE_COST_DEPTH) stop_at("calls too deep", pc);
        s_t.ret[s_t.depth++] = pc + 4;
        push_byte((uint8_t)(pc >> 16));                                                  /* what it leaves on the stack */
        push_byte((uint8_t)((pc + 3) >> 8));
        push_byte((uint8_t)(pc + 3));
        s_t.in_s[s_t.depth] = s_t.s; s_t.frame[s_t.depth] = 3;
        passed();
        s_t.pc = rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16;
        return;
    case 0x6B: case 0x60:                                                                /* RTL RTS */
        while (s_t.depth && s_t.s > s_t.in_s[s_t.depth]) s_t.depth--;                     /* it pulled its return address (PLA; PLA; RTL): its caller's caller */
        step(6, 1); wram(op == 0x6B ? 3 : 2);
        s_t.s = (uint16_t)(s_t.s + (op == 0x6B ? 3 : 2));
        if (!s_t.depth) {                                /* a mark past the routine's own return: the code it returns to */
            if (s_t.want) s_t.pc = bank | s_t.want;
            else s_t.done = true;
            return;
        }
        s_t.pc = s_t.ret[--s_t.depth];
        return;
    case 0x6C: {                                                                         /* JMP (abs): pointer in bank 0 */
        const uint16_t at = rom16(pc + 1);
        step(5, 3); data(at, 2);
        s_t.pc = bank | bus16(at);
        return;
    }
    case 0xDC: {                                                                         /* JML [abs]: pointer in bank 0 */
        const uint16_t at = rom16(pc + 1);
        step(6, 3); data(at, 3);
        s_t.pc = bus16(at) | (uint32_t)bus8((uint16_t)(at + 2)) << 16;
        return;
    }
    case 0xFC: {                                                                         /* JSR (abs,x): table in the code bank */
        const uint32_t at = bank | (uint16_t)(rom16(pc + 1) + s_t.x);
        if (!s_t.kx && !s_t.want) stop_at("JSR (abs,x) with an unknown X and no mark", pc);
        step(8, 3); wram(2); data(s_t.kx ? at : bank | rom16(pc + 1), 2);
        if (s_t.depth == SOE_COST_DEPTH) stop_at("calls too deep", pc);
        s_t.ret[s_t.depth++] = pc + 3;
        push_byte((uint8_t)((pc + 2) >> 8));
        push_byte((uint8_t)(pc + 2));
        s_t.in_s[s_t.depth] = s_t.s; s_t.frame[s_t.depth] = 2;
        passed();
        s_t.pc = bank | (s_t.kx ? bus16(at) : s_t.want);
        return;
    }
    case 0xD4: {                                                                         /* PEI (dp) */
        const uint16_t v = dp_word(rom8(pc + 1));
        step(6 + dl(), 2); wram(4); push_val(true, v, 2);
        s_t.pc = pc + 2;
        return;
    }
    case 0x62:                                                                           /* PER */
        step(6, 3); wram(2); push_val(true, (uint16_t)(pc + 3 + rom16(pc + 1)), 2);
        s_t.pc = pc + 3;
        return;
    case 0x54: case 0x44: {                                                              /* MVN MVP: 7 cycles a byte */
        if (!s_t.ka || !s_t.kx || !s_t.ky) stop_at("block move with an unknown count or address", pc);
        const uint8_t dst = rom8(pc + 1), src = rom8(pc + 2);
        const int dir = op == 0x54 ? 1 : -1;
        const uint16_t im = s_t.x16 ? 0xFFFF : 0x00FF;
        for (uint32_t n = (uint32_t)s_t.a + 1; n; n--) {
            step(7, 3); data((uint32_t)src << 16 | s_t.x, 1); data((uint32_t)dst << 16 | s_t.y, 1);
            s_t.x = (uint16_t)((s_t.x + dir) & im); s_t.y = (uint16_t)((s_t.y + dir) & im);
        }
        s_t.a = 0xFFFF; s_t.db = dst;
        s_t.pc = pc + 3;
        return;
    }
    default: stop_at("opcode not modelled", pc);
    }
    if (next) { s_t.pc = bank | (next & 0xFFFF); return; }
    static const uint8_t two[] = { 0xC2, 0xE2, 0xA6, 0xA4, 0x86, 0x84, 0xE4, 0xC4, 0x24, 0x64, 0x06, 0x26, 0x46, 0x66, 0xC6, 0xE6, 0x04, 0x14,
                                   0x74, 0x96, 0x94, 0xB6, 0xB4, 0x34, 0x16, 0x36, 0x56, 0x76, 0xD6, 0xF6 };
    len = 1;
    for (unsigned i = 0; i < sizeof two; i++) if (op == two[i]) len = 2;
    if (op == 0x89) len = 1 + w;
    if (op == 0xA2 || op == 0xA0 || op == 0xE0 || op == 0xC0) len = 1 + xw;
    if (op == 0xAE || op == 0xAC || op == 0x8E || op == 0x8C || op == 0xEC || op == 0xCC || op == 0xBC || op == 0xBE
        || op == 0x2C || op == 0x9C || op == 0xF4 || op == 0x9E || op == 0x3C
        || op == 0x0E || op == 0x2E || op == 0x4E || op == 0x6E || op == 0xCE || op == 0xEE || op == 0x0C || op == 0x1C
        || op == 0x1E || op == 0x3E || op == 0x5E || op == 0x7E || op == 0xDE || op == 0xFE) len = 3;
    s_t.pc = pc + len;
}

void soe_cost_begin(uint32_t pc24, uint16_t d, uint8_t db, bool m16, bool x16, uint16_t s) {
    s_t = (SoeCostTrace){ .pc = pc24, .d = d, .db = db, .m16 = m16, .x16 = x16, .s = s };
    s_t.in_s[0] = s;
}
void soe_cost_regs(uint16_t a, uint16_t x, uint16_t y, uint8_t p) {
    s_t.a = a; s_t.x = x; s_t.y = y; s_t.p = p;
    s_t.ka = s_t.kx = s_t.ky = s_t.kp = true;
}
void soe_cost_know(uint16_t a, uint16_t x, uint16_t y) {
    s_t.a = a; s_t.x = s_t.x16 ? x : (uint16_t)(x & 0xFF); s_t.y = s_t.x16 ? y : (uint16_t)(y & 0xFF);
    s_t.ka = s_t.kx = s_t.ky = true;
    s_t.ga = s_t.gx = s_t.gy = false;
}
void soe_cost_save(SoeCostTrace *out) { *out = s_t; }
void soe_cost_restore(const SoeCostTrace *in) { s_t = *in; }

/* Low 16 bits and the bank without its mirror bits name the same ROM code. */
static bool same_code(uint32_t a, uint32_t b) { return (a & 0xFFFF) == (b & 0xFFFF) && ((a >> 16) & 0x3F) == ((b >> 16) & 0x3F); }

void soe_cost_call(uint32_t target, uint32_t *site, unsigned *frame) {
    for (int n = 0;; n++) {
        const uint32_t pc = s_t.pc;
        const uint8_t op = rom8(pc);
        /* at the target: a tail it fell into, or one a branch reached and the C marked. Without `marked` the walk went on
         * through the ROM code of the target to its RTL, and that code then ran with S past the return address: a BRK (the
         * three rows parked on 2026-12-23 with a "tail to"; 2026-12-24) */
        if ((n > 0 || s_t.landed || s_t.marked) && same_code(pc, target)) { s_t.landed = s_t.marked = false; *site = pc; *frame = 0; return; }
        s_t.marked = false;
        if (op == 0x22 && same_code(rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16, target)) {
            g_soe_cost_insns++;
            step(8, 4); wram(3);
            push_byte((uint8_t)(pc >> 16));
            push_byte((uint8_t)((pc + 3) >> 8));
            push_byte((uint8_t)(pc + 3));
            *site = pc; *frame = 3;
            s_t.pc = pc + 4;
            return;
        }
        if (op == 0x20 && same_code((pc & 0xFF0000u) | rom16(pc + 1), target)) {
            g_soe_cost_insns++;
            step(6, 3); wram(2);
            push_byte((uint8_t)((pc + 2) >> 8));
            push_byte((uint8_t)(pc + 2));
            *site = pc; *frame = 2;
            s_t.pc = pc + 3;
            return;
        }
        /* JSR (abs,x), a jump table in the code bank (anim_vm_tick's opcode handlers): the C names the entry it calls, so
         * the walk need not know X; when it does, the table must agree */
        if (op == 0xFC) {
            const uint32_t bank = pc & 0xFF0000u, at = bank | (uint16_t)(rom16(pc + 1) + s_t.x);
            if (s_t.kx && !same_code(bank | bus16(at), target)) stop_at("JSR (abs,x) to another entry than the C calls", pc);
            g_soe_cost_insns++;
            step(8, 3); wram(2); data(s_t.kx ? at : bank | rom16(pc + 1), 2);
            push_byte((uint8_t)((pc + 2) >> 8));
            push_byte((uint8_t)(pc + 2));
            *site = pc; *frame = 2;
            s_t.pc = pc + 3;
            return;
        }
        /* JMP (abs,x), a jump table in the code bank, as a tail (entity_gravity_and_ground_contact_tick's AI behaviours,
         * $8F:CD2E): the C names the entry, as for JSR (abs,x) above; frame 0, the ROM code finishes the routine */
        if (op == 0x7C) {
            const uint32_t jbank = pc & 0xFF0000u, at = jbank | (uint16_t)(rom16(pc + 1) + s_t.x);
            if (s_t.kx && !same_code(jbank | bus16(at), target)) stop_at("JMP (abs,x) to another entry than the C calls", pc);
            g_soe_cost_insns++;
            step(6, 3); data(s_t.kx ? at : jbank | rom16(pc + 1), 2);
            *site = pc; *frame = 0;
            s_t.pc = target;
            return;
        }
        /* a tail: JMP, JML, BRA or BRL to the target. Charged; frame 0 tells the caller the C ends here (also when the walk
         * reaches the target itself, above). */
        const uint32_t bank = pc & 0xFF0000u;
        const bool tail = (op == 0x4C && same_code(bank | rom16(pc + 1), target))
            || (op == 0x5C && same_code(rom16(pc + 1) | (uint32_t)rom8(pc + 3) << 16, target))
            || (op == 0x80 && same_code(bank | (uint16_t)(pc + 2 + (int8_t)rom8(pc + 1)), target))
            || (op == 0x82 && same_code(bank | (uint16_t)(pc + 3 + (int16_t)rom16(pc + 1)), target));
        if (tail) {
            walk_traced();
            *site = pc; *frame = 0;
            return;
        }
        if (s_t.done || n > 512) stop_at("call not reached", pc);
        s_t.landed = false;
        walk_traced();
    }
}
void soe_cost_returned(uint16_t s, bool m16, bool x16, uint8_t db, uint16_t d, uint16_t a, uint16_t x, uint16_t y, uint8_t p) {
    s_t.s = s; s_t.m16 = m16; s_t.x16 = x16; s_t.db = db; s_t.d = d;
    s_t.a = a; s_t.x = x; s_t.y = y; s_t.p = p;
    s_t.ka = s_t.kx = s_t.ky = s_t.kp = true;
    s_t.landed = true;
}

bool soe_cost_tail_frame(unsigned *frame) {
    *frame = s_t.frame[s_t.depth];
    return s_t.s == s_t.in_s[s_t.depth] && !s_t.moved_s && !s_t.own_return;
}
void soe_cost_tail_returned(uint16_t s, bool m16, bool x16, uint8_t db, uint16_t d, uint16_t a, uint16_t x, uint16_t y, uint8_t p) {
    soe_cost_returned(s, m16, x16, db, d, a, x, y, p);
    if (!s_t.depth) { s_t.done = true; return; }
    s_t.pc = s_t.ret[--s_t.depth];
}

/* The operand address an absolute or long instruction names, or -1. */
static int32_t operand_addr(uint32_t pc, uint8_t op) {
    const uint8_t mode = op & 0x1F;
    if ((op & 0x03) == 0x01 && (mode == 0x0D || mode == 0x19 || mode == 0x1D)) return rom16(pc + 1);
    if ((op & 0x03) == 0x03 && (mode == 0x0F || mode == 0x1F)) return rom16(pc + 1);
    switch (op) {
    case 0x8E: case 0x8C: case 0xAE: case 0xAC: case 0x9C: case 0x9E: case 0x2C: case 0xBC: case 0xBE: return rom16(pc + 1);
    default: return -1;
    }
}
void soe_cost_io(uint16_t addr, uint32_t *pc_out, unsigned *cycles, unsigned *len, unsigned *bytes) {
    for (int n = 0;; n++) {
        const uint32_t pc = s_t.pc;
        const uint8_t op = rom8(pc);
        const int32_t a = operand_addr(pc, op);
        if (a >= 0 && (uint16_t)a == addr) {
            const SoeCostTrace keep = s_t;
            s_t.cycles = s_t.fetches = s_t.data = 0;
            walk_core();
            *cycles = (unsigned)s_t.cycles; *len = (unsigned)s_t.fetches;
            const bool idx = op == 0xBC || op == 0xBE || (op & 0x1F) == 0x19 || (op & 0x1F) == 0x1D || (op & 0x1F) == 0x1F;
            const bool xreg = op == 0x8E || op == 0x8C || op == 0xAE || op == 0xAC || op == 0xBC || op == 0xBE;
            *bytes = xreg ? (keep.x16 ? 2u : 1u) : (keep.m16 ? 2u : 1u);
            (void)idx;
            s_t = keep;
            track(pc, op);
            *pc_out = pc;
            return;
        }
        if (s_t.done || n > 512) stop_at("I/O access not reached", pc);
        s_t.landed = false;
        walk_traced();
    }
}
/* The C's MVN/MVP (soe_block_move): the walk goes to the move, takes A, X and Y from the C (it loses them through
 * memory loads) and walks the move itself, 7 cycles a byte. */
void soe_cost_move(uint16_t a, uint16_t x, uint16_t y) {
    for (int n = 0;; n++) {
        const uint8_t op = rom8(s_t.pc);
        if (op == 0x54 || op == 0x44) break;
        if (s_t.done || n > 512) stop_at("block move not reached", s_t.pc);
        s_t.landed = false;
        walk_traced();
    }
    s_t.a = a; s_t.x = x; s_t.y = y;
    s_t.ka = s_t.kx = s_t.ky = true;
    s_t.landed = false;
    walk_traced();
}
uint32_t soe_cost_to_stp(void) {
    for (int n = 0;; n++) {
        const uint8_t op = rom8(s_t.pc);
        if (op == 0xDB || op == 0x00 || op == 0x02) return s_t.pc;   /* STP, BRK, COP: each halts this game's CPU (soe.h) */
        if (s_t.done || n > 512) stop_at("STP, BRK or COP not reached", s_t.pc);
        s_t.landed = false;
        walk_traced();
    }
}
void soe_cost_tcs(uint16_t pc, uint16_t a) {
    for (int n = 0;; n++) {
        if ((s_t.pc & 0xFFFF) == pc && rom8(s_t.pc) == 0x1B) break;
        if (s_t.done || n > 512) stop_at("TCS not reached", s_t.pc);
        s_t.landed = false;
        walk_traced();
    }
    s_t.a = a; s_t.ka = true;
    s_t.moved_s = true;
    s_t.landed = false;
    walk_traced();
}
/* The walk goes to an instruction the C names (24-bit) and stops before it. */
static void walk_to(uint32_t at) {
    s_t.want = 0;                      /* no branch lies between: the C has marked the last one's target */
    for (int n = 0; (s_t.pc & 0xFFFF) != (at & 0xFFFF); n++) {
        if (s_t.done || n > 512) stop_at("stack instruction not reached", s_t.pc);
        s_t.landed = false;
        walk_traced();
    }
}
/* soe.h soe_txs: TXS, as soe_cost_tcs. */
void soe_cost_txs(uint32_t at, uint16_t x) {
    walk_to(at);
    if (rom8(s_t.pc) != 0x9A) stop_at("TXS not reached", s_t.pc);
    s_t.x = x; s_t.kx = true;
    s_t.moved_s = true;
    s_t.landed = false;
    walk_traced();
}
/* soe.h soe_pull8/16, soe_stack8/16, soe_s: S and the bytes above it, as the instruction at `at` will read them. */
uint16_t soe_cost_stack(uint32_t at, bool pull) {
    walk_to(at);
    const uint16_t s = (uint16_t)(s_t.s + (pull ? 1 : rom8(s_t.pc + 1)));
    if (pull) s_t.own_return = true;
    return (uint16_t)(g_ram[s] | g_ram[(uint16_t)(s + 1)] << 8);
}
uint16_t soe_cost_s(uint32_t at) { walk_to(at); return s_t.s; }
void soe_cost_own_return(void) { s_t.own_return = true; }
uint32_t soe_cost_to_return(void) {
    s_t.want = 0;   /* past the last mark, as soe_cost_end */
    for (int n = 0;; n++) {
        const uint8_t op = rom8(s_t.pc);
        if (!s_t.depth && (op == 0x6B || op == 0x60)) return s_t.pc;
        if (s_t.done || n > 512) stop_at("the routine's return not reached", s_t.pc);
        s_t.landed = false;
        walk_traced();
    }
}
void soe_cost_skip(unsigned len) { g_soe_cost_insns++; s_t.pc += len; s_t.landed = true; s_t.marked = false; }

/* The cost so far, for a binding that charges as it goes. */
void soe_cost_take(SoeCostTrace *out) {
    *out = s_t;
    s_t.cycles = s_t.fetches = s_t.data = 0;
}

/* SOE_COST_TRACE=1: each walked instruction and what it costs, against the interpreter's SNESRECOMP_CYC_WATCH lines. */
uint64_t g_soe_cost_insns;   /* instructions walked: the ROM instructions the C ran in their place (SOE_HLE_STATS) */
static void walk_traced(void) {
    static int on = -1;
    g_soe_cost_insns++;
    if (on < 0) on = getenv("SOE_COST_TRACE") != NULL;
    if (!on) { walk_one(); return; }
    const uint32_t pc = s_t.pc;
    const uint64_t before = 6 * s_t.cycles + s_t.data;
    walk_one();
    fprintf(stderr, "[wk] %06X %llu\n", (unsigned)pc, (unsigned long long)(6 * s_t.cycles + s_t.data - before));
}

void soe_at(uint16_t pc) {
    static int trace = -1;
    if (trace < 0) trace = getenv("SOE_COST_TRACE") != NULL;
    s_t.want = pc;
    if (trace) fprintf(stderr, "[wk] @%04X\n", pc);
    if (!s_t.started) {
        s_t.started = true;
        if ((s_t.pc & 0xFFFF) != pc) stop_at("first mark is not the entry", s_t.pc);
        s_t.want = 0;
        return;
    }
    if (s_t.landed && (s_t.pc & 0xFFFF) == pc) { s_t.landed = false; s_t.marked = true; s_t.want = 0; passed(); return; }
    s_t.landed = false;
    for (int n = 0;; n++) {
        walk_traced();
        /* reached: a loop's branch back to it is not taken again on the way out, unless the C marks it again */
        if ((s_t.pc & 0xFFFF) == pc) { s_t.marked = true; s_t.want = 0; passed(); return; }
        if (s_t.done || n > 512) stop_at("mark not reached", s_t.pc);
    }
}

/* From the last mark to the routine's return. */
void soe_cost_end(SoeCostTrace *out) {
    s_t.want = 0;
    for (int n = 0; !s_t.done; n++) {
        walk_traced();
        if (n > 512) stop_at("no return after the last mark", s_t.pc);
    }
    *out = s_t;
}
