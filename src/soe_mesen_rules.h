#ifndef SOE_MESEN_RULES_H
#define SOE_MESEN_RULES_H
/* Rules of MesenCE that snesrecomp's main lacks, applied through its hooks (soe_mesen_rules.c). */
#include <stdint.h>

void soe_mesen_rules_install(void);
void soe_mesen_rules_frame_start(void);
void soe_mesen_rules_instruction(void);
void soe_mesen_rules_picture_drawn(void);

#endif
