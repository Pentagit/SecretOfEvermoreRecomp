/*
 * $90:CA9B cgram_dynamic_palette_animation_bitfield_scan, RTS, 16-bit A, 16-bit X and Y.
 * Scans active palette animation bitmasks to identify and schedule pending CGRAM dynamic color rotations.
 *
 * Low confidence — Scans active palette animation bitmasks to identify and schedule pending CGRAM dynamic color
 * rotations.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(cgram_dynamic_palette_animation_bitfield_scan, 0x90CA9B, RTS)
{
    uint16_t before;
    uint16_t before_2;

    for (;;) {
        SOE_AT_LOOP(0xCA9B, r);
        if ((ABSI16(r, 0x009Cu, r->x) & ABSI16(r, 0x009Au, r->x)) != 0) {
            break;
        }
        SOE_AT(0xCAA3);
        r->a = ABSI16(r, 0x009Cu, r->x);
        before = r->a;
        r->a = (uint16_t)(before << 1);
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        if ((before & 0x8000u) != 0) {
            SOE_AT(0xCAA9);
            r->a = 1u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xCAAC);
        ABSI16(r, 0x009Cu, r->x) = r->a;
    }
    SOE_AT(0xCAB1);
    r->a = ABSI16(r, 0x009Cu, r->x);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xCABC);
        if ((r->a & 2u) == 0) {
            SOE_AT(0xCAC4);
            if ((r->a & 4u) == 0) {
                SOE_AT(0xCACC);
                if ((r->a & 8u) != 0) {
                    SOE_AT(0xCB50);
                    r->a = ROM16(0x90C991u);
                } else {
                    SOE_AT(0xCAD1);
                    if ((r->a & 0x0010u) != 0) {
                        SOE_AT(0xCB4A);
                        r->a = ROM16(0x90C993u);
                    } else {
                        SOE_AT(0xCAD6);
                        if ((r->a & 0x0020u) != 0) {
                            SOE_AT(0xCB44);
                            r->a = ROM16(0x90C995u);
                        } else {
                            SOE_AT(0xCADB);
                            if ((r->a & 0x0040u) != 0) {
                                SOE_AT(0xCB3E);
                                r->a = ROM16(0x90C997u);
                            } else {
                                SOE_AT(0xCAE0);
                                if ((r->a & 0x0080u) != 0) {
                                    SOE_AT(0xCB38);
                                    r->a = ROM16(0x90C999u);
                                } else {
                                    SOE_AT(0xCAE5);
                                    if ((r->a & 0x0100u) != 0) {
                                        SOE_AT(0xCB32);
                                        r->a = ROM16(0x90C99Bu);
                                    } else {
                                        SOE_AT(0xCAEA);
                                        if ((r->a & 0x0200u) != 0) {
                                            SOE_AT(0xCB2C);
                                            r->a = ROM16(0x90C99Du);
                                        } else {
                                            SOE_AT(0xCAEF);
                                            if ((r->a & 0x0400u) != 0) {
                                                SOE_AT(0xCB26);
                                                r->a = ROM16(0x90C99Fu);
                                            } else {
                                                SOE_AT(0xCAF4);
                                                if ((r->a & 0x0800u) != 0) {
                                                    SOE_AT(0xCB20);
                                                    r->a = ROM16(0x90C9A1u);
                                                } else {
                                                    SOE_AT(0xCAF9);
                                                    if ((r->a & 0x1000u) != 0) {
                                                        SOE_AT(0xCB1A);
                                                        r->a = ROM16(0x90C9A3u);
                                                    } else {
                                                        SOE_AT(0xCAFE);
                                                        if ((r->a & 0x2000u) != 0) {
                                                            SOE_AT(0xCB14);
                                                            r->a = ROM16(0x90C9A5u);
                                                        } else {
                                                            SOE_AT(0xCB03);
                                                            if ((r->a & 0x4000u) != 0) {
                                                                SOE_AT(0xCB0E);
                                                                r->a = ROM16(0x90C9A7u);
                                                            } else {
                                                                SOE_AT(0xCB08);
                                                                r->a = ROM16(0x90C9A9u);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                SOE_AT(0xCAC9);
                SOE_AT(0xCB56);
                r->a = ROM16(0x90C98Fu);
            }
        } else {
            SOE_AT(0xCAC1);
            SOE_AT(0xCB5C);
            r->a = ROM16(0x90C98Du);
        }
    } else {
        SOE_AT(0xCAB9);
        SOE_AT(0xCB62);
        r->a = ROM16(0x90C98Bu);
    }
    SOE_AT(0xCB66);
    DP16(r, 0x16u) = r->a;
    DP16(r, 0x18u) = 0x0090u;
    r->a = ABSI16(r, 0x009Eu, r->x);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xCB8E);
        r->y = r->a;
        SOE_LOAD(0xCB8E, r->y);
        r->a += 2u;
        if (r->a == 0x0020u) {
            SOE_AT(0xCB96);
            r->a = 0x801Eu;
        }
    } else {
        SOE_AT(0xCB72);
        r->a ^= 0x8000u;
        r->y = r->a;
        SOE_LOAD(0xCB75, r->y);
        r->a -= 2u;
        if (r->a == 0) {
            SOE_AT(0xCB7F);
            r->a = ABSI16(r, 0x009Cu, r->x);
            before_2 = r->a;
            r->a = (uint16_t)(before_2 << 1);
            if ((before_2 & 0x8000u) != 0) {
                SOE_AT(0xCB85);
                r->a = 1u;
            }
            SOE_AT(0xCB88);
            ABSI16(r, 0x009Cu, r->x) = r->a;
            r->a = r->d;
        } else {
            SOE_AT(0xCB7A);
            r->a ^= 0x8000u;
        }
    }
    SOE_AT(0xCB99);
    ABSI16(r, 0x009Eu, r->x) = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x16u) + r->y);
    soe_cmp16(r, r->x, ABS16(r, ENTITY_PTR_BOY_ADDR));
    if (r->x == ABS16(r, ENTITY_PTR_BOY_ADDR)) {
        SOE_AT(0xCBA5);
        ABS16(r, BOY_PALETTE_BUFFER_ADDR + 0x1Cu) = r->a;
        ABS16(r, BOY_PALETTE_BUFFER_ADDR + 0x1Eu) = r->a;
        return;
    }
    SOE_AT(0xCBA3);
    SOE_AT(0xCBAC);
    ABS16(r, DOG_PALETTE_BUFFER_ADDR + 0x1Cu) = r->a;
    ABS16(r, DOG_PALETTE_BUFFER_ADDR + 0x1Eu) = r->a;
}
