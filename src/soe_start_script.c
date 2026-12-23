/* Starts a script as the game does ($8C:CF18, $8C:CE86): a free slot, cleared, added to the end of the run list. */
#include "soe_start_script.h"

#include <string.h>

#include "common_rtl.h"

enum {
    kSlots = 0x28FC, kSlotCount = 20, kSlotSize = 79, kSlotBank = 2, kSlotStatus = 3, kSlotRunning = 2,
    kRunList = 0x2F28, kRunListEnd = 0x86,
};

static uint16_t W(uint32_t a) { return (uint16_t)(g_ram[a] | g_ram[a + 1] << 8); }
static void SetW(uint32_t a, uint16_t v) { g_ram[a] = (uint8_t)v; g_ram[a + 1] = (uint8_t)(v >> 8); }

uint32_t SoeStartScript(uint32_t script)
{
    uint32_t slot = kSlots;
    while (W(slot + kSlotStatus)) if ((slot += kSlotSize) == kSlots + kSlotCount * kSlotSize) return 0;
    memset(&g_ram[slot], 0, kSlotSize);
    SetW(slot, (uint16_t)script); g_ram[slot + kSlotBank] = (uint8_t)(script >> 16); SetW(slot + kSlotStatus, kSlotRunning);
    const uint16_t end = W(kRunListEnd);
    SetW(kRunList + end, (uint16_t)slot); SetW(kRunList + end + 2, 0); SetW(kRunListEnd, end + 2);
    return slot;
}
