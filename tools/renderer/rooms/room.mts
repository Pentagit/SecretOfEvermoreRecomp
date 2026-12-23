// A room as the shape tools see it (docs/3d/pipeline.md): the finished picture, its two layers, where one can stand, where the
// stairs are, and first heights worked out from both. Coordinates are picture pixels everywhere.
import type { Decoder } from '../decoder.mts';
import { graphicOf } from '../scene.mts';

export interface Pic { width: number; height: number; data: Uint8Array }
export interface Room {
    id: number; w: number; h: number; cw: number; ch: number;
    picture: Pic;               /** both layers, as the game shows them */
    under: Pic;                 /** BG2 alone, colour math kept */
    bg1: Pic; bg2: Pic;
    front: Uint8Array;          /** per pixel: BG1 is what one sees */
    open: Uint8Array;           /** per pixel: the Boy can stand here */
    stairs: Uint8Array;         /** per cell: 0 none, 1 rises to the right, 2 to the left, 3 up the screen */
    animated: Uint8Array;       /** per cell: bit 0 BG1, bit 1 BG2 has graphics that change */
    tint2: Uint8Array;          /** per cell: BG2's palette */
    key1: Int32Array; key2: Int32Array;  /** per cell: graphic and flips, comparable between rooms; -1 empty */
    level: Float32Array;        /** per pixel: first guess of the floor's height, from the stairs */
    rise: Float32Array;         /** per pixel: the way to the nearest walkable pixel */
    liquid: Uint8Array;         /** per cell: a large patch that moves */
}

export const hex = (id: number): string => id.toString(16).padStart(2, '0');

export function loadRoom({ maps, rom }: Decoder, id: number): Room {
    const room = maps.applyObjectStates(rom, maps.decodeRoom(rom, id), {});
    const cw: number = room.header.widthTiles, ch: number = room.header.heightTiles, w = cw * 16, h = ch * 16;
    const bg1: Pic = maps.renderVramLayer(rom, room, room.layer1VramWords), bg2: Pic = maps.renderVramLayer(rom, room, room.layer2VramWords);
    const picture: Pic = maps.compositeLayers(room, bg1, bg2);
    const under: Pic = maps.compositeLayers(room, { ...bg1, data: new Uint8Array(bg1.data.length) }, bg2);
    const front = new Uint8Array(w * h), open = new Uint8Array(w * h);
    const stairs = new Uint8Array(cw * ch), animated = new Uint8Array(cw * ch);
    const key1 = new Int32Array(cw * ch).fill(-1), key2 = new Int32Array(cw * ch).fill(-1);
    const tint2 = new Uint8Array(cw * ch);
    const still = room.tilePalette.length;
    const moves = (word: number): boolean => { const c = word & 0x3ff; return (c >> 5) * 8 + ((c & 31) >> 1) >= still; };
    for (let cy = 0; cy < ch; cy++) for (let cx = 0; cx < cw; cx++) {
        const cell = cy * cw + cx, one = room.layer1VramWords[cy][cx], two = room.layer2VramWords[cy][cx], col = room.collisionWords[cy][cx];
        const solid = maps.geometryMask(maps.passability(col, maps.tilePlane(col)));
        const terrainFirst = !(one & 0x2000) && (two & 0x2000);
        let any1 = false, any2 = false;
        for (let y = 0; y < 16; y++) for (let x = 0; x < 16; x++) {
            const i = (cy * 16 + y) * w + cx * 16 + x, a = bg1.data[i * 4 + 3] > 0, b = bg2.data[i * 4 + 3] > 0;
            any1 ||= a; any2 ||= b;
            front[i] = a && !(b && terrainFirst) ? 1 : 0;
            open[i] = solid[y * 16 + x] ? 0 : 1;
        }
        tint2[cell] = two >> 10 & 7;
        stairs[cell] = maps.stairsNibble(col);
        if (any1) key1[cell] = graphicOf(room, one) << 2 | one >> 14 & 3;
        if (any2) key2[cell] = graphicOf(room, two) << 2 | two >> 14 & 3;
        animated[cell] = +(any1 && moves(one)) | +(any2 && moves(two)) << 1;
    }
    const base = { id, w, h, cw, ch, picture, under, bg1, bg2, front, open, stairs, animated, tint2, key1, key2 };
    const liquid = findLiquid(animated, cw, ch);
    return { ...base, liquid, ...firstHeights({ ...base, liquid }) };
}

function findLiquid(animated: Uint8Array, cw: number, ch: number): Uint8Array {
    const out = new Uint8Array(cw * ch), seen = new Uint8Array(cw * ch);
    for (let s = 0; s < cw * ch; s++) {
        if (!animated[s] || seen[s]) continue;
        const all = [s]; seen[s] = 1;
        for (let n = 0; n < all.length; n++) for (const k of near(all[n], cw, ch)) if (animated[k] && !seen[k]) { seen[k] = 1; all.push(k); }
        if (all.length >= 9) for (const c of all) out[c] = 1;
    }
    return out;
}

export function near(i: number, w: number, h: number): number[] {
    const x = i % w, out: number[] = [];
    if (x + 1 < w) out.push(i + 1);
    if (x) out.push(i - 1);
    if (i + w < w * h) out.push(i + w);
    if (i >= w) out.push(i - w);
    return out;
}

/** The same rule as the mod's (src/soe_maps3d_class.c): floors are level, stairs climb; blocked ground takes the nearest level. */
function firstHeights(r: Omit<Room, 'level' | 'rise'>): { level: Float32Array; rise: Float32Array } {
    const gw = r.cw * 4, gh = r.ch * 4, n = gw * gh;
    const walk = new Uint8Array(n), node = new Float32Array(n), far = new Float32Array(n).fill(1e6), seen = new Uint8Array(n);
    const cellOf = (i: number): number => (i / gw >> 2) * r.cw + (i % gw >> 2);
    for (let i = 0; i < n; i++) walk[i] = r.liquid[cellOf(i)] || r.open[((i / gw | 0) * 4 + 2) * r.w + (i % gw) * 4 + 2] ? 1 : 0;
    const kind = (i: number): number => r.stairs[cellOf(i)];
    const climb = (k: number, dx: number, dy: number): number => k === 3 ? -dy * 2 : k === 1 ? dx * 4 : k === 2 ? -dx * 4 : 0;
    if (r.stairs.some(Boolean)) for (let s = 0; s < n; s++) {
        if (!walk[s] || seen[s] || kind(s)) continue;
        const floor = [s], steps: number[] = []; seen[s] = 1;
        let step = 0;
        while (floor.length || step < steps.length) {
            const i = floor.length ? floor.pop()! : steps[step++], here = kind(i);
            for (const k of near(i, gw, gh)) {
                if (seen[k] || !walk[k]) continue;
                const there = kind(k), dy = Math.abs(k - i) === gw ? Math.sign(k - i) : 0, dx = dy ? 0 : k - i;
                if ((here === 3 || there === 3) && here !== there && dx) continue;
                seen[k] = 1;
                node[k] = Math.max(-160, Math.min(160, node[i] + climb(here || there, dx, dy)));
                (there ? steps : floor).push(k);
            }
        }
    }
    let low = 0;
    for (let i = 0; i < n; i++) if (walk[i]) { low = Math.min(low, node[i]); far[i] = 0; }
    for (let i = 0; i < n; i++) node[i] = walk[i] ? node[i] - low : 0;
    const pass = (from: number, to: number, by: number, ways: [number, number, number][]): void => {
        for (let i = from; i !== to; i += by) for (const [dx, dy, d] of ways) {
            const x = i % gw + dx, y = (i / gw | 0) + dy, k = y * gw + x;
            if (x < 0 || y < 0 || x >= gw || y >= gh || far[k] + d >= far[i]) continue;
            far[i] = far[k] + d; node[i] = node[k];
        }
    };
    const b = 16 / 3;
    pass(0, n, 1, [[-1, 0, 4], [0, -1, 4], [-1, -1, b], [1, -1, b]]);
    pass(n - 1, -1, -1, [[1, 0, 4], [0, 1, 4], [1, 1, b], [-1, 1, b]]);
    const level = new Float32Array(r.w * r.h), rise = new Float32Array(r.w * r.h);
    for (let y = 0; y < r.h; y++) for (let x = 0; x < r.w; x++) { const i = (y >> 2) * gw + (x >> 2); level[y * r.w + x] = node[i]; rise[y * r.w + x] = Math.min(far[i], 4096); }
    return { level, rise };
}
