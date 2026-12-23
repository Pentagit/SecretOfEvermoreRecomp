#pragma once
#include <stdbool.h>
#include <stdint.h>

/* Entry states of ROM routines for gate G1 (soe_state_capture.c). init: true when SOE_STATE_CAPTURE asks for a run. */
bool soe_state_capture_init(void);
/* Before each instruction the interpreter runs. */
void soe_state_capture(uint32_t pc24);
