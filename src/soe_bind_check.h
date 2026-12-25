/* soe_bind_check.c: every bound C routine against the ROM's own code, from entry states, inside the recomp. */
#ifndef SOE_BIND_CHECK_H
#define SOE_BIND_CHECK_H
#include <stdbool.h>
#include <stdint.h>

#include "cpu_state.h"

/* What the generic helper (soe_bindings.c) does now: 0 the game's rules; 1 the ROM's code, no row runs C; 2 the C, whatever the
 * slice's deadline says, and a tail into ROM code runs to its return. */
extern int g_soe_bind_check;
/* The C stops at its n-th loop head (SOE_AT_LOOP) and the ROM code goes on there: 0 never. */
extern int g_soe_bind_check_leave;
/* Did the helper let the row under test (the first entered) run its C: 1 yes, 2 and up no (2: its A width, then X width or emulation, D,
 * decimal, DB, off or no time), 0 not entered yet. */
extern int g_soe_bind_check_admitted;
/* Where ROM code run for a declined row returned to. */
extern uint32_t g_soe_bind_check_back;

typedef struct { const char *name; RecompReturn (*run)(CpuState *); uint16_t entry; bool rtl, m8, x8, wdb, sdb; } SoeBindRow;
/* In the check a C that hands the rest of its routine to the ROM code (a tail, a return through another frame) ends here: the ROM
 * code runs from pc24 until a return leaves the routine under test. Does not return. */
_Noreturn void soe_bind_check_leave(CpuState *cpu, uint32_t pc24);
/* A callee returned past its caller, to pc24: the end when that is past the routine under test, else on from there. */
_Noreturn void soe_bind_check_returned(CpuState *cpu, uint32_t pc24);
/* The routine's own code moved S up (TCS, TXS; a pull of what its caller pushed): the run is not over at a return below that. */
void soe_bind_check_moved(uint16_t s);
void soe_bind_check_pulled(uint16_t from, uint16_t to);
/* The generic rows (SOE_LEAVES), one by one: false behind the last. */
bool soe_bind_row(unsigned i, SoeBindRow *row);
/* The longest stretch between two points where that row's C may stop, in master clocks, of the runs so far. */
uint64_t soe_bind_longest(unsigned i);

/* SOE_BIND_CHECK=<list>: run the check and leave the game; false when it was not asked for. */
bool soe_bind_check_run(void);
#endif
