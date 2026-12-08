/*
 * $80:9033 direct_sprite_draw_oam and $80:9040 oam_meta_sprite_assembler_with_clipping (knowledge/routines), RTL, both.
 *
 * Puts one sprite frame into the OAM buffer: every chunk of the frame record at [$26], placed at the screen position
 * $02 / $04, with the attribute base $06 and the mask $07. The two entries differ only in the mask: the first sets it
 * to $CE, the second keeps the caller's and clears its bit 0 (a chunk then cannot pick the second name table). Both
 * return at once when the frame has no chunks.
 *
 * The frame record: byte 0 = the chunks, byte 1 = the offset of the first chunk, and with 3 chunks or more bytes 2-5
 * a box (x, y signed; width, height) around them. A chunk is 5 bytes: flags (bit 0: 16x16), x and y (signed, from
 * the position), and the graphic block it shows (16-bit). Each block is looked up in the 8x8 or 16x16 VRAM tile cache
 * (an LRU list each); a block not there is uploaded by obj_tile_allocate / obj_16x16_tile_allocate while the frame's
 * upload budget $D8 lasts (3 a tile, 7 a 16x16 tile); without budget or a free slot the chunk is skipped.
 *
 * Three ways through, from the box:
 *   - off screen: nothing is drawn;
 *   - fully on screen (`oam_sprite_composite_blit_and_clip`, $92EB): chunk positions are added in 8 bits, no test;
 *   - otherwise and for frames without a box (`sprite_slice_clip_and_emit`, $90F8): each chunk is tested against the
 *     screen (8x8: X and Y from -7, 16x16: from -15; X below 256, Y below 224) and gets its 9th X bit in high OAM.
 * The loop also ends when 128 entries are used ($D4 >= 2). These pieces have knowledge entries of their own; they are
 * one routine: its pieces jump into each other, and only the two entries are called.
 *
 * Leaves 16-bit A, X, Y; A's high byte as the last 16-bit operation or the allocator left it, X and Y with a high byte
 * of 0 (from the last SEP #$31); DB the caller's, N Z from it; C and V as the last instruction that set them.
 *
 * In the recomp's walk an 8-bit index loaded from memory has to be named (SOE_LOAD): the cache hit's `LDY $7D51,x`
 * and `LDY $97A9,x` before `SEP #$30; LDX $96A5,y`.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   oam_meta_sprite_assembler_with_clipping ($809040) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  516 instructions (1084 bytes)
 * - Compiled C ASM:   114 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   0.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      569dfecad05be181
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

/* The direct page, for this routine. */
#define DP_SCREEN_X      0x02    /* the frame's position on screen, 16-bit */
#define DP_SCREEN_Y      0x04
#define DP_ATTR_BASE     0x06    /* added to each chunk's attribute byte: palette, priority */
#define DP_ATTR_MASK     0x07    /* the chunk's attribute bits that are kept */
#define DP_BOX_LEFT      0x12
#define DP_BOX_TOP       0x14
#define DP_OAM_X         0x16    /* 16-bit X when clipped (the high byte's bit 7 is X's 9th bit); X then Y otherwise */
#define DP_OAM_X_HIGH    0x17
#define DP_OAM_Y         0x18
#define DP_FRAME         0x26    /* 24-bit pointer to the frame record */
#define DP_OAM_CURSOR    0xD3    /* byte offset of the next low OAM entry */
#define DP_OAM_CURSOR_HI 0xD4    /* 2 or more: 128 entries used */
#define DP_HIGH_CURSOR   0xD5    /* the high OAM byte being filled, as an offset from LOW_OAM_TABLE_BUF */
#define DP_HIGH_BIT      0xD7    /* this entry's X9 bit in it: 1, 4, $10, $40 (the size bit is the one above) */
#define DP_TILE_BUDGET   0xD8    /* uploads left this frame */
#define DP_VRAM_SLOT     0xDB    /* the cache slot the chunk's block is in */
#define DP_BLOCK         0xDD    /* the chunk's graphic block, 16-bit */
#define DP_CHUNK_FLAGS   0xDF
#define DP_CHUNKS_LEFT   0xE0
#define DP_CHUNK_OFFSET  0xE1

#define CHUNK_SIZE_MINUS_1 4     /* added with the carry SEP #$31 sets: the next chunk is 5 bytes on */
#define BOXED_CHUNKS       3     /* from this many chunks on, the record has a box */
#define DIRECT_ATTR_MASK   0xCE
#define SCREEN_WIDTH       0x0100
#define SCREEN_HEIGHT      0x00E0
#define LEFT_8X8           0xFFF9  /* -7: an 8x8 chunk still shows a column */
#define LEFT_16X16         0xFFF1  /* -15 */

/* The two VRAM tile caches: lookup by block, the block in each slot, LRU links, the tail, a slot's fresh mark. */
typedef struct {
    uint16_t lookup, block_of_slot, prev, next, tail, head;
    uint8_t cost, none_free, fresh;
} TileCache;

/* The 8x8 cache (slots $00-$7F, $80 = none free) or the 16x16 one (slots $00-$5F, $60 = none free). */
static TileCache tile_cache(bool big)
{
    TileCache c;

    c.lookup = big ? TIER2_TILE_SLOT_LOOKUP_ADDR : TIER1_TILE_SLOT_LOOKUP_ADDR;
    c.block_of_slot = big ? TIER2_CACHE_SLOT_TILES_ADDR : TIER1_CACHE_SLOT_TILES_ADDR;
    c.prev = big ? VRAM_TILE_LRU_PREV_ADDR : OBJ_TILE_LRU_PREV_ADDR;
    c.next = big ? VRAM_TILE_LRU_NEXT_ADDR : OBJ_TILE_LRU_NEXT_ADDR;
    c.tail = big ? VRAM_TILE_LRU_MOST_RECENT_ADDR : TIER1_LRU_TAIL_NODE_ADDR;
    c.head = big ? VRAM_TILE_LRU_HEAD_ADDR : TIER1_LRU_HEAD_NODE_ADDR;
    c.cost = big ? 7 : 3;
    c.none_free = big ? 0x60 : 0x80;
    c.fresh = big ? 0x61 : 0x81;
    return c;
}

#define OBJ_TILE_ALLOCATE        0x80A4B5UL   /* obj_tile_allocate: uploads an 8x8 block into the LRU slot, RTS */
#define OBJ_16X16_TILE_ALLOCATE  0x8096FEUL   /* obj_16x16_tile_allocate: the same for a 16x16 block, RTS */
#define SLOT_16X16_NAME_HIGH     0x809479UL   /* per 16x16 slot: bit 0 of the attribute (the second name table) */
#define SLOT_16X16_NAME_LOW      0x8094D9UL   /* per 16x16 slot: its tile number */

/* ---- The CPU steps the routine is made of ---- */

static inline bool index16(soe_regs r) { return !(r->p & SOE_X); }
static inline void sep(soe_regs r, uint8_t bits)
{
    r->p |= bits;
    if (bits & SOE_X) { r->x &= 0x00FF; r->y &= 0x00FF; }
}
static inline void rep(soe_regs r, uint8_t bits) { r->p = (uint8_t)(r->p & ~bits); }
static inline void lda8(soe_regs r, uint8_t v) { soe_set_a8(r, v); soe_nz8(r, v); }
static inline void lda16(soe_regs r, uint16_t v) { r->a = v; soe_nz16(r, v); }
static inline uint16_t index_value(soe_regs r, uint16_t v)
{
    v = index16(r) ? v : (uint16_t)(v & 0x00FF);
    if (index16(r)) soe_nz16(r, v); else soe_nz8(r, (uint8_t)v);
    return v;
}
static inline uint16_t dp_index(soe_regs r, uint8_t offset) { return index_value(r, index16(r) ? DP16(r, offset) : DP8(r, offset)); }
static inline void store_index(soe_regs r, uint8_t offset, uint16_t v)
{
    if (index16(r)) DP16(r, offset) = v; else DP8(r, offset) = (uint8_t)v;
}
/* ROR A, 8-bit: the carry in at bit 7, bit 0 out to the carry. */
static inline void ror8(soe_regs r)
{
    uint8_t a = SOE_A8(r), out = (uint8_t)(a >> 1 | (r->p & SOE_C ? 0x80 : 0));
    soe_carry(r, (a & 1) != 0);
    lda8(r, out);
}
/* ASL A, 8-bit. */
static inline uint8_t asl8(soe_regs r)
{
    uint8_t a = SOE_A8(r), out = (uint8_t)(a << 1);
    soe_carry(r, (a & 0x80) != 0);
    lda8(r, out);
    return out;
}
/* BIT dp, 8-bit: N and V from the byte, Z from A & the byte. */
static inline void bit8_mem(soe_regs r, uint8_t m)
{
    r->p = (uint8_t)((r->p & ~(SOE_N | SOE_V | SOE_Z)) | (m & (SOE_N | SOE_V)) | ((SOE_A8(r) & m) == 0 ? SOE_Z : 0));
}
/* CMP #imm, 16-bit; N of the difference, the way BMI / BPL read it. */
static inline bool cmp_minus(soe_regs r, uint16_t imm)
{
    soe_cmp16(r, r->a, imm);
    return (r->p & SOE_N) != 0;
}

/* LDA [$26],y (bytes of the frame record). */
static inline uint8_t frame_u8(soe_regs r) { return LONG8(SOE_DPPTR(r, DP_FRAME) + r->y); }
static inline uint16_t frame_u16(soe_regs r) { return LONG16(SOE_DPPTR(r, DP_FRAME) + r->y); }
static inline void iny(soe_regs r) { r->y = index_value(r, (uint16_t)(r->y + 1)); }
static inline void inx(soe_regs r) { r->x = index_value(r, (uint16_t)(r->x + 1)); }

/*
 * LDA [$26],y; ORA #$FF00; BIT #$0080; BNE j; AND #$00FF; j: a signed byte of the record in 16-bit A. True when it
 * is negative: the BNE is taken (the caller marks j).
 */
static bool lda_signed_word(soe_regs r)
{
    uint16_t v = (uint16_t)(frame_u16(r) | 0xFF00);
    lda16(r, v);
    if (v & 0x0080) return true;
    lda16(r, (uint16_t)(v & 0x00FF));
    return false;
}
/* LDA [$26],y in 8 bits, REP #$31, BMI j; AND #$00FF; BRA; j: ORA #$FF00: the same from an 8-bit load. */
static bool lda_signed_byte(soe_regs r)
{
    uint8_t b = frame_u8(r);
    lda8(r, b);
    rep(r, SOE_M | SOE_X | SOE_C);
    lda16(r, b & 0x80 ? (uint16_t)(r->a | 0xFF00) : (uint16_t)(r->a & 0x00FF));
    return (b & 0x80) != 0;
}
/* LDA [$26],y; AND #$00FF: an unsigned byte (the box's size) in 16-bit A. */
static inline void lda_unsigned_byte(soe_regs r) { lda16(r, (uint16_t)(frame_u16(r) & 0x00FF)); }

/* ---- The tile caches ---- */

/*
 * From `LDA <lookup>,x` with the block in X, 16-bit: whether the block's slot holds it (CMP <block_of_slot>,y; BNE).
 * Leaves A = the block, Y = the slot * 2, X = the block.
 */
static bool cache_has(soe_regs r, const TileCache *c)
{
    uint16_t slot2;

    lda16(r, (uint16_t)(ABSI16(r, c->lookup, r->x) & 0x00FF));
    slot2 = (uint16_t)(r->a << 1);
    soe_carry(r, (r->a & 0x8000) != 0);
    lda16(r, slot2);
    r->y = index_value(r, slot2);
    lda16(r, r->x);
    soe_cmp16(r, r->a, ABSI16(r, c->block_of_slot, r->y));
    return r->a == ABSI16(r, c->block_of_slot, r->y);
}

/*
 * The hit ($916C, $924B, $933D, $93E7): the slot moves to the tail of the LRU list and gets its fresh mark.
 * LDY lookup,x; SEP #$30; STY $DB; unlink; link after the tail; REP #$10.
 */
static void cache_touch(soe_regs r, const TileCache *c, uint16_t load_pc)
{
    uint8_t slot, prev, next, tail;

    r->y = index_value(r, ABSI16(r, c->lookup, r->x));
    SOE_LOAD(load_pc, r->y);
    (void)load_pc;
    sep(r, SOE_M | SOE_X);
    slot = (uint8_t)r->y;
    DP8(r, DP_VRAM_SLOT) = slot;
    prev = ABSI8(r, c->prev, slot);
    r->x = index_value(r, prev);
    next = ABSI8(r, c->next, slot);
    lda8(r, next);
    ABSI8(r, c->next, prev) = next;                          /* prev.next = slot.next */
    r->y = index_value(r, next);
    lda8(r, prev);
    ABSI8(r, c->prev, next) = prev;                          /* next.prev = slot.prev */
    tail = ABS8(r, c->tail);
    r->x = index_value(r, tail);
    lda8(r, slot);
    ABSI8(r, c->next, tail) = slot;                          /* tail.next = slot */
    ABS8(r, c->tail) = slot;
    r->y = index_value(r, slot);
    lda8(r, tail);
    ABSI8(r, c->prev, slot) = tail;                          /* slot.prev = old tail */
    lda8(r, c->fresh);
    ABSI8(r, c->next, slot) = c->fresh;
    rep(r, SOE_X);
}

/*
 * The miss, part 1: SEP #$31; LDA $D8; SBC #cost; BCC fail. False when the frame's upload budget is spent (the caller
 * marks `fail`; on true it marks the fall-through, since the next branch has the same target).
 */
static bool cache_budget(soe_regs r, const TileCache *c)
{
    sep(r, SOE_M | SOE_X | SOE_C);
    lda8(r, DP8(r, DP_TILE_BUDGET));
    soe_set_a8(r, soe_sbc8(r, SOE_A8(r), c->cost));
    return (r->p & SOE_C) != 0;
}
/*
 * Part 2: LDY head; CPY #none_free; BEQ fail; STA $D8; STY $DB; JSR the allocator (it uploads the block into the
 * least recently used slot); SEP #$20. False when no slot is free.
 */
static bool cache_load(soe_regs r, const TileCache *c, uint32_t allocator)
{
    r->y = index_value(r, ABS8(r, c->head));
    soe_cmp8(r, (uint8_t)r->y, c->none_free);
    if ((uint8_t)r->y == c->none_free) return false;
    DP8(r, DP_TILE_BUDGET) = SOE_A8(r);
    DP8(r, DP_VRAM_SLOT) = (uint8_t)r->y;
    soe_call_rts(allocator, r);
    sep(r, SOE_M);
    return true;
}

/* LDA [$26],y (16-bit, the block); STA $DD; TAX. */
static void load_block(soe_regs r)
{
    lda16(r, frame_u16(r));
    DP16(r, DP_BLOCK) = r->a;
    r->x = index_value(r, r->a);
}

/* LDA $DF; AND $07; CLC; ADC $06: the chunk's attribute byte. */
static uint8_t chunk_attribute(soe_regs r)
{
    lda8(r, (uint8_t)(DP8(r, DP_CHUNK_FLAGS) & DP8(r, DP_ATTR_MASK)));
    soe_carry(r, false);
    lda8(r, soe_adc8(r, SOE_A8(r), DP8(r, DP_ATTR_BASE)));
    return SOE_A8(r);
}

/* ORA.L name_high,x; XBA; LDA.L name_low,x; REP #$31; STA $ABE0,y; ...: the 16x16 slot's tile number and attribute. */
static void store_16x16_name(soe_regs r)
{
    lda8(r, (uint8_t)(SOE_A8(r) | ROM8(SLOT_16X16_NAME_HIGH + r->x)));
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    soe_nz8(r, (uint8_t)r->a);
    lda8(r, ROM8(SLOT_16X16_NAME_LOW + r->x));
    rep(r, SOE_M | SOE_X | SOE_C);
    ABSI16(r, LOW_OAM_TABLE_BUF_ADDR + 2, r->y) = r->a;
}

/* TYA or TXA; ADC #$0004; STA $D3; SEP #$20: the cursor on to the next entry (C clear from the REP #$31). */
static void advance_cursor(soe_regs r, uint16_t entry)
{
    lda16(r, entry);
    lda16(r, soe_adc16(r, r->a, 4));
    DP16(r, DP_OAM_CURSOR) = r->a;
    sep(r, SOE_M);
}

/*
 * LDX $D5; LDA $D7; ASL A; BMI next_byte; ASL A; STA $D7: moves to this entry's two bits in high OAM. False when they
 * are in the next byte (the caller goes on at next_byte, A = $D7 shifted once); true with A = the new $D7, X = $D5.
 */
static bool high_bits_same_byte(soe_regs r)
{
    r->x = dp_index(r, DP_HIGH_CURSOR);
    lda8(r, DP8(r, DP_HIGH_BIT));
    if (asl8(r) & 0x80) return false;
    DP8(r, DP_HIGH_BIT) = asl8(r);
    return true;
}
/* INX; STX $D5; LDA #$01; STA $D7: the next high OAM byte. */
static void next_high_byte(soe_regs r)
{
    inx(r);
    store_index(r, DP_HIGH_CURSOR, r->x);
    lda8(r, 1);
    DP8(r, DP_HIGH_BIT) = 1;
}

/* ---- Chunks tested against the screen ($90F8-$92EA) ---- */

/* $91B6: an 8x8 entry at $16, $18 with the slot in $DB; X9 from $17's sign. */
static void emit_clipped_8x8(soe_regs r)
{
    uint16_t entry = dp_index(r, DP_OAM_CURSOR);

    r->x = entry;
    lda8(r, DP8(r, DP_OAM_X));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, entry) = SOE_A8(r);
    lda8(r, DP8(r, DP_OAM_Y));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 1, entry) = SOE_A8(r);
    lda8(r, DP8(r, DP_VRAM_SLOT));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 2, entry) = SOE_A8(r);
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 3, entry) = chunk_attribute(r);
    inx(r); inx(r); inx(r); inx(r);
    store_index(r, DP_OAM_CURSOR, r->x);
    if (high_bits_same_byte(r)) {
        bit8_mem(r, DP8(r, DP_OAM_X_HIGH));
        if (!(r->p & SOE_N)) {
            SOE_AT(0x91FA);
            return;
        }
        lda8(r, (uint8_t)(SOE_A8(r) | ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x)));
        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
        return;
    }
    SOE_AT(0x91EE);
    next_high_byte(r);
    lda8(r, (uint8_t)(SOE_A8(r) & DP8(r, DP_OAM_X_HIGH)));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
}

/* $9295: a 16x16 entry; its size bit, and X9 from $17's sign. */
static void emit_clipped_16x16(soe_regs r)
{
    r->y = dp_index(r, DP_OAM_CURSOR);
    lda8(r, DP8(r, DP_OAM_Y));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 1, r->y) = SOE_A8(r);
    lda8(r, DP8(r, DP_OAM_X));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->y) = SOE_A8(r);
    chunk_attribute(r);
    r->x = dp_index(r, DP_VRAM_SLOT);
    store_16x16_name(r);
    advance_cursor(r, r->y);
    if (high_bits_same_byte(r)) {
        asl8(r);                                             /* the size bit, one above X9 */
        bit8_mem(r, DP8(r, DP_OAM_X_HIGH));
        if (!(r->p & SOE_N)) {
            SOE_AT(0x92D1);
        } else {
            lda8(r, (uint8_t)(SOE_A8(r) | DP8(r, DP_HIGH_BIT)));
        }
        lda8(r, (uint8_t)(SOE_A8(r) | ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x)));
        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
        return;
    }
    SOE_AT(0x92DA);
    next_high_byte(r);
    lda8(r, (uint8_t)(SOE_A8(r) & DP8(r, DP_OAM_X_HIGH)));
    lda8(r, (uint8_t)(SOE_A8(r) | 0x02));
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
}

/*
 * $911E (8x8) and $91FD (16x16): one chunk, Y at its flags. Every way out goes on with the next chunk ($9101); the
 * way out is marked here.
 */
static void clipped_chunk(soe_regs r, bool big)
{
    uint16_t left = big ? LEFT_16X16 : LEFT_8X8;
    TileCache c = tile_cache(big);

    iny(r);
    if (lda_signed_byte(r)) {
        if (big) SOE_AT(0x9209); else SOE_AT(0x912A);
    }
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_SCREEN_X)));
    /* Four branches to the same place: each one not taken is marked, or the walk takes the first. An 8x8 chunk
     * branches to $9101 (the loop marks it), a 16x16 one to $927A (JMP $9101). */
    if (cmp_minus(r, left)) {
        if (big) SOE_AT(0x927A);
        return;
    }
    if (big) SOE_AT(0x9213); else SOE_AT(0x9134);
    if (!cmp_minus(r, SCREEN_WIDTH)) {
        if (big) SOE_AT(0x927A);
        return;
    }
    if (big) SOE_AT(0x9218); else SOE_AT(0x9139);
    DP16(r, DP_OAM_X) = r->a;
    iny(r);
    if (lda_signed_word(r)) {
        if (big) SOE_AT(0x9228); else SOE_AT(0x9149);
    }
    soe_carry(r, false);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_SCREEN_Y)));
    if (cmp_minus(r, left)) {
        if (big) SOE_AT(0x927A);
        return;
    }
    if (big) SOE_AT(0x9230); else SOE_AT(0x9151);
    if (!cmp_minus(r, SCREEN_HEIGHT)) {
        if (big) SOE_AT(0x927A);
        return;
    }
    if (big) SOE_AT(0x9235); else SOE_AT(0x9156);
    DP16(r, DP_OAM_Y) = r->a;
    iny(r);
    load_block(r);
    if (cache_has(r, &c)) {
        cache_touch(r, &c, big ? 0x924B : 0x916C);
    } else {
        if (big) SOE_AT(0x927D); else SOE_AT(0x919E);
        if (!cache_budget(r, &c)) {
            if (big) SOE_AT(0x927A); else SOE_AT(0x919B);
            return;
        }
        if (big) SOE_AT(0x9285); else SOE_AT(0x91A6);
        if (!cache_load(r, &c, big ? OBJ_16X16_TILE_ALLOCATE : OBJ_TILE_ALLOCATE)) {
            if (big) SOE_AT(0x927A); else SOE_AT(0x919B);
            return;
        }
    }
    if (big) emit_clipped_16x16(r); else emit_clipped_8x8(r);
}

/* $90F8 with 8-bit A, X, Y: the chunks one by one, each tested. */
static void place_clipped(soe_regs r, uint8_t entry_db);

/* ---- Chunks of a frame fully on screen ($92EB-$9478) ---- */

/* $9387: an 8x8 entry; no X9 (the frame is on screen), the high bits stay 0. */
static void emit_onscreen_8x8(soe_regs r)
{
    lda8(r, DP8(r, DP_VRAM_SLOT));
    r->x = dp_index(r, DP_OAM_CURSOR);
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 2, r->x) = SOE_A8(r);
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR + 3, r->x) = chunk_attribute(r);
    rep(r, SOE_M | SOE_X | SOE_C);
    lda16(r, DP16(r, DP_OAM_X));
    ABSI16(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = r->a;
    advance_cursor(r, r->x);
    lda8(r, DP8(r, DP_HIGH_BIT));
    if (asl8(r) & 0x80) {
        SOE_AT(0x93B2);
        r->x = dp_index(r, DP_HIGH_CURSOR);
        next_high_byte(r);
        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = 0;
        return;
    }
    DP8(r, DP_HIGH_BIT) = asl8(r);
}

/* $9431: a 16x16 entry; only its size bit. */
static void emit_onscreen_16x16(soe_regs r)
{
    r->y = dp_index(r, DP_OAM_CURSOR);
    chunk_attribute(r);
    r->x = dp_index(r, DP_VRAM_SLOT);
    store_16x16_name(r);
    lda16(r, DP16(r, DP_OAM_X));
    ABSI16(r, LOW_OAM_TABLE_BUF_ADDR, r->y) = r->a;
    advance_cursor(r, r->y);
    if (high_bits_same_byte(r)) {
        asl8(r);
        lda8(r, (uint8_t)(SOE_A8(r) | ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x)));
        ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
        return;
    }
    SOE_AT(0x946B);
    next_high_byte(r);
    asl8(r);
    ABSI8(r, LOW_OAM_TABLE_BUF_ADDR, r->x) = SOE_A8(r);
}

/* $9315 (8x8) and $93C1 (16x16): one chunk, Y at its flags; positions added in 8 bits. */
static void onscreen_chunk(soe_regs r, bool big)
{
    TileCache c = tile_cache(big);

    iny(r);
    lda8(r, frame_u8(r));
    soe_carry(r, false);
    lda8(r, soe_adc8(r, SOE_A8(r), DP8(r, DP_SCREEN_X)));
    DP8(r, DP_OAM_X) = SOE_A8(r);
    iny(r);
    lda8(r, frame_u8(r));
    soe_carry(r, false);
    lda8(r, soe_adc8(r, SOE_A8(r), DP8(r, DP_SCREEN_Y)));
    DP8(r, DP_OAM_X_HIGH) = SOE_A8(r);
    rep(r, SOE_M | SOE_X);
    iny(r);
    load_block(r);
    if (cache_has(r, &c)) {
        cache_touch(r, &c, big ? 0x93E7 : 0x933D);
    } else {
        if (big) SOE_AT(0x9419); else SOE_AT(0x936F);
        if (!cache_budget(r, &c)) {
            if (big) SOE_AT(0x9416); else SOE_AT(0x936C);
            return;
        }
        if (big) SOE_AT(0x9421); else SOE_AT(0x9377);
        if (!cache_load(r, &c, big ? OBJ_16X16_TILE_ALLOCATE : OBJ_TILE_ALLOCATE)) {
            if (big) SOE_AT(0x9416); else SOE_AT(0x936C);
            return;
        }
    }
    if (big) emit_onscreen_16x16(r); else emit_onscreen_8x8(r);
}

/* ---- The loop over chunks, both ways ---- */

/* $90F2 / $92F6 (the caller marks it): PLB and REP #$30, the caller's DB back. */
static void leave(soe_regs r, uint8_t entry_db)
{
    rep(r, SOE_M | SOE_X);
    r->db = entry_db;
    soe_nz8(r, entry_db);
}

/*
 * The loop both ways share: LDY #$01; LDA [$26],y; STA $E1; TAY, then per chunk (head at `head`): LDA $D4; BIT #$FE;
 * BNE out; LDA [$26],y; STA $DF; ROR A; a 16x16 chunk or an 8x8 one; then (`next`) SEP #$31; DEC $E0; BEQ out;
 * LDA $E1; ADC #$04; TAY; STY $E1.
 */
static void each_chunk(soe_regs r, uint8_t entry_db, bool clipped)
{
    uint8_t offset;

    r->y = index_value(r, 1);
    lda8(r, frame_u8(r));
    DP8(r, DP_CHUNK_OFFSET) = SOE_A8(r);
    r->y = index_value(r, SOE_A8(r));
    for (;;) {
        if (clipped) SOE_AT_LOOP(0x910E, r); else SOE_AT_LOOP(0x930A, r);
        lda8(r, DP8(r, DP_OAM_CURSOR_HI));
        soe_bit_imm(r, SOE_A8(r), 0xFE);
        if (SOE_A8(r) & 0xFE) {
            if (clipped) SOE_AT(0x90F2); else SOE_AT(0x92F6);
            leave(r, entry_db);
            return;
        }
        lda8(r, frame_u8(r));
        DP8(r, DP_CHUNK_FLAGS) = SOE_A8(r);
        ror8(r);
        if (r->p & SOE_C) {
            if (clipped) SOE_AT(0x91FD); else SOE_AT(0x92FA);
            if (clipped) clipped_chunk(r, true); else onscreen_chunk(r, true);
        } else {
            if (clipped) SOE_AT(0x911E);
            if (clipped) clipped_chunk(r, false); else onscreen_chunk(r, false);
        }
        if (clipped) SOE_AT(0x9101); else SOE_AT(0x92FD);
        sep(r, SOE_M | SOE_X | SOE_C);
        DP8(r, DP_CHUNKS_LEFT) = (uint8_t)(DP8(r, DP_CHUNKS_LEFT) - 1);
        soe_nz8(r, DP8(r, DP_CHUNKS_LEFT));
        if (DP8(r, DP_CHUNKS_LEFT) == 0) {
            if (clipped) SOE_AT(0x90F2); else SOE_AT(0x92F6);
            leave(r, entry_db);
            return;
        }
        lda8(r, DP8(r, DP_CHUNK_OFFSET));
        offset = soe_adc8(r, SOE_A8(r), CHUNK_SIZE_MINUS_1);
        lda8(r, offset);
        r->y = index_value(r, offset);
        DP8(r, DP_CHUNK_OFFSET) = offset;
    }
}

static void place_clipped(soe_regs r, uint8_t entry_db) { each_chunk(r, entry_db, true); }

/* ---- The box ($9058-$90F7) ---- */

/* LDY #n; LDA [$26],y (16-bit A). */
static inline void ldy_imm(soe_regs r, uint8_t n) { r->y = index_value(r, n); }

/*
 * $9080: the box's vertical test after a horizontal one that did not settle it. Y on screen or partly: the chunks one
 * by one ($90F6); Y off screen: nothing.
 */
static void box_vertical_partial(soe_regs r, uint8_t entry_db)
{
    ldy_imm(r, 3);
    if (lda_signed_word(r)) SOE_AT(0x908F);
    soe_carry(r, false);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_SCREEN_Y)));
    DP16(r, DP_BOX_TOP) = r->a;
    soe_cmp16(r, r->a, SCREEN_HEIGHT);
    if (r->a < SCREEN_HEIGHT) {
        SOE_AT(0x90F6);
    } else {
        if (!(r->p & SOE_N)) { SOE_AT(0x90F2); leave(r, entry_db); return; }
        SOE_AT(0x909B);                                     /* BPL not taken: a BMI to $90F2 follows */
        ldy_imm(r, 5);
        lda_unsigned_byte(r);
        soe_carry(r, false);
        lda16(r, soe_adc16(r, r->a, DP16(r, DP_BOX_TOP)));
        if (r->p & SOE_N) { SOE_AT(0x90F2); leave(r, entry_db); return; }
    }
    sep(r, SOE_M | SOE_X);
    place_clipped(r, entry_db);
}

/* $9058 with 16-bit A (C clear): the box against the screen. */
static void box_test(soe_regs r, uint8_t entry_db)
{
    ldy_imm(r, 2);
    if (lda_signed_word(r)) SOE_AT(0x9069);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_SCREEN_X)));
    DP16(r, DP_BOX_LEFT) = r->a;
    soe_cmp16(r, r->a, SCREEN_WIDTH);
    if (r->a >= SCREEN_WIDTH) {
        /* left edge right of the screen (positive): nothing; left of it: whether the right edge reaches in */
        if (!(r->p & SOE_N)) { SOE_AT(0x90F2); leave(r, entry_db); return; }
        SOE_AT(0x9074);                                     /* BPL not taken: a BMI to $90F2 follows */
        ldy_imm(r, 4);
        lda_unsigned_byte(r);
        soe_carry(r, false);
        lda16(r, soe_adc16(r, r->a, DP16(r, DP_BOX_LEFT)));
        if (r->p & SOE_N) { SOE_AT(0x90F2); leave(r, entry_db); return; }
        box_vertical_partial(r, entry_db);
        return;
    }
    SOE_AT(0x90A9);
    ldy_imm(r, 4);
    lda_unsigned_byte(r);
    soe_carry(r, false);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_BOX_LEFT)));
    soe_cmp16(r, r->a, SCREEN_WIDTH);
    if (r->a >= SCREEN_WIDTH) {
        SOE_AT(0x9080);
        box_vertical_partial(r, entry_db);
        return;
    }
    /* left and right on screen */
    ldy_imm(r, 3);
    if (lda_signed_word(r)) SOE_AT(0x90C7);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_SCREEN_Y)));    /* C clear from the CMP */
    DP16(r, DP_BOX_TOP) = r->a;
    soe_cmp16(r, r->a, SCREEN_HEIGHT);
    if (r->a >= SCREEN_HEIGHT) {
        if (!(r->p & SOE_N)) { SOE_AT(0x90F2); leave(r, entry_db); return; }
        SOE_AT(0x90D2);                                     /* BPL not taken: a BMI to $90F2 follows */
        ldy_imm(r, 5);
        lda_unsigned_byte(r);
        soe_carry(r, false);
        lda16(r, soe_adc16(r, r->a, DP16(r, DP_BOX_TOP)));
        if (r->p & SOE_N) { SOE_AT(0x90F2); leave(r, entry_db); return; }
        sep(r, SOE_M | SOE_X);
        place_clipped(r, entry_db);
        return;
    }
    SOE_AT(0x90E0);
    ldy_imm(r, 5);
    lda_unsigned_byte(r);
    soe_carry(r, false);
    lda16(r, soe_adc16(r, r->a, DP16(r, DP_BOX_TOP)));
    soe_cmp16(r, r->a, SCREEN_HEIGHT);
    if (r->a >= SCREEN_HEIGHT) {
        SOE_AT(0x90F6);
        sep(r, SOE_M | SOE_X);
        place_clipped(r, entry_db);
        return;
    }
    /* the whole box on screen: JMP $92EB, SEP #$30 */
    sep(r, SOE_M | SOE_X);
    each_chunk(r, entry_db, false);
}

/*
 * $904A with 8-bit A = the chunks (not 0): STA $E0; PHB; LDX #$7E; PHX; PLB; CMP #$03; with a box, its test first.
 */
static void draw_frame(soe_regs r)
{
    uint8_t entry_db = r->db, chunks = SOE_A8(r);

    DP8(r, DP_CHUNKS_LEFT) = chunks;
    r->x = index_value(r, 0x7E);
    r->db = 0x7E;
    soe_nz8(r, 0x7E);
    soe_cmp8(r, chunks, BOXED_CHUNKS);
    if (chunks < BOXED_CHUNKS) {
        place_clipped(r, entry_db);
        return;
    }
    SOE_AT(0x9058);
    rep(r, SOE_M | SOE_C);
    box_test(r, entry_db);
}

/* $903D: REP #$30; RTL, the frame had no chunks. */
static void no_chunks(soe_regs r)
{
    rep(r, SOE_M | SOE_X);
}

/*
 * DB: every DB-relative access comes after PHB; LDX #$7E; PHX; PLB, so the caller's DB is only pushed and pulled back.
 * Any DB is safe.
 */
SOE_DB_GATE(direct_sprite_draw_oam) { (void)r; return true; }
SOE_DB_GATE(oam_meta_sprite_assembler_with_clipping) { (void)r; return true; }

/**
 * @brief Draws the sprite frame at [$26] with the mask $CE.
 * @param r the registers; the frame pointer in DP $26, the position in $02 / $04, the attribute base in $06
 */
SOE_BIND(direct_sprite_draw_oam, 0x809033, RTL)
{
    SOE_AT(0x9033);
    sep(r, SOE_M | SOE_X);
    lda8(r, DIRECT_ATTR_MASK);
    DP8(r, DP_ATTR_MASK) = DIRECT_ATTR_MASK;
    lda8(r, LONG8(SOE_DPPTR(r, DP_FRAME)));
    if (SOE_A8(r) == 0) {
        no_chunks(r);
        return;
    }
    SOE_AT(0x904A);
    draw_frame(r);
}

/**
 * @brief Draws the sprite frame at [$26] with the caller's mask in $07, its bit 0 cleared.
 * @param r the registers, as for direct_sprite_draw_oam
 */
SOE_BIND(oam_meta_sprite_assembler_with_clipping, 0x809040, RTL)
{
    uint8_t mask;

    SOE_AT(0x9040);
    sep(r, SOE_M | SOE_X);
    lda8(r, 0x01);
    mask = DP8(r, DP_ATTR_MASK);
    DP8(r, DP_ATTR_MASK) = (uint8_t)(mask & ~0x01);          /* TRB $07 */
    lda8(r, LONG8(SOE_DPPTR(r, DP_FRAME)));
    if (SOE_A8(r) == 0) {
        SOE_AT(0x903D);
        no_chunks(r);
        return;
    }
    draw_frame(r);
}
