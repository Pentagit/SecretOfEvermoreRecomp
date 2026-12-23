/* Starts one of the game's event scripts from a mod. Changes the game. */
#ifndef SOE_START_SCRIPT_H
#define SOE_START_SCRIPT_H

#include <stdint.h>

enum { kScriptLocals = 0x0F, kScriptLocalBytes = 64 };   /* a slot's 32 local words, free for the script's own use */

/* Call it at the start of a field tick ($8E:E45C): the script pass that follows runs the script. Returns the script's
 * slot in $7E, 0 when none of the 20 is free. */
uint32_t SoeStartScript(uint32_t script);

#endif
