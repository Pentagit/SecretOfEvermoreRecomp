// The survey: every room measured all over. A picture shows one place, this says where in the whole game something is wrong, before and after a change.
//
//   node tools/renderer/survey.mts [room ...]            # the net (docs/renderer/bones.md): tears, and jumps with smeared paint. The whole room at once,
//                                                        # all rooms in half a minute. Needs `lab.mts build` and states (`lab.mts go`)
//        [--walk]: puts the Boy at every border and in every square of the room instead: holes one looks through, how much of him is left, and whether
//                  he stands on the ground. A second or two for ten places: name the rooms, or take the part you changed (--part 1/4)
//        [--step 192]: pixels between two places         [--borders]: only the borders
//        [--least 0.6]: names places where less than this part of him is left
//        [--save file.json]: keeps the numbers           [--against file.json]: names the rooms that differ from kept ones
//        [--where 6]: how many of the worst places are named per room; 6 when rooms are named
import { existsSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { measure, type Heights } from './heights.mts';
import { STATES, each, run } from './lab.mts';

const NODE = 4, CELL = 16, NEAR = 40, WAIT = 30, MOST = 160, ISLAND = 0.1;      // pixels, pixels, pixels, frames, places a room

/** The ground that hangs together with a good part of the room's: collision also leaves patches open that no way leads to. */
export function reachable(m: Heights): Uint8Array {
    const patch = new Int32Array(m.w * m.h), size = [0];
    for (let s = 0; s < patch.length; s++) {
        if (!m.walk[s] || patch[s]) continue;
        const todo = [s], n = size.length;
        patch[s] = n;
        for (let k = 0; k < todo.length; k++) {
            const i = todo[k], x = i % m.w;
            for (const o of [x > 0 ? i - 1 : -1, x + 1 < m.w ? i + 1 : -1, i - m.w, i + m.w]) if (o >= 0 && o < patch.length && m.walk[o] && !patch[o]) patch[o] = n, todo.push(o);
        }
        size.push(todo.length);
    }
    const most = Math.max(...size);
    return Uint8Array.from(patch, p => p && size[p] >= most * ISLAND ? 1 : 0);
}

/** Where he can walk: in every stretch along a border the spot nearest to it, and in every square of the room the one nearest to its middle. */
export function places(m: Heights, step: number, borders = false): { x: number; y: number }[] {
    const best = new Map<string, { x: number; y: number; far: number }>(), walk = reachable(m), W = m.w * NODE, H = m.h * NODE;
    const take = (key: string, x: number, y: number, far: number): void => { const b = best.get(key); if (!b || far < b.far) best.set(key, { x, y, far }); };
    for (let gy = 0; gy < m.h; gy++) for (let gx = 0; gx < m.w; gx++) {
        // his feet need a node of ground on both sides
        if (!walk[gy * m.w + gx] || !walk[gy * m.w + gx - 1] || !walk[gy * m.w + gx + 1]) continue;
        const x = gx * NODE + 2, y = gy * NODE + 2, i = Math.floor(x / step), j = Math.floor(y / step), off = Math.abs(x % step - step / 2) / step, up = Math.abs(y % step - step / 2) / step;
        if (y < NEAR) take(`n${i}`, x, y, y + off);
        if (H - y < NEAR) take(`s${i}`, x, y, H - y + off);
        if (x < NEAR) take(`w${j}`, x, y, x + up);
        if (W - x < NEAR) take(`e${j}`, x, y, W - x + up);
        if (!borders) take(`${i},${j}`, x, y, Math.hypot(off, up));
    }
    return [...best.values()].map(({ x, y }) => ({ x, y }));
}

const word = (v: number): string => Buffer.from([v & 255, v >> 8 & 255]).toString('hex');

export type Cell = { x: number; y: number; tears: number; jumps: number; worst: number };
export type Spot = { x: number; y: number; on: number; ground: number; game: number; here: number; holes: number; hole: [number, number] };
export type Room = { places: number; holes: number; hole: string; tears: number; jumps: number; tall: number; worst: number; hidden: string[]; off: string[]; cells: Cell[]; at: Spot[] };

/** What one start of the program says: per place its last lines (by then the view has come to rest), of the net every cell seen from anywhere. */
export function readLog(log: string, room: string, at: { x: number; y: number }[]): { spots: Spot[]; cells: Cell[] } {
    const cells = new Map<string, Cell>(), last = new Map<string, Spot>();
    let holes = 0, hole: [number, number] = [0, 0], here: string | null = null;
    for (const line of log.split('\n')) {
        const b = line.match(/room \$(..) boy at (-?\d+),(-?\d+) on (-?\d+), ground (-?\d+): (\d+) dots in the game, (\d+) here/);
        if (b) {
            const p = b[1].toLowerCase() === room ? at.find(p => Math.abs(+b[2] - p.x) < 6 && Math.abs(+b[3] - p.y) < 6) : undefined;
            here = p ? `${p.x},${p.y}` : null;
            if (p) last.set(here!, { ...p, on: +b[4], ground: +b[5], game: +b[6], here: +b[7], holes, hole });
            continue;
        }
        const h = line.match(/holes: (\d+) dots inside, \d+ in all, most near (-?\d+),(-?\d+)/);
        if (h) { holes = +h[1], hole = [+h[2], +h[3]]; continue; }
        if (!line.startsWith('[maps3d] net') || !here) continue;
        for (const m of line.matchAll(/(-?\d+),(-?\d+):(\d+)\/(\d+)\/(\d+)/g)) {
            const c = cells.get(`${m[1]},${m[2]}`), now = { x: +m[1], y: +m[2], tears: +m[3], jumps: +m[4], worst: +m[5] };
            // The same cell from another place: the edge of the window cuts some, so the largest count is the cell's.
            if (!c || now.tears + now.jumps > c.tears + c.jumps) cells.set(`${m[1]},${m[2]}`, now);
        }
    }
    return { spots: [...last.values()], cells: [...cells.values()] };
}

const NONE: Room = { places: 0, holes: 0, hole: '', tears: 0, jumps: 0, tall: 0, worst: 0, hidden: [], off: [], cells: [], at: [] };

/** The net of the whole room, from one picture. */
async function net(room: string): Promise<Room | null> {
    const env = { SOE_MAPS3D_SCALE: '1', SOE_MAPS3D_SMOKE: '0', SOE_MAPS3D_LIGHT: 'off', SOE_MAPS3D_WATER: '1', SOE_MAPS3D_EVERY: '10', SOE_MAPS3D_VIEW: 'bones', SOE_MAPS3D_WHOLE: '1' };
    const start = (frames: number): Promise<string> => run({ name: `net-${room}`, state: join(STATES, `${room}.sav`), script: `loadstate 0\nturbo on\nwait ${frames}\nquit\n`, timeout: 15000, env });
    for (const frames of [44, 124]) {
        const dir = await start(frames).catch(() => start(frames)), log = readFileSync(join(dir, 'run.log'), 'utf8');      // one start in a hundred hangs
        rmSync(dir, { recursive: true, force: true });
        const line = log.split('\n').filter(l => l.startsWith('[maps3d] net')).at(-1);
        if (!line) continue;
        const cells = [...line.matchAll(/(-?\d+),(-?\d+):(\d+)\/(\d+)\/(\d+)/g)].map(m => ({ x: +m[1], y: +m[2], tears: +m[3], jumps: +m[4], worst: +m[5] }));
        return total({ ...NONE, cells });
    }
    return null;
}

function total(out: Room): Room {
    for (const c of out.cells) out.tears += c.tears, out.jumps += c.jumps, out.tall += c.worst >= 24 ? 1 : 0, out.worst = Math.max(out.worst, c.worst);
    return out;
}

async function walk(room: string, step: number, borders: boolean, least: number): Promise<Room | null> {
    const m = await measure(room, 40) ?? await measure(room, 120);
    if (!m) return null;
    const at = places(m, step, borders).slice(0, MOST), cw = m.w * NODE / CELL, ch = m.h * NODE / CELL;
    if (!at.length) return NONE;
    // The state again before each place, so that no door leads him away from the next.
    const script = at.flatMap(p => ['loadstate 0', 'wait 5', ...[[0x4EA3, p.x], [0x4EA5, p.y], [0x4F51, p.x - 20], [0x4F53, p.y + 6]].map(([a, v]) => `pokefor ${a.toString(16)} ${word(v)} 3`), `wait ${WAIT}`]);
    const dir = await run({ name: `survey-${room}`, state: join(STATES, `${room}.sav`), script: ['turbo on', ...script, 'quit', ''].join('\n'), timeout: 20000 + 2500 * at.length,
        env: { SOE_MAPS3D_SCALE: '1', SOE_MAPS3D_SMOKE: '0', SOE_MAPS3D_LIGHT: 'off', SOE_MAPS3D_WATER: '1', SOE_MAPS3D_EVERY: '10', SOE_MAPS3D_VIEW: 'bones', SOE_WIDESCREEN: '1', SNESRECOMP_WS_EXTRA: '43' } });
    const { spots, cells } = readLog(readFileSync(join(dir, 'run.log'), 'utf8'), room, at);
    rmSync(dir, { recursive: true, force: true });       // its copy of the program's data is large
    const inside = cells.filter(c => c.x >= 0 && c.y >= 0 && c.x < cw && c.y < ch), out: Room = { ...NONE, places: spots.length, hidden: [], off: [], cells: inside, at: spots };
    for (const s of spots) {
        if (s.holes > out.holes) out.holes = s.holes, out.hole = `${s.hole} from ${s.x},${s.y}`;
        if (s.game >= 40 && s.here < s.game * least) out.hidden.push(`${s.x},${s.y} ${Math.round(100 * s.here / s.game)} %`);
        if (Math.abs(s.on - s.ground) > 8) out.off.push(`${s.x},${s.y} at ${s.on}, ground ${s.ground}`);       // in water he sinks in to the knees only
    }
    return total(out);
}

/** The faulty cells that touch, as one place: where it begins, how many cells, what is worst in it. */
export function clusters(cells: Cell[], bad: (c: Cell) => number): { at: string; cells: number; sum: number; worst: number }[] {
    const left = new Map(cells.filter(c => bad(c) > 0).map(c => [`${c.x},${c.y}`, c])), out = [];
    for (const [key, c] of left) {
        const todo = [c];
        let x0 = c.x, y0 = c.y, x1 = c.x, y1 = c.y, sum = 0, worst = 0;
        left.delete(key);
        for (let n = 0; n < todo.length; n++) {
            const a = todo[n];
            x0 = Math.min(x0, a.x), x1 = Math.max(x1, a.x), y0 = Math.min(y0, a.y), y1 = Math.max(y1, a.y), sum += bad(a), worst = Math.max(worst, a.worst);
            for (let dy = -1; dy <= 1; dy++) for (let dx = -1; dx <= 1; dx++) { const k = `${a.x + dx},${a.y + dy}`, b = left.get(k); if (b) left.delete(k), todo.push(b); }
        }
        out.push({ at: `${x0 * CELL},${y0 * CELL}-${(x1 + 1) * CELL},${(y1 + 1) * CELL}`, cells: todo.length, sum, worst });
    }
    return out.sort((a, b) => b.sum - a.sum);
}

async function main(argv: string[]): Promise<void> {
    const names: string[] = [], opt: Record<string, string> = {}, flags = ['borders', 'walk'];
    for (let i = 0; i < argv.length; i++) if (!argv[i].startsWith('--')) names.push(argv[i].toLowerCase().replace(/^0x/, '')); else if (flags.includes(argv[i].slice(2))) opt[argv[i].slice(2)] = '1'; else opt[argv[i].slice(2)] = argv[++i];
    const [part, parts] = (opt.part ?? '1/1').split('/').map(Number);
    const rooms = (names.length ? names : readdirSync(STATES).filter(f => /^[0-9a-f]{2}\.sav$/.test(f)).map(f => f.slice(0, 2)).sort()).filter((_, i) => i % parts === part - 1), walks = !!(opt.walk || opt.borders);
    const was: Record<string, Room> = opt.against && existsSync(opt.against) ? JSON.parse(readFileSync(opt.against, 'utf8')) : {}, now: Record<string, Room> = {};
    console.log(walks ? 'room  places  holes  tears  jumps  tall cells  worst  hidden  off ground' : 'room  tears  jumps  tall cells  worst');
    await each(rooms, async room => {
        const r = walks ? await walk(room, +(opt.step ?? 192), opt.borders === '1', +(opt.least ?? 0.6)) : await net(room), b = was[room];
        if (!r) { console.log(`${room}  draws nothing`); return; }
        now[room] = r;
        const n = (v: number, o?: number): string => `${v}${o === undefined || o === v ? '' : ` (${o})`}`;
        const faults = [n(r.tears, b?.tears), n(r.jumps, b?.jumps), n(r.tall, b?.tall), n(r.worst, b?.worst)];
        const row = walks ? [r.places, n(r.holes, b?.holes), ...faults, n(r.hidden.length, b?.hidden.length), n(r.off.length, b?.off.length)] : faults;
        if (names.length || !opt.against || row.some(v => String(v).includes('('))) console.log([room, ...row].map(v => String(v).padEnd(walks ? 7 : 14)).join(' '));
        const where = +(opt.where ?? (names.length ? 6 : 0));
        if (!where) return;
        if (r.holes) console.log(`   hole     ${r.hole}: ${r.holes} dots`);
        for (const c of clusters(r.cells, c => c.tears).slice(0, where)) console.log(`   tears    ${c.at}: ${c.sum}`);
        for (const c of clusters(r.cells, c => c.worst >= 24 ? c.jumps : 0).slice(0, where)) console.log(`   jumps    ${c.at}: ${c.sum}, up to ${c.worst} px`);
        for (const h of r.hidden.slice(0, where)) console.log(`   hidden   ${h}`);
        for (const h of r.off.slice(0, where)) console.log(`   off      ${h}`);
    });
    if (opt.save) writeFileSync(opt.save, JSON.stringify(now));
    const all = Object.values(now), sum = (f: (r: Room) => number): number => all.reduce((n, r) => n + f(r), 0);
const old = Object.keys(now).map(k => was[k]).filter(Boolean), before = (f: (r: Room) => number): string => old.length ? ` (${old.reduce((n, r) => n + f(r), 0)})` : '';
    console.log(`${all.length} rooms: ${sum(r => r.tears)}${before(r => r.tears)} tears in ${all.filter(r => r.tears).length} rooms, ${sum(r => r.jumps)}${before(r => r.jumps)} jumps, ${sum(r => r.tall)}${before(r => r.tall)} cells with one of 24 px and more`
        + (walks ? `; ${sum(r => r.places)} places: holes in ${all.filter(r => r.holes > 4).length} rooms, the Boy hidden at ${sum(r => r.hidden.length)}, off the ground at ${sum(r => r.off.length)}` : ''));
}

if (process.argv[1] && resolve(process.argv[1]) === import.meta.filename) await main(process.argv.slice(2)).catch(e => { console.error((e as Error).message); process.exitCode = 1; });
