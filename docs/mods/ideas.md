# Ideas for mods

Noted, **not started**, and not to be started without the owner's word (2026-12-23). Size: M days, L weeks. *Game* means the
mod changes the game, *picture* that it only draws.

| Idea | Kind, size | What it is | What it needs first |
|---|---|---|---|
| Live script console | game, L | Type Everscript into a console in the running game; it runs at once | a script compiler in or beside the game; a safe place in WRAM and a free script slot |
| Glitch museum | game, M | A menu of famous glitches, each set up one step before it happens, with the memory it breaks shown live | a set-up per glitch: states cannot be shipped, so scripted from the player's own ROM |
| Ghost race | picture, M | Race a recorded run: its Boy and Dog run beside you, with the time difference | a track file (room, position, frame) from a recording. Not `04-complete-run`: it is no playthrough ([bugs-and-todos.md](../bugs-and-todos.md) §1.3) |
| Asynchronous souls | game, L | Other players' deaths and messages appear in your world | a server, moderation, privacy; decided by the owner |
| Learning enemies | game, L | Enemies adapt to how you fight | a hook at the enemies' decisions; learned state must be in save states |

## Two boys online

What the other recomps do, read from their repositories on 2026-12-23, none of them tried:

| Project | Multiplayer |
|---|---|
| [Mega Man X](https://github.com/mstan/MegaManXSNESRecomp) | **online co-op**, built on couch co-op |
| [Mega Man X2](https://github.com/mstan/MegaManX2Recomp) | none in its README |
| [Gundam Wing: Endless Duel](https://github.com/TechnicallyComputers/GundamWingEndlessDuelSNESRecomp) | online versus, rollback |
| [Super Mario Kart](https://github.com/sp00nznet/mk) | online, lockstep with input delay |

Mega Man X in short: the game's player routine runs twice a frame, with the second player's state kept apart; enemies and world
run once. **Only the buttons go over the network**, each machine runs the whole game. Both players bring their own ROM, the
host's mods and settings apply to both, both start from power-on, and the camera is shared with a limit on the distance.

The framework part is in our snesrecomp already: delay-based and rollback netplay (`snesrecomp/docs/RECOMP_NET.md`,
`ROLLBACK.md`), lobbies, direct connection. What is ours to do, in order:

1. **Two boys as a mod here.** They exist only as a ROM hack in everscript-vscode; a mod works against the stock ROM.
2. **All mod state in save states** and in the check that both machines agree. Today state kept in C is in neither.
3. **Decide what happens when the boys part:** rooms, menus and scripts are the game's, and it has one of each.
4. **Switch netplay on** with input delay; rollback later (a snapshot is about 300 KB, every frame).

Our advantage: the game already runs identically from power-on, which is what sending only buttons relies on.
