// A replay for the backends, from either format: an .evsmv recording or a MesenCE movie (.mmo). A movie recorded from
// power-on has no start: both backends power on with zeroed RAM. `start` is how a movie with a save state began: MesenCE
// loads the state itself, the recomp its memory, FastROM, SPC700 and S-DSP. SOE_MMO_FRESH=1 compares the backends
// instead: both power on with the movie's WRAM and SRAM only, in lockstep, though that run is not the recording.
import { readFileSync } from 'node:fs';
import { parseEvsmv, parseMesenMovie } from './movie.mts';

const POLL_SHIFT = 1;

/** `nmi`: the NMIs taken before the start, for a checkpoint of a longer movie (checkpoints.mts). */
export interface Replay { nmi?: number; pads: Uint16Array; count: number; start: { state: Uint8Array; midGame: boolean; fields: Uint8Array; wram: Uint8Array; sram: Uint8Array; aram: Uint8Array; dsp: Uint8Array; hw: Uint8Array; fresh: boolean } | null }

export function readReplay(path: string): Replay {
    if (/\.mmo$/i.test(path)) {
        const movie = parseMesenMovie(readFileSync(path));
        // Row r is the poll at the end of frame r; the backends take pads[n] at the poll after n frames.
        const pads = new Uint16Array(movie.count + POLL_SHIFT);
        pads.set(movie.pads, POLL_SHIFT);
        return { pads, count: pads.length, nmi: movie.nmi, start: movie.start && { ...movie.start, fresh: process.env.SOE_MMO_FRESH === '1' } };
    }
    const pads = parseEvsmv(readFileSync(path, 'utf8'));
    return { pads, count: pads.length, start: null };
}
