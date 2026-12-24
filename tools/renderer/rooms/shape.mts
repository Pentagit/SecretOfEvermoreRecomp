// The shape language (docs/3d/shape-language.md): a room's structure and its things, written down in picture pixels, turned into
// a clean plate, a sheet of things, and one height per pixel for each. No room is known by its number here.
import { near } from './room.mts';
import type { Pic, Room } from './room.mts';

export type Point = [number, number];
export type Rect = [number, number, number, number];     // x, y, width, height
export interface Area { at?: Rect; poly?: Point[] }
/** `by`: the size of the clean patch at `from`, repeated over `to`. */
export interface Fill { to: Rect; from: Point; by?: Point }
/** What a dot is (docs/3d/classes.md). What nobody names is ground. */
export type Class = 'canopy' | 'ground' | 'fixture' | 'decoration' | 'sprite';
export const CLASSES: Class[] = ['canopy', 'ground', 'fixture', 'decoration', 'sprite'];
export interface Thing extends Area {
    id: string; what: string; class: Class;
    layers: '1' | '2' | '12';
    form?: 'card' | 'box' | 'round' | 'flat' | 'hang' | 'water';   /** none for ground: it stays */
    like?: Rect; moving?: true;  /** only cells with a graphic that occurs in this sample; only cells whose graphics change */
    cut?: 'differ' | 'all';      /** how BG2 dots are chosen: those that differ from the plate, or all inside */
    not?: Rect[];                /** parts of the area that are something else */
    behind?: Point;              /** upper left corner of clean ground to put behind it, and behind every copy */
    foot?: number; base?: number; deep?: number; up?: number;
    repeat?: true | Point[];     /** the same thing elsewhere: found by its tiles, or by offsets */
    glow?: boolean; sure?: number;
    shade?: boolean;             /** a painted shadow: left out in the game where the light throws its own */
}
export interface Shape extends Area {
    id: string; what?: string; kind: 'floor' | 'liquid' | 'wall' | 'ramp' | 'bank' | 'dome' | 'cone' | 'void';
    h?: number; foot?: Point[]; base?: number; height?: number; top?: number; peak?: Point; a?: [number, number, number]; b?: [number, number, number];
    stand?: boolean;             /** a top someone stands on in a scene, where nobody can walk */
    lift?: boolean;              /** a wall, roof or rim painted on BG2: the game lets the ground go on behind and under it */
    sides?: number;              /** a plank that slopes to the south (`planes`): its two upright sides, so high */
    thick?: number;              /** a floor that is a slab in the air (`planes`): its northern side reaches down so far, not to the ground */
    deep?: number; ridge?: number; lid?: boolean;   /** a wall that is the front of a block: how deep, how high at its back, whether its top is unpainted */
    layers?: '1' | '2';          /** only what this layer draws lies so: a passage on BG2 behind a wall on BG1. The tool's model has one height per dot: BG1's */
}
/** rest 'form': what no thing covers belongs to a form of shape.json (a bush, a heap), so its tiles say nothing about ground elsewhere. */
export interface ThingsFile { room: string; things: Thing[]; fills?: Fill[]; rest?: 'form'; notes?: string[] }
/** `bow`: a cushion. `round`: an upright column, so much nearer in its middle than at its sides, whose foot is said.
 *  A piece of the drawing on a plane of its own: an upright card (foot, base) or a slope from `a` to `b` (each x, y, height). */
export interface Panel { id: string; layers?: '1' | '2' | '12'; at?: Rect; poly?: Point[]; repeat?: Point[]; foot?: number; base?: number; a?: [number, number, number]; b?: [number, number, number]; bow?: number; round?: number }
/** planes: every lifted wall, ramp and floor is drawn as a flat piece of its own, and what stands before them as a card. */
export interface ShapeFile { room: string; planes?: boolean; clean?: { to: Rect; from: Point; behind?: boolean }[]; shapes: Shape[]; things?: Thing[]; panels?: Panel[]; notes?: string[] }
export interface Placed { thing: Thing; dx: number; dy: number; mask: number[]; hidden: number[]; foot: number; base: number }   // hidden: its BG2 dots behind another thing on BG1
export interface Model {
    plate: Uint8Array; ground: Float32Array;      /** the room without its things */
    owner: Int32Array; over: Float32Array;        /** per pixel: which placed thing shows here (-1 none), and its height */
    claimed: Int32Array;                          /** per pixel: which shape gave the height, -1 the first guess */
    placed: Placed[]; filled: Uint8Array;         /** 1 filled as told, 2 filled by the tool's own guess */
    kept: Uint8Array;                             /** 1 where an entry of class ground speaks for the dot */
    errors: string[];
}

export function inside(poly: Point[], x: number, y: number): boolean {
    let yes = false;
    for (let i = 0, j = poly.length - 1; i < poly.length; j = i++) {
        const [xi, yi] = poly[i], [xj, yj] = poly[j];
        if ((yi > y) !== (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) yes = !yes;
    }
    return yes;
}

/** Every pixel of an area, moved by (dx, dy), inside the room. */
export function pixels(r: Room, a: Area, dx = 0, dy = 0): number[] {
    const box: Rect = a.at ?? bounds(a.poly ?? []), out: number[] = [];
    for (let y = Math.max(0, Math.floor(box[1] + dy)); y < Math.min(r.h, box[1] + box[3] + dy); y++)
        for (let x = Math.max(0, Math.floor(box[0] + dx)); x < Math.min(r.w, box[0] + box[2] + dx); x++)
            if (!a.poly || inside(a.poly, x + 0.5 - dx, y + 0.5 - dy)) out.push(y * r.w + x);
    return out;
}

export function bounds(p: Point[]): Rect {
    const xs = p.map(q => q[0]), ys = p.map(q => q[1]), x = Math.min(...xs), y = Math.min(...ys);
    return p.length ? [x, y, Math.max(...xs) - x, Math.max(...ys) - y] : [0, 0, 0, 0];
}

/** The tiles a thing is drawn with, to find it again: [cell x, cell y, graphic and flips], from its first cell. */
export function tilesOf(r: Room, t: Thing): { x: number; y: number; layer: 1 | 2; cells: [number, number, number][] } {
    const layer = t.layers === '2' ? 2 : 1, key = layer === 1 ? r.key1 : r.key2, hit = new Set<number>();
    for (const i of spotsOf(r, t, 0, 0)) if (layer === 2 || r.front[i]) hit.add((i / r.w >> 4) * r.cw + (i % r.w >> 4));
    const all = [...hit].filter(c => key[c] >= 0).sort((a, b) => a - b), x = Math.min(...all.map(c => c % r.cw)), y = all.length ? all[0] / r.cw | 0 : 0;
    return { x, y, layer, cells: all.map(c => [c % r.cw - x, (c / r.cw | 0) - y, key[c]]) };
}

export function findTiles(r: Room, layer: 1 | 2, cells: [number, number, number][]): Point[] {
    const key = layer === 1 ? r.key1 : r.key2, out: Point[] = [];
    if (!cells.length) return out;
    const wide = Math.max(...cells.map(c => c[0]));
    for (let y = 0; y < r.ch; y++) for (let x = Math.max(0, -Math.min(...cells.map(c => c[0]))); x + wide < r.cw; x++)
        if (cells.every(([cx, cy, k]) => y + cy < r.ch && key[(y + cy) * r.cw + x + cx] === k)) out.push([x, y]);
    return out;
}

export function offsets(r: Room, t: Thing): Point[] {
    if (Array.isArray(t.repeat)) return [[0, 0], ...t.repeat];
    if (!t.repeat) return [[0, 0]];
    const { x, y, layer, cells } = tilesOf(r, t);
    return [[0, 0], ...findTiles(r, layer, cells).filter(p => p[0] !== x || p[1] !== y).map(([px, py]) => [(px - x) * 16, (py - y) * 16] as Point)];
}

const same = (p: Uint8Array, a: number, q: Uint8Array, b: number): boolean =>
    Math.abs(p[a * 4] - q[b * 4]) + Math.abs(p[a * 4 + 1] - q[b * 4 + 1]) + Math.abs(p[a * 4 + 2] - q[b * 4 + 2]) <= 24;

function copyDot(to: Uint8Array, i: number, from: Uint8Array, k: number): void { for (let c = 0; c < 4; c++) to[i * 4 + c] = from[k * 4 + c]; }

const FORMS = ['card', 'box', 'round', 'flat', 'hang', 'water'];

export function buildModel(r: Room, things: ThingsFile | null, shape: ShapeFile | null): Model {
    const n = r.w * r.h, errors: string[] = [];
    const own = new Set((shape?.things ?? []).map(t => t.id));    // the modeller's word replaces the separator's
    const said = [...(things?.things ?? []).filter(t => !own.has(t.id)), ...(shape?.things ?? [])], kept = new Uint8Array(n);
    for (const t of said) {
        if (!CLASSES.includes(t.class)) errors.push(`thing ${t.id}: class "${t.class}" is none of ${CLASSES.join(', ')}`);
        if (!['1', '2', '12'].includes(t.layers)) errors.push(`thing ${t.id}: layers "${t.layers}" is not "1", "2" or "12"`);
        if (t.class !== 'ground' && !FORMS.includes(t.form ?? '')) errors.push(`thing ${t.id}: form "${t.form}" is none of ${FORMS.join(', ')}`);
    }
    for (const t of said) if (t.class === 'ground') for (const [dx, dy] of offsets(r, t)) for (const i of spotsOf(r, t, dx, dy)) kept[i] = 1;
    const list = said.filter(t => t.class !== 'ground');
    const plate = Uint8Array.from(r.picture.data), filled = new Uint8Array(n), owner = new Int32Array(n).fill(-1);
    const area = new Uint8Array(n);                               // what any thing may take: never a source for filling
    const all = list.flatMap(t => offsets(r, t).map(([dx, dy]) => ({ thing: t, dx, dy, mask: [] as number[], hidden: [] as number[], foot: 0, base: 0, spots: spotsOf(r, t, dx, dy) })));
    for (const p of all) for (const i of p.spots) if (p.thing.layers !== '1' || r.front[i]) area[i] = 1;

    // 1. The plate: BG2 where BG1 is carried away ...
    for (const p of all) if (p.thing.layers !== '2') for (const i of p.spots) if (r.front[i]) copyDot(plate, i, r.under.data, i);
    // ... then the fills one was told, in order; a source is read from the plate as it is by then.
    for (const f of [...(things?.fills ?? [])]) for (let y = 0; y < f.to[3]; y++) for (let x = 0; x < f.to[2]; x++) {
        const tx = f.to[0] + x, ty = f.to[1] + y, sx = f.from[0] + (f.by ? x % f.by[0] : x), sy = f.from[1] + (f.by ? y % f.by[1] : y);
        if (tx < 0 || ty < 0 || sx < 0 || sy < 0 || tx >= r.w || sx >= r.w || ty >= r.h || sy >= r.h) { errors.push(`fill to ${f.to}: leaves the room`); y = 1e9; break; }
        copyDot(plate, ty * r.w + tx, plate, sy * r.w + sx);
        filled[ty * r.w + tx] = 1;
    }
    // ... and the clean ground named with a thing.
    for (const p of all) if (p.thing.behind) {
        const [bx, by] = p.thing.at ?? bounds(p.thing.poly ?? []);
        for (const i of p.spots) {
            if (filled[i] || (p.thing.layers === '1' && !r.front[i])) continue;
            const sx = i % r.w - p.dx - bx + p.thing.behind[0], sy = (i / r.w | 0) - p.dy - by + p.thing.behind[1];
            if (sx < 0 || sy < 0 || sx >= r.w || sy >= r.h) continue;
            copyDot(plate, i, plate, sy * r.w + sx); filled[i] = 1;
        }
    }
    // ... then a guess for what is still a hole.
    for (const p of all) for (const i of p.spots) {
        const taken = p.thing.layers === '2' ? 1 : p.thing.layers === '12' ? 1 : r.front[i];
        const hole = r.bg2.data[i * 4 + 3] === 0 || (p.thing.layers !== '1' && !r.front[i]);
        if (p.thing.form === 'water' || !taken || filled[i] || !hole) continue;
        const from = guess(r, area, i);
        if (from >= 0) { copyDot(plate, i, r.picture.data, from); filled[i] = 2; }
    }
    // 2. The things: BG1's dots, and BG2's that are not the plate's.
    all.forEach((p, k) => {
        const takes = new Set<number>();
        for (const i of p.spots) {
            const one = p.thing.layers !== '2' && r.front[i];
            const two = p.thing.layers !== '1' && !r.front[i] && (p.thing.cut === 'all' || p.thing.form === 'water' || !same(r.picture.data, i, plate, i));
            if (one || two) takes.add(i);
        }
        // Dots inside the outline that happen to have the floor's colour belong to it too.
        if (p.thing.layers !== '1' && p.thing.form !== 'flat') for (const i of enclosed(r, p.spots, takes)) takes.add(i);
        for (const i of takes) {
            { if (owner[i] >= 0) all[owner[i]].mask = all[owner[i]].mask.filter(q => q !== i); owner[i] = k; p.mask.push(i); }
        }
    });
    // What BG2 holds of a thing behind another one on BG1: known where clean ground was named to compare with.
    all.forEach((p, k) => {
        if (p.thing.layers === '1') return;
        const whole = p.thing.cut === 'all' || p.thing.form === 'water';
        for (const i of p.spots) if (r.front[i] && owner[i] >= 0 && owner[i] !== k && r.bg2.data[i * 4 + 3] && (whole || (filled[i] === 1 && !same(r.under.data, i, plate, i)))) p.hidden.push(i);
    });
    for (const p of all) if (!p.mask.length) errors.push(`thing ${p.thing.id} at offset ${p.dx},${p.dy}: no dots`);
    // 3. Heights.
    const ground = Float32Array.from(r.level), claimed = new Int32Array(n).fill(-1);
    (shape?.shapes ?? []).forEach((s, k) => { try { lay(r, s, k, ground, claimed); } catch (e) { errors.push(`shape ${s.id}: ${(e as Error).message}`); } });
    const over = new Float32Array(n);
    for (const p of all) if (p.mask.length) raise(r, p, ground, over);
    // Water lies on its bed, which nobody painted: the same picture, dark, a little lower. After the heights of things are known.
    for (const p of all) if (p.thing.form === 'water') for (const i of [...p.mask, ...p.hidden]) {
        ground[i] -= p.thing.deep ?? 16;
        if (filled[i] !== 1) for (let c = 0; c < 3; c++) plate[i * 4 + c] = (r.front[i] && p.thing.layers === '2' ? r.under : r.picture).data[i * 4 + c] * 0.35;
    }
    return { plate, ground, owner, over, claimed, kept, placed: all.map(({ thing, dx, dy, mask, hidden, foot, base }) => ({ thing, dx, dy, mask, hidden, foot, base })), filled, errors };
}

const cellAt = (r: Room, i: number): number => (i / r.w >> 4) * r.cw + (i % r.w >> 4);

/** Small patches (up to 30 dots) shut in by a thing's own dots. */
function enclosed(r: Room, spots: number[], takes: Set<number>): number[] {
    const area = new Set(spots), seen = new Set<number>(), out: number[] = [];
    for (const s of spots) {
        if (takes.has(s) || seen.has(s)) continue;
        const patch = [s]; seen.add(s);
        let open = false;
        for (let n = 0; n < patch.length; n++) for (const k of near(patch[n], r.w, r.h)) {
            if (takes.has(k) || seen.has(k)) continue;
            if (!area.has(k)) { open = true; continue; }
            seen.add(k); patch.push(k);
        }
        if (!open && patch.length <= 30) out.push(...patch);
    }
    return out;
}

export function spotsOf(r: Room, t: Thing, dx: number, dy: number): number[] {
    let spots = pixels(r, t, dx, dy);
    if (t.moving) spots = spots.filter(i => r.animated[cellAt(r, i)]);
    if (t.like) {
        const of = (i: number): number => (t.layers === '1' || (t.layers === '12' && r.front[i]) ? r.key1 : r.key2)[cellAt(r, i)] >> 2;   // flips do not matter
        const sample = new Set(pixels(r, { at: t.like }).filter(i => t.layers !== '1' || r.front[i]).map(of));
        spots = spots.filter(i => sample.has(of(i)));
    }
    return t.not ? spots.filter(i => { const x = i % r.w - dx, y = (i / r.w | 0) - dy; return !t.not!.some(q => x >= q[0] && y >= q[1] && x < q[0] + q[2] && y < q[1] + q[3]); }) : spots;
}

/** The nearest dot a whole number of tiles away that no thing covers and that is as walkable: along the row, then the column. */
function guess(r: Room, area: Uint8Array, i: number): number {
    const x = i % r.w, y = i / r.w | 0;
    const good = (k: number): boolean => !area[k] && r.bg2.data[k * 4 + 3] > 0 && !r.front[k];
    for (const strict of [true, false]) for (let d = 1; d <= 8; d++)
        for (const [dx, dy] of [[d, 0], [-d, 0], [0, d], [0, -d]]) {
            const nx = x + dx * 16, ny = y + dy * 16, k = ny * r.w + nx;
            if (nx >= 0 && ny >= 0 && nx < r.w && ny < r.h && good(k) && (!strict || r.open[k] === r.open[i])) return k;
        }
    return -1;
}

const need = <T,>(v: T | undefined, name: string): T => { if (v === undefined) throw new Error(`needs "${name}"`); return v; };

function lay(r: Room, s: Shape, k: number, ground: Float32Array, claimed: Int32Array): void {
    const set = (i: number, h: number): void => { if (s.layers && (s.layers === '1') !== (r.front[i] > 0)) return; ground[i] = h; claimed[i] = k; };
    if (s.kind === 'wall') {
        const foot = need(s.foot, 'foot'), height = need(s.height, 'height'), base = s.base ?? 0, clip = s.poly || s.at ? new Set(pixels(r, s)) : null;
        for (let n = 0; n + 1 < foot.length; n++) {
            const [a, b] = foot[n][0] <= foot[n + 1][0] ? [foot[n], foot[n + 1]] : [foot[n + 1], foot[n]];
            for (let x = Math.max(0, Math.round(a[0])); x < Math.min(r.w, Math.round(b[0])); x++) {
                const fy = a[1] + (b[1] - a[1]) * (x + 0.5 - a[0]) / (b[0] - a[0]);
                for (let y = Math.max(0, Math.round(fy - height)); y < Math.min(r.h, Math.round(fy)); y++)
                    if (!clip || clip.has(y * r.w + x)) set(y * r.w + x, base + fy - y);
            }
        }
        return;
    }
    if (!s.at && !s.poly) throw new Error('needs "poly" or "at"');
    const spots = pixels(r, s);
    if (!spots.length) throw new Error('covers nothing');
    switch (s.kind) {
        case 'floor': case 'liquid': { const h = need(s.h, 'h'); for (const i of spots) set(i, h); break; }
        case 'void': for (const i of spots) set(i, s.h ?? 0); break;
        case 'ramp': {
            const a = need(s.a, 'a'), b = need(s.b, 'b'), dx = b[0] - a[0], dy = b[1] - a[1], len = dx * dx + dy * dy;
            if (!len) throw new Error('"a" and "b" are the same place');
            for (const i of spots) { const t = Math.max(0, Math.min(1, ((i % r.w + 0.5 - a[0]) * dx + ((i / r.w | 0) + 0.5 - a[1]) * dy) / len)); set(i, a[2] + (b[2] - a[2]) * t); }
            break;
        }
        case 'bank': { const height = need(s.height, 'height'); for (const i of spots) set(i, (s.base ?? r.level[i]) + Math.min(r.rise[i], height)); break; }
        case 'dome': case 'cone': {
            const poly = s.poly ?? corners(s.at!), peak = need(s.peak, 'peak'), top = need(s.top, 'top'), base = s.base ?? 0;
            for (const i of spots) { const t = share(poly, peak, i % r.w + 0.5, (i / r.w | 0) + 0.5); set(i, base + (top - base) * (s.kind === 'cone' ? 1 - t : Math.sqrt(1 - t * t))); }
            break;
        }
        default: throw new Error(`no such kind "${s.kind}"`);
    }
}

const corners = ([x, y, w, h]: Rect): Point[] => [[x, y], [x + w, y], [x + w, y + h], [x, y + h]];

/** 0 at the peak, 1 at the outline, along the line from the peak through the dot. */
function share(poly: Point[], [px, py]: Point, x: number, y: number): number {
    const dx = x - px, dy = y - py;
    let best = Infinity;
    for (let i = 0, j = poly.length - 1; i < poly.length; j = i++) {
        const ex = poly[j][0] - poly[i][0], ey = poly[j][1] - poly[i][1], det = ex * dy - ey * dx;
        if (Math.abs(det) < 1e-9) continue;
        const wx = poly[i][0] - px, wy = poly[i][1] - py, t = (ex * wy - ey * wx) / det, u = (dx * wy - dy * wx) / det;
        if (t > 0 && u >= 0 && u <= 1) best = Math.min(best, t);
    }
    return best === Infinity ? 0 : Math.min(1, 1 / best);
}

function raise(r: Room, p: Placed, ground: Float32Array, over: Float32Array): void {
    const t = p.thing, low = p.mask.reduce((m, i) => Math.max(m, i / r.w | 0), 0) + 1;
    const x0 = p.mask.reduce((m, i) => Math.min(m, i % r.w), r.w), x1 = p.mask.reduce((m, i) => Math.max(m, i % r.w), 0) + 1, y0 = p.mask.reduce((m, i) => Math.min(m, i / r.w | 0), r.h);
    p.foot = t.foot === undefined ? low : t.foot + p.dy;
    const at = Math.max(0, Math.min(r.h - 1, p.foot - 1)) * r.w + Math.max(0, Math.min(r.w - 1, (x0 + x1) >> 1));
    p.base = t.base ?? ground[at];
    const mid = (x0 + x1) / 2, half = (x1 - x0) / 2;
    for (const i of p.mask) {
        const x = i % r.w + 0.5, y = i / r.w | 0, stands = p.base + Math.max(0, p.foot - y - 0.5);
        if (t.form === 'flat') over[i] = ground[i] + 0.5;
        else if (t.form === 'water') over[i] = t.base ?? ground[i];
        else if (t.form === 'hang') over[i] = (t.base ?? ground[i]) + (t.up ?? 44);
        else if (t.form === 'box') over[i] = Math.min(stands, p.base + Math.max(1, p.foot - y0 - (t.deep ?? 0)));
        else if (t.form === 'round') { const e = Math.min(1, Math.abs(x - mid) / half); over[i] = stands + Math.min(half, 24) * 0.7 * (Math.sqrt(1 - e * e) - 1); }
        else over[i] = stands;
    }
}

/** What a machine can say against a model. Counts in dots; places as [x, y] of the worst cell. */
export function lint(r: Room, m: Model, shape: ShapeFile | null): { faults: string[]; facts: string[] } {
    const faults = [...m.errors], facts: string[] = [], tally = new Map<string, Map<number, number>>();
    const note = (what: string, i: number): void => {
        const cells = tally.get(what) ?? new Map<number, number>(), c = (i / r.w >> 4) * r.cw + (i % r.w >> 4);
        cells.set(c, (cells.get(c) ?? 0) + 1); tally.set(what, cells);
    };
    const kinds = shape?.shapes.map(s => s.kind) ?? [];
    const kind = (i: number): string => m.claimed[i] < 0 ? 'guess' : kinds[m.claimed[i]];
    let unclaimed = 0;
    for (let i = 0; i < r.w * r.h; i++) {
        const x = i % r.w, stairs = r.stairs[(i / r.w >> 4) * r.cw + (x >> 4)];
        if (m.claimed[i] < 0) unclaimed++;
        if (kind(i) === 'void' && r.open[i] && !(r.picture.data[i * 4] + r.picture.data[i * 4 + 1] + r.picture.data[i * 4 + 2] < 60)) note('void where one can stand and something is drawn', i);
        if (r.open[i] && (kind(i) === 'wall')) note('wall where one can stand', i);
        if (shape) for (const k of [i + 1, i + r.w]) {   // the first guess is not judged
            if (k >= r.w * r.h || (k === i + 1 && x + 1 === r.w) || kind(i) === 'void' || kind(k) === 'void') continue;
            const d = m.ground[i] - m.ground[k], gate = stairs || r.stairs[(k / r.w >> 4) * r.cw + (k % r.w >> 4)];
            if (r.open[i] && r.open[k] && Math.abs(d) > 3 && !(gate && k === i + 1)) note('a jump in height where one can walk', i);
            else if (k === i + r.w && d > 6) note('a ledge with no wall drawn below it (the upper surface hangs over the lower)', i);
        }
    }
    for (const [what, cells] of tally) {
        const total = [...cells.values()].reduce((a, b) => a + b, 0);
        if (total < 12) continue;
        const worst = [...cells].sort((a, b) => b[1] - a[1]).slice(0, 5).map(([c]) => `${c % r.cw * 16},${(c / r.cw | 0) * 16}`).join('  ');
        faults.push(`${what}: ${total} dots, ${cells.size} cells, worst at ${worst}`);
    }
    // Every BG1 dot over a painted BG2 was put there on purpose. If it is ground, someone has to say so.
    const silent = new Map<number, number>();
    for (let i = 0; i < r.w * r.h; i++) if (r.front[i] && r.bg2.data[i * 4 + 3] && m.owner[i] < 0 && !m.kept[i]) silent.set(cellAt(r, i), (silent.get(cellAt(r, i)) ?? 0) + 1);
    const some = [...silent].filter(([, n]) => n >= 24).sort((a, b) => b[1] - a[1]);
    if (some.length) faults.push(`BG1 dots no entry speaks for (name them, as class ground if they are): ${some.length} cells, first at ${some.slice(0, 12).map(([c]) => `${c % r.cw * 16},${(c / r.cw | 0) * 16}`).join('  ')}`);
    const changed = new Map<number, number>();
    for (let i = 0; i < r.w * r.h; i++) if (m.owner[i] < 0 && !same(m.plate, i, r.picture.data, i)) changed.set(cellAt(r, i), (changed.get(cellAt(r, i)) ?? 0) + 1);
    const lost = [...changed].filter(([, n]) => n >= 8).sort((a, b) => b[1] - a[1]);
    if (lost.length) faults.push(`the ground is not the picture's where no thing covers it (a fill reaches too far, or a BG2 thing has no clean ground: give it "behind" or a fill): ${lost.length} cells, first at ${lost.slice(0, 12).map(([c]) => `${c % r.cw * 16},${(c / r.cw | 0) * 16}`).join('  ')}`);
    const share = CLASSES.map(c => `${c} ${(100 * (c === 'ground' ? m.owner.reduce((s, o) => s + (o < 0 ? 1 : 0), 0) : m.placed.filter(p => p.thing.class === c).reduce((s, p) => s + p.mask.length, 0)) / r.w / r.h).toFixed(1)} %`);
    facts.push(`the picture by class: ${share.join(', ')}`);
    const guessed = m.filled.reduce((s, f) => s + (f === 2 ? 1 : 0), 0);
    facts.push(`heights from the first guess, not from a shape: ${(100 * unclaimed / r.w / r.h).toFixed(1)} %`, `plate dots the tool filled by its own guess: ${guessed}`);
    facts.push(...m.placed.filter(p => p.mask.length).slice(0, 80).map(p => `${p.thing.id}${p.dx || p.dy ? ` +${p.dx},${p.dy}` : ''}: ${p.thing.class}, ${p.thing.form}, ${p.mask.length} dots, foot ${p.foot}, base ${p.base.toFixed(0)}`));
    return { faults, facts };
}

/** BG1's connected dots that do not reach the map's edge: where to look for things. */
export function candidates(r: Room): { x: number; y: number; w: number; h: number; dots: number; blocked: boolean; moves: boolean; key: string }[] {
    const seen = new Uint8Array(r.w * r.h), out = [];
    for (let s = 0; s < r.w * r.h; s++) {
        if (!r.front[s] || seen[s]) continue;
        const all = [s]; seen[s] = 1;
        let x0 = r.w, y0 = r.h, x1 = 0, y1 = 0, shut = 0, moves = 0;
        const cells = new Set<number>();
        for (let n = 0; n < all.length; n++) {
            const i = all[n], x = i % r.w, y = i / r.w | 0, c = (y >> 4) * r.cw + (x >> 4);
            x0 = Math.min(x0, x); x1 = Math.max(x1, x); y0 = Math.min(y0, y); y1 = Math.max(y1, y);
            shut += r.open[i] ? 0 : 1; moves |= r.animated[c] & 1; cells.add(c);
            for (const k of near(i, r.w, r.h)) if (r.front[k] && !seen[k]) { seen[k] = 1; all.push(k); }
        }
        if (all.length < 24 || x0 === 0 || y0 === 0 || x1 === r.w - 1 || y1 === r.h - 1) continue;
        const first = Math.min(...cells);
        out.push({ x: x0, y: y0, w: x1 - x0 + 1, h: y1 - y0 + 1, dots: all.length, blocked: shut * 8 > all.length, moves: !!moves, key: [...cells].sort((a, b) => a - b).map(c => `${c - first}:${r.key1[c]}`).join() });
    }
    return out;
}
