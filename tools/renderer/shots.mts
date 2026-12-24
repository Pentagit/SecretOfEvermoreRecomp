// The mod 3D maps on real scenes: starts the game from checkpoints of a movie (tools/compare/checkpoints.mts), plays each
// a little and writes the game's picture beside the mod's, as PNG. The pictures hold the game's art: they stay in out/.
//
//   node tools/renderer/shots.mts [checkpoint.mmo ...] [--frames 60,90] [--out dir] [--exe file] [--rom file] [--jobs 4] [--log]
//   without checkpoints: all in .cache/compare/checkpoints/04-complete-run. The mod's switches (SOE_MAPS3D_*) pass through.
import { mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { basename, join } from 'node:path';
import { crc32, deflateSync } from 'node:zlib';
import { REPO, defaultRom } from '../compare/paths.mts';
import { defaultExe, runRecomp } from '../compare/recomp.mts';

const LINES = 224;

export function chunk(type: string, data: Buffer): Buffer {
    const body = Buffer.concat([Buffer.from(type, 'latin1'), data]), out = Buffer.alloc(body.length + 8);
    out.writeUInt32BE(data.length, 0);
    body.copy(out, 4);
    out.writeUInt32BE(crc32(body), body.length + 4);
    return out;
}

/** BGRX rows as a PNG, each dot `zoom` times. */
export function png(bgrx: Buffer, width: number, zoom = 1): Buffer {
    const height = bgrx.length / 4 / width, w = width * zoom, h = height * zoom, raw = Buffer.alloc((w * 3 + 1) * h);
    for (let y = 0; y < h; y++)
        for (let x = 0; x < w; x++) {
            const from = (Math.floor(y / zoom) * width + Math.floor(x / zoom)) * 4, to = y * (w * 3 + 1) + 1 + x * 3;
            raw[to] = bgrx[from + 2]; raw[to + 1] = bgrx[from + 1]; raw[to + 2] = bgrx[from];
        }
    const head = Buffer.alloc(13);
    head.writeUInt32BE(w, 0); head.writeUInt32BE(h, 4); head[8] = 8; head[9] = 2;
    return Buffer.concat([Buffer.from([0x89, 0x50, 0x4E, 0x47, 13, 10, 26, 10]), chunk('IHDR', head), chunk('IDAT', deflateSync(raw)), chunk('IEND', Buffer.alloc(0))]);
}

async function main(argv: string[]): Promise<void> {
    const files: string[] = [], opt: Record<string, string> = {};
    for (let i = 0; i < argv.length; i++) {
        if (argv[i] === '--log') opt.log = '1';
        else if (argv[i].startsWith('--')) opt[argv[i].slice(2)] = argv[++i];
        else files.push(argv[i]);
    }
    const dir = join(REPO, '.cache', 'compare', 'checkpoints', '04-complete-run');
    if (!files.length) files.push(...readdirSync(dir).filter(f => f.endsWith('.mmo')).sort().map(f => join(dir, f)));
    const rom = opt.rom ?? defaultRom(), out = opt.out ?? join(REPO, 'out', 'renderer', 'shots');
    if (!rom) throw new Error('no ROM: --rom file');
    const frames = (opt.frames ?? '60').split(',').map(Number);
    mkdirSync(out, { recursive: true });
    const one = async (file: string): Promise<void> => {
        const tmp = mkdtempSync(join(tmpdir(), 'soe-shots-')), name = basename(file, '.mmo');
        let log = '';
        // runRecomp reads the environment when it starts the game, before it first waits
        Object.assign(process.env, { SOE_MAPS3D: '1', SOE_MAPS3D_LOG: '1', SOE_MAPS3D_SHOT: tmp, SOE_MAPS3D_SHOT_FRAMES: frames.join(',') });
        try {
            await runRecomp({ exe: opt.exe ?? defaultExe(), rom, to: 1e9, regions: ['wram'], replay: file, atNmi: true,
                script: [`wait ${Math.max(...frames) + 5}`, 'quit'], onStderr: d => { log += d; } }, () => {}).done;
        } catch (e) { console.error(`${name}: ${(e as Error).message}`); }
        const shots = readdirSync(tmp);
        for (const f of shots) {
            const [, number, kind, width] = f.match(/^(\d+)-(\w+)-(\d+)\.bgrx$/)!;
            if (kind !== 'game' && kind !== 'window') continue;
            const data = readFileSync(join(tmp, f)), zoom = kind === 'game' ? 3 : Math.max(1, Math.round(3 * LINES / (data.length / 4 / Number(width))));
            writeFileSync(join(out, `${name}-${number}-${kind}.png`), png(data, Number(width), zoom));
        }
        const lines = log.split('\n').filter(l => l.includes('[maps3d]'));
        console.log(`${name}: ${shots.filter(f => f.includes('window')).length} of ${frames.length} frames in 3D${opt.log ? '\n' + lines.join('\n') : ''}`);
        rmSync(tmp, { recursive: true, force: true });
    };
    const queue = [...files];
    await Promise.all(Array.from({ length: Number(opt.jobs ?? 4) }, async () => { for (let f; (f = queue.shift());) await one(f); }));
}

if (process.argv[1] && import.meta.filename === process.argv[1]) await main(process.argv.slice(2));
