/*
 * Entry states of ROM routines from a replay, for everscript-vscode's gate G1 (tools/c-to-rom/g1.mts): its own capture plays
 * the no-input reference only, so a routine that only a menu, a fight or a later act runs had no real state at all. A replay
 * that is in sync with MesenCE reaches them, and the interpreter-only build sees every instruction of an unbound routine.
 *
 *   SOE_STATE_CAPTURE=<file>       routine entries, one bus address in hex per line ("8CA74C")
 *   SOE_STATE_CAPTURE_OUT=<dir>    one <addr>.raw per entry that ran, and counts.txt with every entry's count
 *   SOE_STATE_CAPTURE_MAX=<n>      states kept per entry (default 16)
 *   SOE_STATE_CAPTURE_FROM=<n>     nothing before the run's n-th frame (the state in which a replay parts)
 *
 * Kept: the first FIRST entries, then each one whose count is a power of two or 1.5 times one, so late states count too. A
 * record is a 24-byte header (little endian: NMI u32, PC u32, A X Y S D u16, DB P u8, zero u32) and the 128 KB of WRAM.
 * A probe: it only reads. tools/compare/probes/capture-states.mts drives it and writes G1's files. The states hold game
 * memory: local only, never committed.
 */
#include "soe_state_capture.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common_rtl.h"
#include "cpu_state.h"

enum { FIRST = 6, WRAM_BYTES = 0x20000 };

static uint32_t *s_index;          /* per bus address: 1 + its place in s_entry, 0: not asked for */
static struct { uint32_t pc, count, kept; } *s_entry;
static uint32_t s_entries, s_max = 16;
static const char *s_dir;

static void write_counts(void) {
    char path[1024];
    snprintf(path, sizeof path, "%s/counts.txt", s_dir);
    FILE *f = fopen(path, "w");
    if (!f) return;
    for (uint32_t i = 0; i < s_entries; i++) fprintf(f, "%06X %u %u\n", s_entry[i].pc, s_entry[i].count, s_entry[i].kept);
    fclose(f);
}

extern int snes_frame_counter;
static int s_from;

bool soe_state_capture_init(void) {
    const char *list = getenv("SOE_STATE_CAPTURE"), *max = getenv("SOE_STATE_CAPTURE_MAX");
    s_dir = getenv("SOE_STATE_CAPTURE_OUT");
    if (!list || !s_dir) return false;
    FILE *f = fopen(list, "r");
    if (!f) { fprintf(stderr, "soe_state_capture: cannot read %s\n", list); return false; }
    if (max) s_max = (uint32_t)strtoul(max, NULL, 10);
    const char *from = getenv("SOE_STATE_CAPTURE_FROM");
    if (from) s_from = atoi(from);
    s_index = calloc(0x1000000u, sizeof *s_index);
    s_entry = calloc(0x4000u, sizeof *s_entry);
    unsigned pc;
    while (s_entries < 0x4000u && fscanf(f, "%x", &pc) == 1) {
        s_entry[s_entries].pc = pc & 0xFFFFFFu;
        s_index[pc & 0xFFFFFFu] = ++s_entries;
    }
    fclose(f);
    atexit(write_counts);
    return true;
}

static bool wanted(uint32_t count, uint32_t kept) {
    if (kept >= s_max) return false;
    if (count <= FIRST) return true;
    if ((count & (count - 1)) == 0) return true;
    return count % 3 == 0 && (count / 3 & (count / 3 - 1)) == 0;
}

void soe_state_capture(uint32_t pc24) {
    const uint32_t i = s_index[pc24 & 0xFFFFFFu];
    if (!i || snes_frame_counter < s_from) return;
    const uint32_t count = ++s_entry[i - 1].count;
    if (!wanted(count, s_entry[i - 1].kept)) return;
    s_entry[i - 1].kept++;
    char path[1024];
    snprintf(path, sizeof path, "%s/%06x.raw", s_dir, s_entry[i - 1].pc);
    FILE *f = fopen(path, count == 1 ? "wb" : "ab");
    if (!f) return;
    CpuState cpu = g_cpu;
    cpu_mirrors_to_p(&cpu);
    uint8_t h[24] = { 0 };
    const uint32_t nmi = (uint32_t)(g_ram[0x100] | g_ram[0x101] << 8);
    const uint16_t reg[5] = { cpu.A, cpu.X, cpu.Y, cpu.S, cpu.D };
    for (int k = 0; k < 4; k++) { h[k] = (uint8_t)(nmi >> 8 * k); h[4 + k] = (uint8_t)(pc24 >> 8 * k); }
    for (int k = 0; k < 5; k++) { h[8 + 2 * k] = (uint8_t)reg[k]; h[9 + 2 * k] = (uint8_t)(reg[k] >> 8); }
    h[18] = cpu.DB; h[19] = cpu.P;
    fwrite(h, 1, sizeof h, f);
    fwrite(g_ram, 1, WRAM_BYTES, f);
    fclose(f);
}
