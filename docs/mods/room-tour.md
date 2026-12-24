# Room tour

All 127 rooms to look at, or the ones you tick, one key press apart, in the order one plays them or shuffled. Package `soe.practice.room_tour`, feature *Room tour* (group
Cheats), off by default. Changes the game from the first press on: an ordinary plugin, `soe.room_tour`.

**Use a save slot you can spare,** and do not save in a room of the tour.

## Keys

| Key | What it does |
|---|---|
| `^`, the key left of 1 (`` ` `` on a US keyboard) | The next room, party at (10, 10) in 8-pixel units. The picture says which one: *Room 11 of 127: 0x25*. After the last comes the first. With some rooms unticked it counts only the ticked ones |
| Shift, held | No clip for the Boy and the Dog. (10, 10) is often inside a wall or beside the room: hold Shift and walk back in |

- **Order:** act 0 to act 4: Podunk, Prehistoria, Antiqua, Gothica, Omnitopia, each as in the rooms list of the everscript extension (which has
  Podunk last).
- **Which rooms:** a checkbox for each in the launcher (Mods, *Room tour*), act by act, all ticked at first. *Whole act* off leaves out an act and
  keeps its checkboxes as they are. With nothing ticked `^` only says so.
- **Shuffle** (off at first): a new random order each time round. Every ticked room comes once before any comes again.
- **Empty rooms:** nobody is placed, no scene plays, chests are closed again, the music stays as it was. Doors work, and the room behind one is
  empty too. What the enter script would have set up is missing: a room shown in several places has its first look.
- **B and step-on scripts** are the room's own. One that expects somebody who is not there can hang; `^` still goes on unless a text waits.
- **Back to the game:** reset (Ctrl+R) or load a save state. The rooms are normal again and the tour keeps its place for the next `^`.

## How it works

Code: [src/soe_room_tour.c](../../src/soe_room_tour.c).

- **Hook:** `HleFieldTickFreeBegin` (`$8E:E45C`), once per field tick, before the mods that hold no clip themselves.
- **The way there** is a script in a free script slot, its bytes in the slot's own local words (a script pointer may point into `$7E`): fade out,
  wait 16 ticks, unfreeze the party, `load_map(10, 10, room)`. While a text box holds the script pass (`$1436`) the press waits.
- **The empty enter script** is `$92:DE7B`, the ending most of the ROM's own enter scripts share: global script `0x36`, then end. At the first press all
  127 pointers at `$92:801B` lead there, in the loaded copy of the ROM only. A bare `fade_in` opcode is not enough: `load_map` leaves
  the party frozen (`+$10` bit `$20`), and `0x36` frees it.
- **Reset and save states** show as a jump of the field tick count `$0B19`; the pointers are put back then. Asked every host frame, because a
  reset enters the title's room before the first field tick.
- **No clip:** entity `+$11` bit `$04`; on release it goes back to what it was.
- **Checkboxes:** the manifest's options `act_<n>` and `room_<hex>`, read once when the game starts. Labels are the everscript extension's room
  names; `tests/room-tour.test.mts` holds the manifest and `kRooms` together.
- **Switches:** `SOE_ROOM_TOUR=0` off, `=1` on without the launcher; `SOE_ROOM_TOUR_FIRST=<n>` begins with the n-th room of the list; `SOE_ROOM_TOUR_SEED=<n>`
  makes the shuffle repeatable;
  `SOE_ROOM_TOUR_KEYS=<first>-<last>:<n|c>,...` holds a key in a headless run (n next, c no clip, in field ticks).

## MesenCE counterpart

None yet. It is possible: MesenCE's Lua reads the keyboard and writes the ROM.

## Checks

All 2026-12-23, headless, isolated copies of the build with only this mod, starting from a save in room `0x51`.

| What | Result |
|---|---|
| All 127 rooms, by 127 presses | each reached in order, faded in, party at (80, 80) pixels and free |
| Shift in room `0x25`, where (10, 10) is a wall | without it the Boy does not move, with it he does; the flag is gone after release |
| Door `0x51` to `0x25` during the tour | arrives, nobody there, party free |
| The same door after loading a save state | the village's people are there again |
| Reset during the tour | the title plays as without the tour |
| With God mode on, Shift in room `0x25`; the Windwalker | both work |
| `ctest` | 15/15 |
| 2026-12-24, choices in `state.toml`: all rooms; act 0 off; only four rooms of act 0; nothing ticked | `0x15 0x61 0x31 ...`; begins at `0x38`; those four, then again; no room change |
| 2026-12-24, act 0 shuffled, 18 presses | three rounds, each room once in each, a new order each time |
| 2026-12-24, the launcher's page | sections, checkboxes and Shuffle as described |

Not checked: a real keyboard and window, every step-on and B script in the empty rooms.
