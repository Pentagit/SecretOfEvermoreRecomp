#ifndef SOE_MESEN_RULES_H
#define SOE_MESEN_RULES_H
/* Rules of MesenCE that snesrecomp's main lacks, applied through its hooks (soe_mesen_rules.c). */
#include <stdint.h>

#include "snes/snes.h"

void soe_mesen_rules_install(void);
void soe_mesen_rules_frame_start(void);
void soe_mesen_rules_instruction(uint32_t pc24);
/* After each CPU slice, before the driver decides whether its last instruction saw the NMI or IRQ line. */
void soe_mesen_rules_slice_end(void);
/* A general DMA's waits before and after its bytes, as charged; they return what MesenCE takes. */
uint64_t soe_mesen_rules_dma_start(Snes *snes, uint64_t clocks);
uint64_t soe_mesen_rules_dma_tail(uint64_t clocks);
void soe_mesen_rules_picture_drawn(void);

#endif
