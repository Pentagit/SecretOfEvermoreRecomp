/*
 * God mode (docs/mods/god-mode.md): the Atlas glitch, invincibility and everything the party can own, know or reach,
 * from the launcher's "God mode" feature. Changes the game.
 */
#ifndef SOE_GOD_MODE_H
#define SOE_GOD_MODE_H

/* Once per field frame, at the start of free time ($8E:E45C): raises whatever is below its top and holds the
 * glitches. Nothing at all while the feature is off. */
void SoeGodModeFieldFrame(void);

#endif
