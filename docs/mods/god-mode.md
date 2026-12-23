# God mode

The Atlas glitch with its invincibility, all alchemy, all weapons, all items and money, level 99: for the Boy and the
Dog, by itself from the first step in the field, on a new game or a loaded save. Package `soe.practice.god_mode`,
feature *God mode* (group Cheats), off by default. Changes the game: an ordinary plugin, `soe.god_mode`. For single
cheats on hotkeys see [cheats.md](cheats.md).

**What it gives stays in the save when you save.** Switching the mod off takes nothing back, so use a slot you can spare.

## Features and options

Every option can be switched off by itself.

| Option (id) | Default | What it does | WRAM |
|---|---|---|---|
| Atlas glitch (`atlas`) | `strong` | Overflowing attack and defence. `strong`: attack 3,000, 999 damage from 100 % charge up. `glitch`: attack 61,439 as the real glitch, see below. `off` | attack `$0A3F` (Boy), `$0A89` (Dog), entity `+$A0`; defence `$0A41`, `$0A8B`, `+$A2` = `$EFFF`; held |
| Atlas invincibility (`invincible`) | on | Hits do nothing: the protection the glitch leaves on | entity `+$14` bit `$08`; held |
| All alchemy (`alchemy`) | on | 35 formulas known at level 9, 99 of each ingredient, empty ring places filled | flags `$2258-$225C`, levels `$2F98`, progress `$2F52`, ingredients `$22FF` (22), ring `$0AD2` (9) |
| All weapons (`weapons`) | on | 13 weapons at level 3, 99 of each bazooka ammunition, the Dog's attack at level 3 | `$22DA-$22DB`, `$0ADF-$0AF5`, `$2345-$2347`, `$0B07`, `$0A9C` |
| All items and money (`items`) | on | 14 charms, 6 of each armour piece and consumable (99 Call Beads where the capacity was 0), 99 of each trade good, 666,666 of each money | `$2261-$2263`, `$2315`, `$234A`, `$231D` (40), `$2517` (13 words), `$0AC6-$0AD1` |
| Level 99 (`level`) | on | Level, experience, stats, full HP | `$0A50`/`$0A49`, `$0A9A`/`$0A93`, entity `+$94`, `+$2A` |
| Windwalker (`windwalker`) | on | Press and release Start in the field: take off from anywhere, land at any fire pit. See [below](#the-windwalker) | a script slot at `$28FC`, run list `$2F28` + `$86`, `$237D`; the game's landing writes `$2348` (money in use) and `$2443` (the Dog's shape) |
| No clip (`noclip`) | off | Walk through walls | entity `+$11` bit `$04`; held |

## How it works

Code: [src/soe_god_mode.c](../../src/soe_god_mode.c). The contents follow the everscript extension's *God mode* start.

- **Hook:** `HleFieldTickFreeBegin` (`$8E:E45C`, src/soe_bindings.c), once per field tick, after the practice hotkeys.
- **Raised, never lowered.** Every tick, whatever is below its top goes to it: a new game, a loaded save and a spent
  ingredient are the same case, and the mod keeps no state.
- **Why `strong` is the default.** The glitch's attack `$EFFF` is negative as a signed word. The damage routine
  (`$8F:C02B`, `$8F:C067`) halves it below 100 % charge, which makes it a huge positive number (999 damage), but at
  100 % and above it stays negative and is raised to 1. 3,000 is positive at every charge and leaves room under 65,536
  for the game's own factors (4 for the charge, 5 in the variance).
- **Stats after a level or a charm:** the mod does not work them out. It asks the game: `$243D` (charm taken) or `$243F`
  (charm lost) makes the per-tick check `$8F:9210` rebuild both characters' stats and HP numbers. It asks to take the
  first charm again, or to lose it while the party has none, so nothing else changes. HP is set to 999 before; the
  rebuild cuts it to the maximum.
- **The alchemy ring** shows nine formulas and only the alchemy menu fills it, so knowing all would show nothing on
  a new game. Empty places get Lightning Storm, Nitro, Explosion, Crush, Super Heal, Regrowth, Speed, Levitate and
  Revealer, those not on it yet.
- **Weapon level in hand:** `$1434` (the weapon loaded last) = `$FFFF`, so the field loads it with its new charge. In
  places where the weapon is put away that happens when it is drawn again.
- **Left alone:** the six key items beside the charms (story flags) and `$2261` bits 0-1 (a scene left a character out).
- **Switches:** `SOE_GOD_MODE=0` off (`tests/replay_recorded.sh`); `SOE_GOD_MODE=1` on with the defaults, without the
  launcher.

## The Windwalker

Start flies. In the air: direction buttons steer, L or R changes between the view over the wings and the map, and
**hold B over a fire pit to land**. The flight leaves from the pit of the region whose money is in use.

| Fire pit | Room | From there |
|---|---|---|
| Prehistoria, both pits | `0x36` | jungle or swamp |
| Crustacia | `0x04` | the beach |
| Nobilia | `0x3A` | west to the square `0x08`, whose upper exit is the temple entrance `0x4C` |
| Ebon Keep | `0x39` | the tinker's yard |

- **How:** the mod starts the game's own flight script `$92:DC02` in a free script slot, as `$8C:CF18` and `$8C:CE86`
  do. It takes no arguments, plays the Mode 7 flight (opcode `0x99`) and lands (`$92:DB75`).
- **When:** Start is released without another button having come with it, and the Boy is free (`+$10` & `$21` clear).
  Start with a direction stays with the practice hotkeys.
- **The story does not notice.** `$22DC` bit 3 (Windwalker owned: closes exits, moves people) and `$2355` (its type) stay
  as they are. So no Windwalker stands at the pit after landing: press Start again to leave. Omnitopia is not reachable.
- The scene that was left is gone: a room is left without its own exit script.

## Known effects on the story

- Known formulas are flags scenes read: with Acid Rain known, room `0x5A`'s gift scene does not play. Other givers may
  behave the same; not surveyed. Switch *All alchemy* off to see every scene.
- With the Jaguar Ring owned the run button runs from the start, in the opening too.
- A whole playthrough with God mode has not been made.

## MesenCE counterpart

[mods/mesen/soe.practice.god_mode.lua](../../mods/mesen/soe.practice.god_mode.lua): MesenCE 2.2.1, Debug > Script
Window > Open, with the US ROM running. The options are the locals at the top. Same rules in the same order at the same
instruction.

## Checks

All 2026-12-22, headless, from isolated copies of the build with their own `state.toml`.

| What | Result |
|---|---|
| Parity: replay 02 + `tools/mods/god-mode.txt`, MesenCE 2.2.1 with the Lua script against the recomp | **same**: WRAM, VRAM, CGRAM and OAM at every 60th NMI to the end (key 24,274). With God mode the recorded steps no longer follow replay 02's route |
| Control: the recomp with `SOE_GOD_MODE=0` against that MesenCE recording | parts at key 420, the first field frames |
| Parity, local replays i06 (enemies on the way) and i07 (alchemy, Boy and Dog) | same at every 20th NMI (230 and 220 points) |
| Parity, option groups alone, first 900 NMIs | same: none, level, items, alchemy + weapons, both Atlas options |
| Feature off in the launcher's file against `SOE_GOD_MODE=0`, save in room `0x34` | WRAM, VRAM, CGRAM, OAM and SRAM identical |
| Same save, on | every value of the table above; Boy 957/957, Dog 963/963, the HUD shows them; the rings show the weapons and nine formulas |
| Invincibility alone, replay i06 | no hit lands; without it the same input takes five hits and the Boy dies at key 2,774 |
| Attack, replay i06, first enemy (18 HP) | `strong` kills it at the first strike; `glitch` does 1, 1, then the rest below full charge |
| `ctest` | 10/10 |
| Windwalker, 2026-12-23: from rooms `0x25`, `0x34`, `0x4C`; leaving from three regions | takes off, flies, lands in `0x36`, `0x3A`, `0x39` and, with the flight's position set by a script, `0x04`; the Boy is free; `$22DC` bit 3 and `$2355` unchanged; Nobilia's pit to `0x4C` reached |

Not checked: the Windwalker's Lua counterpart in MesenCE, a real window, a whole playthrough, no clip in motion.
