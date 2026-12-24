// The described space of every room (shape.json: floors, walls, ramps) for the running game: src/soe_maps3d_shapes.inc.
//   node tools/renderer/rooms/shapes.mts --from <everscript>
// With it every upright thing of these rooms (things.json) with its own foot: the table of tiles knows only the usual one.
// Outlines and heights only, as the game's table of tiles: no name, no text, no picture.
import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { openDecoder } from '../decoder.mts';
import { loadRoom } from './room.mts';
import { buildModel, offsets, spotsOf } from './shape.mts';
import type { Room } from './room.mts';
import type { Model, Point, Rect, Shape, ShapeFile, Thing, ThingsFile } from './shape.mts';

const ROOT = resolve(import.meta.dirname, '../../..'), OUT = join(ROOT, 'out/renderer/rooms'), TARGET = join(ROOT, 'src/soe_maps3d_shapes.inc');
const KIND: Record<Shape['kind'], string> = { floor: 'kFloorAt', liquid: 'kPoolAt', wall: 'kWallOn', ramp: 'kRampAlong', bank: 'kBankUp', dome: 'kDomeOver', cone: 'kConeOver', void: 'kEmpty' };
const kColumn = 100;     // as in src/soe_maps3d_panel.c
const points: number[] = [], lines: string[] = [];
const decoder = openDecoder();
let rooms = 0, unmatched = 0;
const clean: string[] = [];
const corners = ([x, y, w, h]: Rect): Point[] => [[x, y], [x + w, y], [x + w, y + h], [x, y + h]];

/** A rectangle without others, as rectangles: rows cut at every edge, equal neighbours joined. */
function without(at: number[], not: number[][]): number[][] {
    const [x0, y0, w, h] = at, cut = (from: number, to: number, of: number[]): number[] => [...new Set([from, to, ...of.filter(v => v > from && v < to)])].sort((a, b) => a - b);
    const xs = cut(x0, x0 + w, not.flatMap(q => [q[0], q[0] + q[2]])), ys = cut(y0, y0 + h, not.flatMap(q => [q[1], q[1] + q[3]])), out: number[][] = [];
    for (let j = 0; j + 1 < ys.length; j++) for (let i = 0; i + 1 < xs.length; i++) {
        if (not.some(q => xs[i] >= q[0] && xs[i] < q[0] + q[2] && ys[j] >= q[1] && ys[j] < q[1] + q[3])) continue;
        const last = out.at(-1);
        if (last && last[1] === ys[j] && last[0] + last[2] === xs[i]) last[2] += xs[i + 1] - xs[i];
        else out.push([xs[i], ys[j], xs[i + 1] - xs[i], ys[j + 1] - ys[j]]);
    }
    for (let k = out.length - 1; k > 0; k--) {
        const above = out.findIndex(q => q[0] === out[k][0] && q[2] === out[k][2] && q[1] + q[3] === out[k][1]);
        if (above >= 0) out[above][3] += out[k][3], out.splice(k, 1);
    }
    return out;
}

function put(p: Point[]): [number, number] {
    const first = points.length / 2;
    for (const [x, y] of p) points.push(Math.round(x), Math.round(y));
    return [first, p.length];
}
/** Cells of BG2 that hold only floor and a painted shadow, each with a cell of the room that shows the same floor without it. */
function shades(r: Room, m: Model, said: Thing[]): void {
    const cell = (i: number): number => (i / r.w >> 4) * r.cw + (i % r.w >> 4), dark = new Set<number>(), other = new Set<number>(), of = new Map<string, number[]>();
    for (const p of m.placed) if (p.thing.layers !== '1') for (const i of [...p.mask, ...p.hidden]) if (p.thing.shade) dark.add(cell(i)); else if (!r.front[i] || p.hidden.length) other.add(cell(i));
    const look = (d: Uint8Array, c: number): string => {
        const rows: string[] = [], at = ((c / r.cw | 0) * r.w + c % r.cw) * 16;
        for (let y = 0; y < 16; y++) rows.push(Buffer.from(d.subarray((at + y * r.w) * 4, (at + y * r.w + 16) * 4)).toString('latin1'));
        return rows.join('');
    };
    if (dark.size) for (let c = 0; c < r.cw * r.ch; c++) { const k = look(r.bg2.data, c); of.set(k, [...(of.get(k) ?? []), c]); }
    for (const c of [...dark].filter(q => !other.has(q)).sort((a, b) => a - b)) {
        const twin = of.get(look(m.plate, c))?.find(q => q !== c);
        if (twin === undefined) unmatched++; else clean.push(`{ 0x${r.id.toString(16).toUpperCase()}, ${c}, ${twin} },`);
    }
    // Said to be ground: nothing was cut out, so the clean floor is the same graphic in brighter colours.
    const told = new Set<number>(), light = (c: number): number => { let s = 0; const at = ((c / r.cw | 0) * r.w + c % r.cw) * 16; for (let y = 0; y < 16; y++) for (let x = 0; x < 64; x++) s += r.bg2.data[(at + y * r.w) * 4 + x]; return s; };
    for (const t of said) if (t.shade && t.class === 'ground' && t.layers !== '1') for (const [dx, dy] of offsets(r, t)) for (const i of spotsOf(r, t, dx, dy)) told.add(cell(i));
    const common = new Uint32Array(8);
    for (let q = 0; q < r.cw * r.ch; q++) if (!told.has(q)) common[r.tint2[q]]++;
    for (const c of [...told].filter(q => !dark.has(q) && r.key2[q] >= 0).sort((a, b) => a - b)) {
        // The same graphic can also have other colours (moss, lava): the commonest colours of the room's floor count, not the brightest.
        const ways = new Map<number, number[]>(), least = light(c) * 1.05;
        for (let q = 0; q < r.cw * r.ch; q++) if (!told.has(q) && r.key2[q] === r.key2[c] && light(q) > least) { const k = r.tint2[q]; ways.set(k, [...(ways.get(k) ?? []), q]); }
        const twin = [...ways].sort((a, b) => common[b[0]] - common[a[0]])[0]?.[1][0] ?? -1;
        if (twin < 0) unmatched++; else clean.push(`{ 0x${r.id.toString(16).toUpperCase()}, ${c}, ${twin} },`);
    }
}
const number = (n: number): string => String(Math.round(n * 10) / 10);

/** Every lifted wall, ramp and floor on the plane it is said to have, and an upright back where a raised floor ends in the north with
 *  nothing raised behind it: nobody painted that side. */
function planes(id: string, file: ShapeFile): void {
    const room = `0x${id.toUpperCase()}`, raised = file.shapes.filter(s => s.lift && ['wall', 'ramp', 'floor'].includes(s.kind));
    const outline = (s: Shape): Point[] => s.poly ?? (s.at ? corners(s.at) : [...s.foot!, ...[...s.foot!].reverse().map(([x, y]): Point => [x, y - s.height!])]);
    const heights = (s: Shape): number[] => s.kind === 'floor' ? [0, 0, s.h ?? 0, 0, 100, s.h ?? 0]
        : s.kind === 'ramp' ? [...s.a!, ...s.b!] : [0, s.foot![0][1], s.base ?? 0, 0, s.foot![0][1] - 100, (s.base ?? 0) + 100];
    for (const s of raised) {
        const [a, an] = put(outline(s));
        lines.push(`{ ${room}, kPlaneOn, 3, ${a}, ${an}, 0, 0, { ${heights(s).map(number).join(', ')} } },`);
        if (!s.sides || !s.at) continue;
        const v = heights(s), [x, y, w, h] = s.at, high = (row: number): number => v[2] + (v[5] - v[2]) * (row - v[1]) / (v[4] - v[1]);
        for (const side of [x, x + w]) lines.push(`{ ${room}, kSideOn, 3, 0, 0, 0, 0, { ${[side, y, high(y), y + h, high(y + h), s.sides].map(number).join(', ')} } },`);
    }
    const inside = (p: Point[], x: number, y: number): boolean => {
        let within = false;
        for (let i = 0, j = p.length - 1; i < p.length; j = i++) if ((p[i][1] > y) !== (p[j][1] > y) && x < (p[j][0] - p[i][0]) * (y - p[i][1]) / (p[j][1] - p[i][1]) + p[i][0]) within = !within;
        return within;
    };
    const height = (x: number, y: number): number => {
        const s = raised.findLast(q => inside(outline(q), x, y));
        if (!s) return 0;
        const v = heights(s), dx = v[3] - v[0], dy = v[4] - v[1];
        return v[2] + (v[5] - v[2]) * ((x - v[0]) * dx + (y - v[1]) * dy) / (dx * dx + dy * dy);
    };
    for (const s of raised.filter(q => q.kind === 'floor' && q.at && q.h! > 2)) {
        const [x0, y0, w] = s.at!;
        for (let x = x0, from = -1, low = 0; x <= x0 + w; x += 4) {
            // A step in the picture's row is one in height only: what is painted right above lies behind, and its foot is where it stands.
            const above = x < x0 + w ? height(x + 2, y0 - 1.5) : NaN, open = x < x0 + w && y0 > 0 && above < s.h! - 4 && height(x + 2, y0 + 2) > s.h! - 1;
            if (from >= 0 && (!open || above !== low)) { lines.push(`{ ${room}, kBackOn, 3, 0, 0, 0, 0, { ${[from, x, y0, s.h!, s.thick ? s.h! - s.thick : low].map(number).join(', ')}, 0 } },`); from = -1; }
            if (open && from < 0) from = x, low = above;
        }
    }
}

/* What a room gives stays the same while its files and these tools do: kept in out/, by their hash. Points are counted from the room's own first one. */
const CACHE = join(ROOT, 'out/renderer/rooms/.shapes'), tools = createHash('sha256');
for (const f of ['shapes.mts', 'shape.mts', 'room.mts', '../decoder.mts', '../scene.mts']) tools.update(readFileSync(join(import.meta.dirname, f)));
const toolsHash = tools.digest('hex');
type Kept = { points: number[]; lines: string[]; clean: string[]; unmatched: number };
/** `{ room, kind, layers, area, areas, foot, feet, ...`: the two places in the list of points move by `by`; a place nobody uses stays 0. */
const moved = (line: string, by: number): string => line.replace(/^(\{ \w+, \w+, \d+, )(\d+), (\d+), (\d+), (\d+)/, (_, a, area, areas, foot, feet) => `${a}${line.includes('kBackOn') || line.includes('kSideOn') ? area : +area + by}, ${areas}, ${USES_FOOT.test(line) ? +foot + by : foot}, ${feet}`);
const USES_FOOT = /, k(FloorAt|PoolAt|WallOn|RampAlong|BankUp|DomeOver|ConeOver|Empty), /;

for (const id of readdirSync(OUT).filter(d => existsSync(join(OUT, d, 'shape.json'))).sort()) {
    const text = readFileSync(join(OUT, id, 'shape.json'), 'utf8'), things_ = join(OUT, id, 'things.json');
    const key = createHash('sha256').update(toolsHash).update(decoder.rom).update(text).update(existsSync(things_) ? readFileSync(things_) : '').digest('hex'), kept = join(CACHE, `${id}-${key.slice(0, 16)}.json`);
    rooms++;
    if (existsSync(kept)) {
        const k = JSON.parse(readFileSync(kept, 'utf8')) as Kept, by = points.length / 2;
        points.push(...k.points), lines.push(...k.lines.map(l => moved(l, by))), clean.push(...k.clean), unmatched += k.unmatched;
        continue;
    }
    const from = { points: points.length, lines: lines.length, clean: clean.length, unmatched };
    describe(id, JSON.parse(text) as ShapeFile);
    mkdirSync(CACHE, { recursive: true });
    writeFileSync(kept, JSON.stringify({ points: points.slice(from.points), lines: lines.slice(from.lines).map(l => moved(l, -from.points / 2)), clean: clean.slice(from.clean), unmatched: unmatched - from.unmatched } satisfies Kept));
}

function describe(id: string, file: ShapeFile): void {
    for (const s of file.shapes) {
        const area: Point[] = s.poly ?? (s.at ? corners(s.at) : []);
        const line = [...(s.foot ?? [])].sort((a, b) => a[0] - b[0]);
        const v = s.kind === 'floor' || s.kind === 'liquid' || s.kind === 'void' ? [s.h ?? 0]
            : s.kind === 'wall' ? [s.base ?? 0, s.height ?? 0, s.deep ?? 0, s.ridge ?? (s.base ?? 0) + (s.height ?? 0), s.lid ? 1 : 0]
            : s.kind === 'ramp' ? [...s.a!, ...s.b!]
            : s.kind === 'bank' ? [s.height ?? 0] : [...s.peak!, s.base ?? 0, s.top!];
        const [a, an] = put(area), [l, ln] = put(line);
        lines.push(`{ 0x${id.toUpperCase()}, ${KIND[s.kind]}, ${(s.layers === '1' ? 1 : s.layers === '2' ? 2 : 3) + (s.lift ? 8 : 0) + (s.stand ? 32 : 0)}, ${a}, ${an}, ${l}, ${ln}, { ${v.map(number).join(', ')} } },`);
    }
    if (file.planes) planes(id, file);
    if (file.clean) {
        const across = loadRoom(decoder, parseInt(id, 16)).cw;
        for (const { to: [x, y, w, h], from, behind } of file.clean) for (let dy = 0; dy < h; dy += 16) for (let dx = 0; dx < w; dx += 16)
            clean.push(`{ 0x${id.toUpperCase()}, ${((y + dy >> 4) * across + (x + dx >> 4)) + (behind ? 0x8000 : 0)}, ${behind ? (from[1] >> 4) * across + (from[0] >> 4) : (from[1] + dy >> 4) * across + (from[0] + dx >> 4)} },`);
    }
    for (const p of file.panels ?? []) for (const [dx, dy] of [[0, 0], ...(p.repeat ?? [])]) {
        const [a, an] = put((p.poly ?? corners(p.at!)).map(([x, y]) => [x + dx, y + dy])), foot = p.foot ?? 0, base = p.base ?? 0;
        const [from, to] = p.a && p.b ? [p.a, p.b] : [[0, foot, base], [0, foot - 100, base + 100]];
        lines.push(`{ 0x${id.toUpperCase()}, kPanelOn, ${p.layers === '2' ? 2 : p.layers === '12' ? 3 : 1}, ${a}, ${an}, 0, ${p.round ? kColumn + p.round : p.bow ?? 0}, { ${[from[0] + dx, from[1] + dy, from[2], to[0] + dx, to[1] + dy, to[2]].map(number).join(', ')} } },`);
    }
    if (!existsSync(join(OUT, id, 'things.json'))) return;
    const r = loadRoom(decoder, parseInt(id, 16)), things = JSON.parse(readFileSync(join(OUT, id, 'things.json'), 'utf8')) as ThingsFile, m = buildModel(r, things, file);
    shades(r, m, things.things);
    for (const p of m.placed) {
        const t = p.thing;
        if (!p.mask.length || !['card', 'box', 'round', 'hang'].includes(t.form ?? '')) continue;
        const top = p.mask.reduce((low, i) => Math.min(low, i / r.w | 0), r.h);
        /* Leaves on BG2 fill their outline whatever the tiles are (layers 6 in soe_maps3d_tiles.c): what `not` leaves out is cut away here. */
        const outlines = t.layers === '2' && t.class === 'canopy' && t.not && t.at ? without(t.at, t.not).map(corners) : [t.poly ?? corners(t.at!)];
        for (const outline of outlines) {
            const [a, an] = put(outline.map(([x, y]) => [x + p.dx, y + p.dy]));
            lines.push(`{ 0x${id.toUpperCase()}, kThingOn, ${(t.layers === '1' ? 1 : t.layers === '2' ? 2 : 3) + (t.class === 'canopy' ? 4 : t.class === 'sprite' ? 16 : 0)}, ${a}, ${an}, 0, 0, { ${(t.form === 'hang' ? [p.base + (t.up ?? 44), 0, 1] : [p.base, p.foot, Math.max(1, p.foot - top - (t.form === 'box' ? t.deep ?? 0 : 0))]).map(number).join(', ')} } },`);
        }
    }
}
/* The program keeps no more (kMaxPanels in src/soe_maps3d_panel.c), and what is over the limit would lie on the ground without a word. */
const kMaxPanels = 1024, pieces = new Map<string, number>();
for (const l of lines) if (/ k(Panel|Plane|Thing)On,/.test(l)) pieces.set(l.slice(2, 6), (pieces.get(l.slice(2, 6)) ?? 0) + 1);
for (const [room, count] of pieces) if (count > kMaxPanels) throw new Error(`room ${room}: ${count} planes and panels, the program keeps ${kMaxPanels}`);
const rows: string[] = [];
for (let i = 0; i < points.length; i += 24) rows.push(points.slice(i, i + 24).join(', ') + ',');
writeFileSync(TARGET, `/* Generated by tools/renderer/rooms/shapes.mts from ${rooms} rooms (docs/3d/shape-language.md); do not edit. */
static const int16_t kPoints[] = {
${rows.join('\n') || '0,'}
};
/* room, kind, layers, outline (first point, points), foot line (first, points), numbers */
static const Described kDescribed[] = {
${lines.join('\n') || '{ 0 },'}
};
/* room, a cell of BG2 with a painted shadow, a cell with the same floor and none; + 0x8000: ground hidden behind a wall, and what it is */
static const struct { uint8_t room; uint16_t cell, clean; } kClean[] = {
${clean.join('\n') || '{ 0 },'}
};
`);
console.log(`${TARGET}: ${lines.length} shapes, ${points.length / 2} points, ${rooms} rooms; ${clean.length} cells of painted shadow, ${unmatched} without a clean twin`);
