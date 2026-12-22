// Checkpoints of a long movie: MesenCE plays it once and saves its state every N NMIs, so a fault late in the movie is
// looked at from the nearest checkpoint instead of from power-on. The states are MesenCE's: they do not depend on the
// recomp's build and stay good after a fix.
//
//   node tools/compare/checkpoints.mts <movie> [--every 10000] [--to N] [--rom x.sfc] [--out folder]
//   node tools/compare/compare.mts --replay <folder>/<movie>@<nmi>.mmo --reference <the movie's .crc> ...
//
// Each checkpoint is a movie of its own (.mmo: the state, then the input from there) with one file more, Checkpoint.txt:
// "nmi <n>", the NMIs taken before it, which compare.mts takes off the keys of --reference. A state holds memory from
// your own ROM: .cache/ is not committed.
import { mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { basename, extname, join, relative, resolve } from 'node:path';
import { CHECKPOINT_FILE, inflateState, stateFields, unzipText, writeZip } from './movie.mts';
import { runMesen } from './mesen.mts';
import { REPO, defaultRom } from './paths.mts';
import { readReplay } from './replay.mts';

const MMO_KEYS: [number, string][] = [
    [0x0080, 'A'], [0x8000, 'B'], [0x0040, 'X'], [0x4000, 'Y'], [0x0020, 'L'], [0x0010, 'R'],
    [0x2000, 'S'], [0x1000, 'T'], [0x0800, 'U'], [0x0400, 'D'], [0x0200, 'L'], [0x0100, 'R'],
];

/** The movie from `frame` on: a poll after n frames of the new run is the poll after frame + n frames of the old one. */
export function inputFrom(pads: Uint16Array, frame: number): string {
    return Array.from(pads.subarray(frame + 1), word => `|..|${MMO_KEYS.map(([bit, key]) => word & bit ? key : '.').join('')}`).join('\n') + '\n';
}

// A state is taken where MesenCE takes its own: at the first instruction after a frame's end, still on line 225 (a DMA can
// hold the CPU past it). The recomp's loader does not start every such state exactly: near the line's start, and with the
// SPC700 late in an opcode, some part at once (docs/imperfections/mesen-state.md). So the
// script saves CANDIDATES frames in a row (Lua does not see the SPC700's step) and the first that starts exactly is kept.
const CANDIDATES = 12;

const IDLE_LOOP_END = 0x808592;   // the idle loop's branch back: the loader takes the NMI before it, MesenCE after

/** A state the recomp starts from exactly: past the line's start, the SPC700 not late in an opcode. */
export function startsExactly(state: Buffer): boolean {
    const fields = stateFields(inflateState(state));
    const low = (name: string) => fields.get(name)![0];
    if ((low('cpu.k') << 16 | fields.get('cpu.pc')!.readUInt16LE(0)) === IDLE_LOOP_END) return false;
    return fields.get('memoryManager.hClock')!.readUInt16LE(0) >= 8 && low('spc.opStep') <= 1 && low('spc.opSubStep') <= 2;
}

const saveLua = (every: number) => `
do
  local due, left = ${every}, ${CANDIDATES}
  emu.addEventCallback(guard("checkpoint", function()
    if nmi_taken < due then return end
    local id
    id = emu.addMemoryCallback(guard("save", function()
      emu.removeMemoryCallback(id, emu.callbackType.exec, 0, 0xFFFFFF)
      if emu.getState()["ppu.scanline"] ~= 225 then return end
      left = left - 1
      if left == 0 then due, left = nmi_taken - nmi_taken % ${every} + ${every}, ${CANDIDATES} end
      local state = emu.createSavestate()
      print("STATE " .. nmi_taken .. " " .. frames .. " " .. state:gsub(".", function(c) return string.format("%02x", c:byte()) end))
    end), emu.callbackType.exec, 0, 0xFFFFFF)
  end), emu.eventType.endFrame)
end`;

async function main(argv: string[]) {
    const opts: Record<string, string> = {}, files: string[] = [];
    for (let i = 0; i < argv.length; i++) argv[i].startsWith('--') ? opts[argv[i].slice(2)] = argv[++i] : files.push(argv[i]);
    const rom = opts.rom ? resolve(opts.rom) : defaultRom();
    if (files.length !== 1 || !rom) { console.error('usage: checkpoints.mts <movie> [--every 10000] [--to N] [--rom x.sfc] [--out folder]'); process.exit(2); }
    const movie = resolve(files[0]), name = basename(movie, extname(movie)).replace(/@\d+$/, ''), replay = readReplay(movie);
    const every = Number(opts.every ?? 10000), to = Number(opts.to ?? replay.count);
    const out = resolve(opts.out ?? join(REPO, '.cache', 'compare', 'checkpoints', name));
    const settings = /\.mmo$/i.test(movie) ? unzipText(readFileSync(movie), 'GameSettings.txt') : '';
    mkdirSync(out, { recursive: true });
    let kept = -every;
    await runMesen({
        rom, to, align: 'nmi', atNmi: true, regions: ['cgram'], stride: to, replay: movie, lua: saveLua(every),
        onLine: line => {
            const [tag, nmi, frame, hex] = line.split(' ');
            if (tag !== 'STATE' || Number(nmi) < kept + CANDIDATES * 2) return;
            const state = Buffer.from(hex, 'hex');
            if (!startsExactly(state)) return;
            kept = Number(nmi);
            const at = (replay.nmi ?? 0) + Number(nmi);   // a checkpoint's own checkpoints count from the whole movie's start
            const file = join(out, `${name}@${String(at).padStart(6, '0')}.mmo`);
            writeFileSync(file, writeZip([
                { name: 'Input.txt', data: Buffer.from(inputFrom(replay.pads, Number(frame))) },
                { name: 'GameSettings.txt', data: Buffer.from(settings) },
                { name: 'SaveState.mss', data: state },
                { name: CHECKPOINT_FILE, data: Buffer.from(`nmi ${at}\n`) },
            ]));
            console.log(`${relative(REPO, file)} (frame ${frame})`);
        },
    }, () => {}).done;
}

if (import.meta.url === `file://${process.argv[1]}`) await main(process.argv.slice(2));
