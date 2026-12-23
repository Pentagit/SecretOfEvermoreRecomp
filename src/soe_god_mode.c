/*
 * God mode (docs/mods/god-mode.md). This CHANGES the game: an ordinary plugin, active only while the launcher's
 * "God mode" feature is on.
 *
 * What it gives is what God mode gives in the everscript extension's Play button (everscript-vscode
 * src/games/evermore/play-start): both glitches of the Atlas spell, every formula, weapon, charm and good at its top,
 * level 99. No hotkey and no state of its own: every field frame it raises what is below its top, never lowers, so a
 * new game, a loaded save and a used-up ingredient are all the same case.
 *
 * The six key items next to the charms are left alone: they are story flags.
 *
 * Start calls the Windwalker wherever the Boy may act: the mod starts the game's own flight script, which flies, lands
 * at a fire pit and sets the region's money and the Dog's shape. No story flag changes.
 *
 * Settings: the mod feature "god_mode" (options atlas, invincible, alchemy, weapons, items, level, noclip,
 * windwalker).
 * SOE_GOD_MODE=0 switches it off (kill switch for the replay tests, which read the launcher's shared selection);
 * SOE_GOD_MODE=1 switches it on with the options' defaults whatever the launcher holds (the parity check with
 * mods/mesen/soe.practice.god_mode.lua, which must keep the same rules in the same order).
 */
#include "soe_god_mode.h"

#include <stdlib.h>
#include <string.h>

#include "common_rtl.h"
#include "mod_runtime.h"
#include "snes_osd.h"

enum {
    /* character records and their fields */
    kBoy = 0x4E89, kDog = 0x4F37,
    kFlagsHigh = 0x11, kNoClip = 0x04,
    kProtection = 0x14, kProtectAtlas = 0x08,
    kHp = 0x2A, kXpRequired = 0x94, kBoostAttack = 0xA0, kBoostDefend = 0xA2,
    kAtlasValue = 0xEFFF,
    /* The glitch's attack is negative as a signed word, so a strike at 100 % charge or more does 1 damage; only a weaker
     * one, which the game halves first, does 999 ($8F:C02B, $8F:C06D). This attack does 999 from 100 % up: the game
     * takes up to 4 times it for the charge and up to 5/4 of that, in quarters, which must stay under 65,536 with the
     * level's and the weapon's own attack on top. */
    kStrongAttack = 3000,

    /* tops: the game's own limits, but for the money */
    kTopLevel = 99, kTopHp = 999, kTopFormulaLevel = 9, kTopWeaponLevel = 0x0300, kTopDogCharge = 0x0C00,
    kTopStock = 99, kTopCarried = 6, kGodMoney = 666666,

    kFormulas = 35, kFormulaFlags = 0x2258, kFormulaLevels = 0x2F98, kFormulaProgress = 0x2F52,
    kRing = 0x0AD2, kRingSlots = 9, kRingEmpty = 0xFF,
    kIngredients = 0x22FF, kIngredientCount = 22,
    kConsumables = 0x2315, kCallBeads = 7, kCallBeadCapacity = 0x234A,
    kArmour = 0x231D, kArmourCount = 40,
    kTradeGoods = 0x2517, kTradeGoodCount = 13,
    kCharmFlags = 0x2261, kFirstCharm = 0x20, kCharmTaken = 0x243D, kCharmLost = 0x243F,
    kWeaponFlags = 0x22DA, kWeaponLevels = 0x0ADD, kBazooka = 13, kAmmo = 0x2345, kAmmoCount = 3,
    kDogAttackLevel = 0x0B07, kDogChargeMax = 0x0A9C,
    kWeaponInHand = 0x0ABA, kWeaponLoaded = 0x1434, kNoWeapon = 0xFFFF,

    /* calling the Windwalker */
    kHeld = 0x0EC6, kStart = 0x1000,                              /* held buttons in $4218 order */
    kFlags = 0x10, kHalted = 0x21,                                 /* a scene or a text box holds the Boy */
    kMoneyInUse = 0x2348, kLandingZone = 0x237D,
    kSlots = 0x28FC, kSlotCount = 20, kSlotSize = 79, kSlotBank = 2, kSlotStatus = 3, kSlotRunning = 2,
    kRunList = 0x2F28, kRunListEnd = 0x86,
    kFlightBank = 0x92, kFlightScript = 0xDC02,
};

#define kModPackage "soe.practice.god_mode"
#define kModFeature "god_mode"

enum Atlas { kAtlasOff, kAtlasStrong, kAtlasGlitch };
static struct { int on; enum Atlas atlas; int invincible, alchemy, weapons, items, level, noclip, windwalker; } s_mod;
static enum { kStartUp, kStartAlone, kStartSpent } s_start;   /* Start pressed: by itself so far, or with another button */

static uint16_t W(uint32_t a) { return (uint16_t)(g_ram[a] | g_ram[a + 1] << 8); }
static void SetW(uint32_t a, uint16_t v) { g_ram[a] = (uint8_t)v; g_ram[a + 1] = (uint8_t)(v >> 8); }
static uint32_t Long(uint32_t a) { return W(a) | (uint32_t)g_ram[a + 2] << 16; }
static void SetLong(uint32_t a, uint32_t v) { SetW(a, (uint16_t)v); g_ram[a + 2] = (uint8_t)(v >> 16); }
static void Raise(uint32_t a, uint8_t top) { if (g_ram[a] < top) g_ram[a] = top; }
static uint8_t Rom8(uint32_t a) { return g_rom[(a & 0x3F0000) | (a & 0xFFFF)]; }
static uint16_t RomW(uint32_t a) { return (uint16_t)(Rom8(a) | Rom8(a + 1) << 8); }

/* Every formula known and at its top level, and nothing it costs ever runs out. */
static void Alchemy(void)
{
    /* The ring shows nine chosen formulas and only the alchemy menu fills it, so its empty slots get these (2 x
     * formula): Lightning Storm, Nitro, Explosion, Crush, Super Heal, Regrowth, Speed, Levitate, Revealer. */
    static const uint8_t ring[kRingSlots] = { 0x2C, 0x30, 0x18, 0x0A, 0x44, 0x36, 0x3E, 0x2A, 0x38 };
    for (int f = 0; f < kFormulas; f++) {
        g_ram[kFormulaFlags + f / 8] |= (uint8_t)(1 << f % 8);
        if (W(kFormulaLevels + 2 * f) < kTopFormulaLevel) {
            SetW(kFormulaLevels + 2 * f, kTopFormulaLevel);
            SetW(kFormulaProgress + 2 * f, 0);
        }
    }
    for (int i = 0; i < kIngredientCount; i++) Raise(kIngredients + i, kTopStock);
    for (int i = 0; i < kRingSlots; i++) {
        uint8_t *empty = memchr(&g_ram[kRing], kRingEmpty, kRingSlots);
        if (!empty) break;
        if (!memchr(&g_ram[kRing], ring[i], kRingSlots)) *empty = ring[i];
    }
}

static void Weapons(void)
{
    g_ram[kWeaponFlags] |= 0xFE; g_ram[kWeaponFlags + 1] |= 0x3F;   /* 13 weapons; bit 0 would be the fist */
    for (int w = 1; w < kBazooka; w++) {                            /* the bazooka has no level */
        if (W(kWeaponLevels + 2 * w) >= kTopWeaponLevel) continue;
        SetW(kWeaponLevels + 2 * w, kTopWeaponLevel);
        if (W(kWeaponInHand) == 2 * w) SetW(kWeaponLoaded, kNoWeapon);   /* the field loads it again, with its charge */
    }
    for (int i = 0; i < kAmmoCount; i++) Raise(kAmmo + i, kTopStock);
    if (W(kDogAttackLevel) < kTopWeaponLevel) { SetW(kDogAttackLevel, kTopWeaponLevel); SetW(kDogChargeMax, kTopDogCharge); }
}

/* Returns whether a charm is new: some of them raise stats. */
static int Items(void)
{
    static const uint8_t charms[] = { 0xE0, 0xFF, 0x07 };                   /* the 14 charms' bits from $2261 */
    static const uint16_t purses[] = { 0x0AC6, 0x0AC9, 0x0ACC, 0x0ACF };    /* talons, jewels, gold coins, credits */
    int new_charm = 0;
    for (unsigned i = 0; i < sizeof charms; i++) {
        new_charm |= charms[i] & ~g_ram[kCharmFlags + i];
        g_ram[kCharmFlags + i] |= charms[i];
    }
    for (int i = 0; i < kCallBeads; i++) Raise(kConsumables + i, kTopCarried);
    if (!g_ram[kCallBeadCapacity]) g_ram[kCallBeadCapacity] = kTopStock;
    Raise(kConsumables + kCallBeads, g_ram[kCallBeadCapacity]);
    for (int i = 0; i < kArmourCount; i++) Raise(kArmour + i, kTopCarried);
    for (int i = 0; i < kTradeGoodCount; i++) if (W(kTradeGoods + 2 * i) < kTopStock) SetW(kTradeGoods + 2 * i, kTopStock);
    for (int i = 0; i < 4; i++) if (Long(purses[i]) < kGodMoney) SetLong(purses[i], kGodMoney);
    return new_charm != 0;
}

/* Boy and Dog: record, level, experience, the ROM's experience by level (3 bytes from level 1). */
static const struct { uint16_t record, level, xp; uint32_t xp_table; } kMembers[2] = {
    { kBoy, 0x0A50, 0x0A49, 0x8C8BD0 }, { kDog, 0x0A9A, 0x0A93, 0x8C8CFC },
};

/* Returns whether a level rose. */
static int Levels(void)
{
    int rose = 0;
    for (int m = 0; m < 2; m++) {
        if (W(kMembers[m].level) >= kTopLevel) continue;
        const uint32_t xp = kMembers[m].xp_table + 3 * (kTopLevel - 1);
        SetW(kMembers[m].level, kTopLevel);
        SetLong(kMembers[m].xp, RomW(xp) | (uint32_t)Rom8(xp + 2) << 16);
        SetLong(kMembers[m].record + kXpRequired, 0xFFFFFF);   /* no next level */
        SetW(kMembers[m].record + kHp, kTopHp);                /* the rebuild cuts it to the maximum */
        rose = 1;
    }
    return rose;
}

/* Has the game rebuild both characters' stats and HP numbers itself: its per-tick check ($8F:9210) does so for a charm
 * just taken or lost, asked for by these words (negative: none). Taking the first charm again, or losing it while the
 * party has none, changes nothing else. */
static void AskForStats(void)
{
    if (W(kCharmTaken) & W(kCharmLost) & 0x8000) SetW((g_ram[kCharmFlags] & kFirstCharm) ? kCharmTaken : kCharmLost, 0);
}

static void HoldGlitches(void)
{
    static const uint16_t stats[2][2] = { { 0x0A3F, 0x0A41 }, { 0x0A89, 0x0A8B } };
    for (int m = 0; m < 2; m++) {
        const uint16_t record = kMembers[m].record;
        if (s_mod.atlas != kAtlasOff) {
            const uint16_t attack = s_mod.atlas == kAtlasStrong ? kStrongAttack : kAtlasValue;
            SetW(stats[m][0], attack); SetW(stats[m][1], kAtlasValue);
            SetW(record + kBoostAttack, attack); SetW(record + kBoostDefend, kAtlasValue);
        }
        if (s_mod.invincible) g_ram[record + kProtection] |= kProtectAtlas;
        if (s_mod.noclip) g_ram[record + kFlagsHigh] |= kNoClip;
    }
}

/* Starts the flight script as the game starts one ($8C:CF18, $8C:CE86): a free slot, cleared, added to the run list, so
 * the pass that follows this hook runs it. The flight leaves from the landing zone of the region whose money is in use:
 * Prehistoria's pit, Nobilia, Ebon Keep. */
static void CallWindwalker(void)
{
    const uint16_t held = W(kHeld);
    const int halted = g_ram[kBoy + kFlags] & kHalted;
    if (held & kStart) {                       /* Start with a direction belongs to the practice hotkeys */
        if (held != kStart || halted) s_start = kStartSpent;
        else if (s_start == kStartUp) s_start = kStartAlone;
        return;
    }
    const int released = s_start == kStartAlone;
    s_start = kStartUp;
    if (!released || halted) return;
    uint32_t slot = kSlots;
    while (W(slot + kSlotStatus)) if ((slot += kSlotSize) == kSlots + kSlotCount * kSlotSize) return;
    const uint8_t money = g_ram[kMoneyInUse];                      /* 0 talons, 3 jewels, 6 gold coins, 9 credits */
    SetW(kLandingZone, money == 0 ? 0 : money == 3 ? 3 : 4);
    memset(&g_ram[slot], 0, kSlotSize);
    SetW(slot, kFlightScript); g_ram[slot + kSlotBank] = kFlightBank; SetW(slot + kSlotStatus, kSlotRunning);
    const uint16_t end = W(kRunListEnd);
    SetW(kRunList + end, (uint16_t)slot); SetW(kRunList + end + 2, 0); SetW(kRunListEnd, end + 2);
    snes_osd_push("Windwalker", 0);
}

static void ModActivate(void);

void SoeGodModeFieldFrame(void)
{
    static int forced = -1;   /* SOE_GOD_MODE=1: on with the options' defaults, without the launcher (tools/compare) */
    if (forced < 0) {
        const char *e = getenv("SOE_GOD_MODE");
        forced = e && !strcmp(e, "1");
        if (forced && !s_mod.on) ModActivate();
    }
    if (!s_mod.on) return;
    if (s_mod.alchemy) Alchemy();
    if (s_mod.weapons) Weapons();
    const int new_charm = s_mod.items && Items();
    const int rose = s_mod.level && Levels();
    if (new_charm || rose) AskForStats();
    if (rose) snes_osd_push("God mode", 0);
    HoldGlitches();
    if (s_mod.windwalker) CallWindwalker();
}

static int Option(const char *id, int dflt)
{
    char v[16];
    if (!snes_mod_runtime_feature_option_value_c(kModPackage, kModFeature, id, v, sizeof v)) return dflt;
    return !strcmp(v, "true") || !strcmp(v, "1");
}

static void ModReset(void) { memset(&s_mod, 0, sizeof s_mod); s_start = kStartUp; }

static void ModActivate(void)
{
    const char *off = getenv("SOE_GOD_MODE");
    if (off && !strcmp(off, "0")) return;
    s_mod.on = 1;
    char v[16];
    s_mod.atlas = kAtlasStrong;
    if (snes_mod_runtime_feature_option_value_c(kModPackage, kModFeature, "atlas", v, sizeof v))
        s_mod.atlas = !strcmp(v, "off") ? kAtlasOff : !strcmp(v, "glitch") ? kAtlasGlitch : kAtlasStrong;
    s_mod.invincible = Option("invincible", 1);
    s_mod.alchemy = Option("alchemy", 1);
    s_mod.weapons = Option("weapons", 1);
    s_mod.items = Option("items", 1);
    s_mod.level = Option("level", 1);
    s_mod.noclip = Option("noclip", 0);
    s_mod.windwalker = Option("windwalker", 1);
}

/* Changes the game: registered as an ordinary plugin. */
SNES_MOD_CONSTRUCTOR(soe_register_god_mode_plugin)
{
    (void)snes_mod_register_reset_callback(ModReset);
    (void)snes_mod_register_activation_plugin("soe.god_mode", ModActivate);
}
