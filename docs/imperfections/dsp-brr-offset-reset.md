# BRR Offset at Power-On

**Status:** fixed in our glue (2026-11-30, `DspVoicesAtPowerOn` in `src/game_rtl.c`); the framework fix is on the PR branch
`round2/dsp-voice-fidelity` ([../pr/10-sdsp-sync.md](../pr/10-sdsp-sync.md)). Showed in `compare --sound` only.

## What happened
A voice's BRR offset starts at 1 on MesenCE and 0 in snesrecomp's per-clock S-DSP (`dsp_clock.c`, its reset). All 8 voices
differed until each was first keyed on, which sets 1 on both sides, so replays from power-on showed `sound` differing at keys
1-320 (the committed 01 and 02 both). Replay i04 starts from a console already running, and i05 and i06 from a mid-game state, so
they did not.

## Why keys 1-320
They are the boot and the Squaresoft logo, which plays no sound: the reset code uploads the sound driver, decompresses, checks the
save memory, and the logo fades in and out (recomp picture, replay 01: the logo fading at NMI 300, black at 330, the intro scene
fading in at 420; checked 2026-11-07, pictures not kept). No voice is keyed on in that time. The first sound load after the logo,
right after NMI 319, uploads the intro's music and keys its voices on; from then on both sides have offset 1.

The same load was the wall the parity work stood at for days: everything through NMI 319 matched MesenCE early on, and that load's
sound-port handshakes were the first thing that parted ([apu-port-handshake.md](apu-port-handshake.md), PR 1).

## Effect
None: only the `brrOffset` fields differed in that range. A voice not yet keyed on makes no sound, and ARAM, the S-DSP
registers and the output samples matched. The game cannot read the offset.

## The fix
The offset is a power-on value, like the others the glue already sets from outside. The glue sets all 8 voices to 1 before
the S-DSP runs its first clock (`AnchorApuAtPowerOn`) and again after a console reset (`GameHardwareReset`, which snesrecomp
calls after resetting the machine). 1 is what a reference S-DSP holds there (blargg's, bsnes, MesenCE). The framework commit
on `round2/dsp-voice-fidelity` does the same in `dsp_clockReset`, with a C test; once it is in snesrecomp the glue's two
lines can go.

Measured 2026-11-30 on plain snesrecomp main f970cbfb with the glue fix, native, replay 01 to NMI 2700, regions
wram, aram, dsp, sound: keys 1-320 match; the first difference is 2671 ([dsp-endx-read.md](dsp-endx-read.md)).
