/*
 * $8C:805B spc700_ipl_stream_uploader (knowledge/routines/spc700_ipl_bootloader_handshake_block_upload.md), RTS.
 *
 * Uploads a music soundbank package to the SPC700 via the IPL bootloader handshake:
 * - Reads transfer count $0E47 from descriptor [$A0],y.
 * - Spin-waits on $2140 for initial ready signature $BBAA.
 * - Streams each memory block via byte-by-byte handshake on $2140.
 * - Sets final execution entry point $0700 in $2142, clears $2141, signals execution,
 *   waits for echo, sets $9F = 1, restores $0E65.
 *
 * Rewritten from the asm on 2026-12-06 (the older C sent the wrong counter and port widths).
 * G1-UNTESTABLE: it waits on the SPC700, which the G1 harness does not emulate
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   spc700_ipl_stream_uploader ($8C805B) [RTS]
 * - Test Method:      none: G1 cannot run it (it waits on the SPC700, which the G1 harness does not emulate)
 * - Initial ROM ASM:  80 instructions (179 bytes)
 * - Compiled C ASM:   617 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.7x instructions vs ROM
 * - ASM Closeness:    unverified (prove it in a replay)
 * - Rating Hash:      70ed77428a69339e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void spc700_stream_advance_bank_pointer_short_bind(soe_regs r);
void spc700_stream_advance_bank_pointer_bind(soe_regs r);

#define APU_PORT0 0x2140u
#define APU_PORT1 0x2141u
#define APU_PORT2 0x2142u
#define APU_PORT3 0x2143u
#define IPL_READY 0xBBAAu        /* what the IPL ROM shows on ports 0-1 while it waits */
#define IPL_FIRST_TOKEN 0x00CCu  /* the first block's kick value */
#define SPC_ENTRY 0x0700u        /* where the uploaded driver starts */
#define DESC_SKIP 7u             /* an empty block's descriptor: its length word and five more bytes */

/* The asm's M flag before a helper that increments $A2 with the width it finds. */
static void set_m(soe_regs r, bool m8) { r->p = (uint8_t)(m8 ? (r->p | SOE_M) : (r->p & ~SOE_M)); }

/* [$A0],y with $A0/$A1 zero: bank $A2, offset Y. */
static uint32_t desc_at(soe_regs r) { return (uint32_t)DP8(r, 0xA2) << 16 | r->y; }

/* $8C:819E: streams X bytes from [$9C],y (bank $9E) through ports 0-1, each written as one word: the byte above, the
 * running counter below (0 for the first byte). Waits for each echo; then the counter plus 4, never 0, is the next
 * block's kick value. A holds the last byte above that counter. */
static uint16_t stream_block(soe_regs r, uint16_t a) {
    uint8_t lo = soe_bus_read8((uint32_t)DP8(r, 0x9E) << 16 | r->y);                    /* LDA [$9C],y */
    r->y = (uint16_t)(r->y + 1u);
    if (r->y != 0) SOE_AT(0x81A8);
    else { DP8(r, 0x9E) = (uint8_t)(DP8(r, 0x9E) + 1u); r->y = 0x8000u; }
    a = (uint16_t)(lo << 8 | (a >> 8));                                          /* XBA */
    a = (uint16_t)(a & 0xFF00u);                                                 /* LDA #$00, BRA $81BF */
    for (;;) {
        soe_io_write16(APU_PORT0, a);                                            /* $81C1 STA $2140 (16-bit) */
        do { SOE_AT(0x81C6); } while (soe_io_read8(APU_PORT0) != (uint8_t)a);
        SOE_AT(0x81CB);                                                          /* echo seen: past BNE $81C6 */
        r->x = (uint16_t)(r->x - 1u);
        if (r->x == 0) break;
        SOE_AT(0x81AD);
        a = (uint16_t)((a << 8) | (a >> 8));                                     /* XBA */
        lo = soe_bus_read8((uint32_t)DP8(r, 0x9E) << 16 | r->y);
        a = (uint16_t)((a & 0xFF00u) | lo);
        r->y = (uint16_t)(r->y + 1u);
        if (r->y != 0) SOE_AT(0x81B8);
        else { DP8(r, 0x9E) = (uint8_t)(DP8(r, 0x9E) + 1u); r->y = 0x8000u; }
        a = (uint16_t)((a << 8) | (a >> 8));                                     /* XBA: counter below, byte above */
        do { SOE_AT(0x81B9); } while (soe_io_read8(APU_PORT0) != (uint8_t)a);
        SOE_AT(0x81BE);                                                          /* past BNE $81B9 */
        a = (uint16_t)((a & 0xFF00u) | (uint8_t)(a + 1u));                       /* INC A (8-bit) */
    }
    uint8_t next = (uint8_t)(a + 4u);                                            /* CLC, ADC #$04 */
    while (next == 0) { SOE_AT(0x81CE); next = (uint8_t)(next + 4u); }
    return (uint16_t)((a & 0xFF00u) | next);
}

SOE_BIND(spc700_ipl_stream_uploader, 0x8C805B, RTS)
{
    SOE_AT(0x805B);
    const uint8_t saved_p = r->p;                                                /* PHP */
    const uint16_t saved_0e65 = RAM16(0x0E65);                                   /* LDY $0E65 (16-bit Y) */
    RAM8(0x0E65) = 0;                                                            /* STZ $0E65 (8-bit A) */
    SOE_PUSH(0x8066, saved_0e65);                                                /* PHY */
    uint16_t a = (uint16_t)(r->a | 0x0080u);                                     /* ORA #$80 (8-bit) */
    DP8(r, 0xA2) = (uint8_t)a;
    DP8(r, 0xA1) = 0;
    DP8(r, 0xA0) = 0;
    RAM16(0x0E49) = r->x;
    r->y = r->x;

    a = soe_bus_read16(desc_at(r));                                              /* LDA [$A0],y: the block count */
    RAM16(0x0E47) = a;
    set_m(r, false);
    spc700_stream_advance_bank_pointer_short_bind(r);
    RAM16(0x0E49) = r->y;
    DP16(r, 0x9C) = 0;                                                           /* STZ $9C, STZ $9D (16-bit): $9C-$9E */
    DP16(r, 0x9D) = 0;

    a = IPL_READY;
    do { SOE_AT(0x8087); } while (soe_io_read16(APU_PORT0) != IPL_READY);
    a = IPL_FIRST_TOKEN;

    for (;;) {
        SOE_AT(0x808F);
        uint16_t count = (uint16_t)(RAM16(0x0E47) - 1u);
        RAM16(0x0E47) = count;
        if (count & 0x8000u) { SOE_AT(0x80F3); break; }
        SOE_PUSH(0x8098, a);                                                     /* PHA (8-bit): the kick value */
        const uint8_t token = (uint8_t)a;
        r->y = RAM16(0x0E49);
        a = soe_bus_read16(desc_at(r));                                          /* the block's length */
        if (a == 0) {                                                            /* an empty block: skip its descriptor */
            uint32_t sum = (uint32_t)r->y + DESC_SKIP;
            a = (uint16_t)sum;
            if (sum <= 0xFFFFu) SOE_AT(0x80AE);
            else { DP16(r, 0xA2) = (uint16_t)(DP16(r, 0xA2) + 1u); a = (uint16_t)(a | 0x8000u); }
            r->y = a;
            RAM16(0x0E49) = r->y;
            a = (uint16_t)((a & 0xFF00u) | token);                               /* PLA (8-bit) */
            continue;
        }
        SOE_AT(0x80B8);
        r->x = a;                                                                /* TAX: bytes to send */
        set_m(r, false);
        spc700_stream_advance_bank_pointer_short_bind(r);
        const uint16_t src_offset = soe_bus_read16(desc_at(r));                  /* where the block's bytes start */
        a = src_offset;
        SOE_PUSH(0x80BE, src_offset);                                            /* PHA (16-bit) */
        spc700_stream_advance_bank_pointer_short_bind(r);
        set_m(r, true);
        a = (uint16_t)((a & 0xFF00u) | soe_bus_read8(desc_at(r)));                        /* the source bank */
        DP8(r, 0x9E) = (uint8_t)a;
        spc700_stream_advance_bank_pointer_bind(r);
        a = (uint16_t)((a & 0xFF00u) | soe_bus_read8(desc_at(r)));
        soe_io_write8(APU_PORT2, (uint8_t)a);                                    /* the SPC address, low */
        spc700_stream_advance_bank_pointer_bind(r);
        a = (uint16_t)((a & 0xFF00u) | soe_bus_read8(desc_at(r)));
        soe_io_write8(APU_PORT3, (uint8_t)a);                                    /* and high */
        spc700_stream_advance_bank_pointer_bind(r);
        RAM16(0x0E49) = r->y;
        r->y = src_offset;                                                       /* PLY */
        soe_io_write8(APU_PORT1, 0x01u);                                         /* a block follows */
        a = (uint16_t)((a & 0xFF00u) | token);                                   /* PLA */
        soe_io_write8(APU_PORT0, token);
        do { SOE_AT(0x80E8); } while (soe_io_read8(APU_PORT0) != token);
        SOE_AT(0x80ED);                                                          /* past BNE $80E8 */
        a = stream_block(r, a);
    }

    r->x = SPC_ENTRY;
    soe_io_write16(APU_PORT2, SPC_ENTRY);                                        /* STX $2142 */
    soe_io_write8(APU_PORT1, 0);                                                 /* no more blocks: run */
    soe_io_write8(APU_PORT0, (uint8_t)a);
    do { SOE_AT(0x80FF); } while (soe_io_read8(APU_PORT0) != (uint8_t)a);
    a = (uint16_t)((a & 0xFF00u) | 0x01u);
    DP8(r, 0x9F) = 0x01u;
    r->y = saved_0e65;                                                           /* PLY */
    RAM16(0x0E65) = saved_0e65;
    r->a = a;
    r->p = saved_p;                                                              /* PLP */
}
