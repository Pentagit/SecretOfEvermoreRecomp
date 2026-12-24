// Height maps: how high the 3D maps mod lays every spot of a room, as a small picture in our own colours, and the spots that look wrong.
// Most rooms are flat, so what sticks out of such a map is a fault or a cliff. The pictures hold numbers the mod worked out, nothing of the
// game's art: they are kept in docs/3d/heights/, and a changed one in a commit shows what a change did to the rooms.
//
//   node tools/renderer/heights.mts [room ...]       # all rooms with a state (tools/renderer/lab.mts go), about a minute. Needs `lab.mts build`
//        [--out dir]: elsewhere than docs/3d/heights
//        [--compare]: writes nothing there, only says which rooms are no longer as they are kept
//   node tools/renderer/heights.mts read <heights.bin> <out.png>       # one dump of the mod (SOE_MAPS3D_SHOT)
import { existsSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { deflateSync } from 'node:zlib';
import { REPO } from '../compare/paths.mts';
import { STATES, each, run } from './lab.mts';
import { chunk } from './shots.mts';

const NODE = 4;      // room pixels
export type Heights = { w: number; h: number; low: Float32Array; high: Float32Array; level: Float32Array; walk: Uint8Array; cover: Uint8Array };
export type Fault = { kind: 'step' | 'post' | 'bump' | 'tower'; x: number; y: number; size: number; by: number };

/** What M3dWorldDump writes. */
export function parse(file: Buffer): Heights {
    const w = file.readInt32LE(0), h = file.readInt32LE(4), n = w * h, floats = (k: number): Float32Array => new Float32Array(file.buffer.slice(file.byteOffset + 8 + 4 * n * k, file.byteOffset + 8 + 4 * n * (k + 1)));
    const bytes = (k: number): Uint8Array => file.subarray(8 + 16 * n + n * k, 8 + 16 * n + n * (k + 1));
    return { w, h, low: floats(0), high: floats(1), level: floats(2), walk: bytes(0), cover: bytes(1) };
}

/* ---- the picture: one dot a node, 32 colours, each in a lighter shade where one can walk ---- */

const CLIFFS = [[40, 60, 200], [40, 170, 60], [210, 50, 40], [230, 220, 60], [230, 130, 30], [40, 200, 210]], GREYS = 24, BELOW = CLIFFS.length + GREYS;

/** The floors in colours: the ground blue, one cliff up green, two red, three yellow. All between is grey, lighter the higher; violet lies below. */
export function shade(height: number, cliff: number): number {
    if (height < -2) return BELOW;
    const k = Math.round(height / cliff);
    if (k < CLIFFS.length && Math.abs(height - k * cliff) < 3) return k;
    return CLIFFS.length + Math.min(GREYS - 1, Math.floor(Math.max(0, height) / 8));
}

export function picture(m: Heights, cliff: number): Buffer {
    const rows = Buffer.alloc((m.w + 1) * m.h), palette = Buffer.alloc(64 * 3);
    const colours = [...CLIFFS, ...Array.from({ length: GREYS }, (_, k) => Array(3).fill(50 + k * 8)), [120, 0, 160]];
    colours.forEach((c, k) => c.forEach((v, i) => { palette[k * 3 + i] = v, palette[(k + 32) * 3 + i] = Math.min(255, v + 45); }));
    // One sheet of leaves over the whole room (BG1 scrolls by itself) would hide all that lies below it.
    const shown = m.high.every(v => v === m.high[0]) ? m.low : m.high;
    for (let y = 0; y < m.h; y++) for (let x = 0; x < m.w; x++) { const i = y * m.w + x; rows[y * (m.w + 1) + 1 + x] = shade(shown[i], cliff) + (m.walk[i] ? 32 : 0); }
    const head = Buffer.alloc(13);
    head.writeUInt32BE(m.w, 0), head.writeUInt32BE(m.h, 4), head[8] = 8, head[9] = 3;
    return Buffer.concat([Buffer.from([0x89, 0x50, 0x4E, 0x47, 13, 10, 26, 10]), chunk('IHDR', head), chunk('PLTE', palette), chunk('IDAT', deflateSync(rows, { level: 9 })), chunk('IEND', Buffer.alloc(0))]);
}

/* ---- what looks wrong ---- */

/** Spots of one kind that touch, as one fault: the place in room pixels, how many nodes, the largest difference. */
function gather(m: Heights, kind: Fault['kind'], by: Float32Array): Fault[] {
    const seen = new Uint8Array(by.length), out: Fault[] = [];
    for (let s = 0; s < by.length; s++) {
        if (!by[s] || seen[s]) continue;
        const todo = [s];
        let most = 0, sx = 0, sy = 0;
        seen[s] = 1;
        for (let k = 0; k < todo.length; k++) {
            const i = todo[k], x = i % m.w, y = (i - x) / m.w;
            most = Math.max(most, by[i]), sx += x, sy += y;
            for (let dy = -1; dy <= 1; dy++) for (let dx = -1; dx <= 1; dx++) {
                const nx = x + dx, ny = y + dy, n = ny * m.w + nx;
                if (nx >= 0 && ny >= 0 && nx < m.w && ny < m.h && by[n] && !seen[n]) seen[n] = 1, todo.push(n);
            }
        }
        out.push({ kind, x: Math.round(sx / todo.length) * NODE, y: Math.round(sy / todo.length) * NODE, size: todo.length, by: Math.round(most) });
    }
    return out;
}

/**
 * step: two spots one walks between, one much higher than the other. bump: the ground one walks on is not at the height one walks at.
 * post: one or two columns far above both sides. tower: higher than anything in the game is. A room with cliffs has steps of its own: none are named there.
 */
export function faults(m: Heights, hills = false): Fault[] {
    const { w, h, high, low, level, walk, cover } = m, n = w * h, kinds = { step: new Float32Array(n), bump: new Float32Array(n), post: new Float32Array(n), tower: new Float32Array(n) };
    for (let i = 0; i < n; i++) {
        const x = i % w, y = (i - x) / w;
        if (walk[i] && !hills) {
            for (const o of [x + 1 < w ? i + 1 : -1, y + 1 < h ? i + w : -1]) if (o >= 0 && walk[o] && Math.abs(level[i] - level[o]) > 12) kinds.step[i] = Math.abs(level[i] - level[o]);
            if (!cover[i] && Math.abs(low[i] - level[i]) > 8) kinds.bump[i] = Math.abs(low[i] - level[i]);
        }
        if (high[i] > 200) kinds.tower[i] = high[i];
        for (const wide of [1, 2]) {
            if (x < 1 || x + wide >= w) continue;
            const side = Math.max(high[i - 1], high[i + wide]), own = Math.min(high[i], high[i + wide - 1]);
            if (own - side > 20) for (let k = 0; k < wide; k++) kinds.post[i + k] = own - side;
        }
    }
    const least = { step: 1, bump: 4, post: 4, tower: 4 };
    return (Object.keys(kinds) as Fault['kind'][]).flatMap(k => gather(m, k, kinds[k])).filter(f => f.size >= least[f.kind]).sort((a, b) => b.size * b.by - a.size * a.by);
}

/* ---- all rooms ---- */

/** How high a cliff is in the rooms whose floors have several levels. */
function cliffs(): Map<string, number> {
    const lines = readFileSync(join(REPO, 'src/soe_maps3d_rough.inc'), 'utf8').matchAll(/\{ 0x([0-9A-F]{2}), kRoughCliff, 0, 0, 0, 0, (\d+)/g);
    return new Map([...lines].map(l => [l[1].toLowerCase(), +l[2]]));
}

const SAYS: Record<Fault['kind'], string> = { step: 'a step', bump: 'a bump in the ground', post: 'a post', tower: 'a tower' };

function page(rooms: { room: string; m: Heights; bad: Fault[] }[]): string {
    const flat = (m: Heights): boolean => m.level.every((v, i) => !m.walk[i] || Math.abs(v) < 3);
    return `# Height maps of all rooms

Written by \`node tools/renderer/heights.mts\` from what the 3D maps mod works out while it runs; do not edit. One dot is 4×4 room pixels. The colours are ours, not the
game's: **blue** is the ground, **green** one cliff higher, **red** two, **yellow** three; grey lies between, the lighter the higher; violet lies below the ground.
The lighter shade of a colour is where one can walk.

**How to read one:** hardly any room has cliffs, so where one walks should be one even blue. A walkable patch of another colour is a level that leaked, a thin line a
post, a grey spot in the middle of a path a bulge. The table lists what a program finds that way; it can be wrong, a look at the room decides
(\`lab.mts look <room>@<x>,<y>\`). \`heights.mts --compare\` says which rooms a change touched.

| Room | Size | Floors | Suspicious, worst first (room pixels) | |
|---|---|---|---|---|
${rooms.map(({ room, m, bad }) => `| \`0x${room.toUpperCase()}\` | ${m.w * NODE}×${m.h * NODE} | ${flat(m) ? 'one' : 'several'} | ${bad.slice(0, 5).map(f => `${SAYS[f.kind]} of ${f.by} at ${f.x},${f.y}`).join('; ') || '–'}${bad.length > 5 ? `; ${bad.length - 5} more` : ''} | ![${room}](${room}.png) |`).join('\n')}
`;
}

/** What the mod works out for a room, or null when it draws nothing there by that frame. About one start in a hundred hangs before its first line: once more. */
export async function measure(room: string, frame: number): Promise<Heights | null> {
    const start = (): Promise<string> => run({ name: `heights-${room}`, state: join(STATES, `${room}.sav`), frame, timeout: 8000, script: `loadstate 0\nturbo on\nwait ${frame + 4}\nquit\n`,
        env: { SOE_MAPS3D_SCALE: '1', SOE_MAPS3D_WATER: '0', SOE_MAPS3D_SMOKE: '0', SOE_MAPS3D_EVERY: '10' } });
    const dir = await start().catch(e => { console.error(`${(e as Error).message}; once more`); return start(); }), file = join(dir, 'shot', `${frame}-heights.bin`);
    const m = existsSync(file) ? parse(readFileSync(file)) : null;
    rmSync(dir, { recursive: true, force: true });       // its copy of the program's data is large
    return m;
}

async function main(argv: string[]): Promise<void> {
    if (argv[0] === 'read') { writeFileSync(argv[2], picture(parse(readFileSync(argv[1])), 48)); return; }
    const at = argv.indexOf('--out'), out = at < 0 ? join(REPO, 'docs/3d/heights') : resolve(argv[at + 1]), compare = argv.includes('--compare');
    const named = argv.filter((a, i) => !a.startsWith('--') && (at < 0 || i !== at + 1)).map(a => a.toLowerCase().replace(/^0x/, ''));
    const rooms = named.length ? named : readdirSync(STATES).filter(f => /^[0-9a-f]{2}\.sav$/.test(f)).map(f => f.slice(0, 2)).sort(), tall = cliffs(), done: { room: string; m: Heights; bad: Fault[] }[] = [], none: string[] = [];
    if (!compare) mkdirSync(out, { recursive: true });
    await each(rooms, async room => {
        const m = await measure(room, 40) ?? await measure(room, 120);       // some rooms fade in later
        if (!m) { none.push(room); return; }
        const made = picture(m, tall.get(room) ?? 48), kept = join(out, `${room}.png`);
        done.push({ room, m, bad: faults(m, tall.has(room)) });
        if (!compare) writeFileSync(kept, made);
        else if (!existsSync(kept) || !readFileSync(kept).equals(made)) console.log(`${room}: changed`);
    });
    done.sort((a, b) => a.room < b.room ? -1 : 1);
    if (!compare && !named.length) writeFileSync(join(out, 'README.md'), page(done));
    if (named.length) for (const r of done) for (const f of r.bad.slice(0, 12)) console.log(`${r.room}@${f.x},${f.y}  ${f.kind} of ${f.by}, ${f.size} nodes`);
    console.log(`${done.length} rooms, ${done.filter(r => r.bad.length).length} with something suspicious${none.length ? `; no heights in ${none.sort().join(' ')}` : ''}`);
}

if (process.argv[1] && resolve(process.argv[1]) === import.meta.filename) await main(process.argv.slice(2)).catch(e => { console.error((e as Error).message); process.exitCode = 1; });
