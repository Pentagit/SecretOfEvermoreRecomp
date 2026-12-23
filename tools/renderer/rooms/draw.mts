// Pictures for the people and agents who look at a room (docs/3d/pipeline.md): panels with a pixel ruler, a height map with
// numbers, and the model from the player's place and from both sides.
import type { Model } from './shape.mts';
import type { Pic, Room } from './room.mts';

export type Rgb = [number, number, number];
export const canvas = (width: number, height: number, c: Rgb = [24, 24, 30]): Pic => {
    const data = new Uint8Array(width * height * 4);
    for (let i = 0; i < data.length; i += 4) { data[i] = c[0]; data[i + 1] = c[1]; data[i + 2] = c[2]; data[i + 3] = 255; }
    return { width, height, data };
};
export const dot = (p: Pic, x: number, y: number, c: Rgb, k = 1): void => {
    if (x < 0 || y < 0 || x >= p.width || y >= p.height) return;
    const o = (y * p.width + x) * 4;
    for (let n = 0; n < 3; n++) p.data[o + n] = p.data[o + n] * (1 - k) + c[n] * k;
};
export const box = (p: Pic, x: number, y: number, w: number, h: number, c: Rgb, k = 1): void => { for (let j = y; j < y + h; j++) for (let i = x; i < x + w; i++) dot(p, i, j, c, k); };
export const frame = (p: Pic, x: number, y: number, w: number, h: number, c: Rgb): void => { box(p, x, y, w, 1, c); box(p, x, y + h - 1, w, 1, c); box(p, x, y, 1, h, c); box(p, x + w - 1, y, 1, h, c); };

// Our own 4x6 figures: enough for coordinates, ids and headings.
const GLYPHS: Record<string, string> = Object.fromEntries(('0:699996 1:262227 2:e12c8f 3:e16119 4:99f111 5:f8e11e 6:68e996 7:f12444 8:696996 9:699716 A:699f99 B:e9e99e C:788887 D:e9999e E:f8e88f F:f8e888 ' +
    'G:78b997 H:99f999 I:722227 J:311196 K:9acca9 L:88888f M:9ff999 N:9dfb99 O:699996 P:e99e88 Q:6999a5 R:e99ea9 S:78611e T:f22222 U:999996 V:999966 W:999ff9 X:996699 Y:996222 Z:f1248f ' +
    '-:006000 +:027200 ::020020 .:000004 ,:000024 /:112448 (:244442 ):422224 =:0f0f00').split(' ').map(s => [s[0], s.slice(2)]));
export function text(p: Pic, x: number, y: number, s: string, c: Rgb = [255, 255, 255], zoom = 2): void {
    box(p, x - 1, y - 1, s.length * 5 * zoom + 1, 6 * zoom + 2, [0, 0, 0], 0.75);
    [...s.toUpperCase()].forEach((ch, n) => [...(GLYPHS[ch] ?? '000000')].forEach((row, j) => { for (let i = 0; i < 4; i++) if (parseInt(row, 16) >> (3 - i) & 1) box(p, x + (n * 5 + i) * zoom, y + j * zoom, zoom, zoom, c); }));
}

export interface Section { name: string; x: number; y: number; w: number; h: number }
/** Cut a room into parts of at most `cols` x `rows` cells. */
export function sections(r: Room, cols = 40, rows = 30): Section[] {
    const nx = Math.ceil(r.cw / cols), ny = Math.ceil(r.ch / rows), out: Section[] = [];
    for (let j = 0; j < ny; j++) for (let i = 0; i < nx; i++) {
        const x = Math.floor(r.cw * i / nx), y = Math.floor(r.ch * j / ny);
        out.push({ name: `${'abcdefgh'[i]}${j + 1}`, x: x * 16, y: y * 16, w: (Math.floor(r.cw * (i + 1) / nx) - x) * 16, h: (Math.floor(r.ch * (j + 1) / ny) - y) * 16 });
    }
    // A part in which nothing is drawn needs no look.
    return out.filter(s => { let n = 0; for (let y = s.y; y < s.y + s.h; y += 4) for (let x = s.x; x < s.x + s.w; x += 4) { const o = (y * r.w + x) * 4; n += r.picture.data[o] + r.picture.data[o + 1] + r.picture.data[o + 2] > 60 ? 1 : 0; } return n > 20; });
}

const MARGIN = 26;
/** One picture of a section with a ruler every 64 pixels and faint lines every 16. */
export function panel(r: Room, s: Section, zoom: number, title: string, at: (i: number) => Rgb | null, grid = true, gain = 1): Pic {
    const p = canvas(s.w * zoom + MARGIN, s.h * zoom + MARGIN);
    const even: Rgb = [150, 0, 150], odd: Rgb = [190, 0, 190], d = p.data;
    for (let y = 0; y < s.h; y++) for (let x = 0; x < s.w; x++) {
        const c = at((y + s.y) * r.w + x + s.x) ?? ((x >> 2) + (y >> 2) & 1 ? even : odd);
        const line = !grid ? 0 : !(x + s.x & 63) || !(y + s.y & 63) ? 0.45 : !(x + s.x & 15) || !(y + s.y & 15) ? 0.13 : 0;
        const R = Math.min(255, c[0] * gain), G = Math.min(255, c[1] * gain), B = Math.min(255, c[2] * gain);
        for (let j = 0; j < zoom; j++) for (let i = 0; i < zoom; i++) {
            const o = ((MARGIN + y * zoom + j) * p.width + MARGIN + x * zoom + i) * 4, k = i && j ? 0 : line;
            d[o] = R * (1 - k) + 255 * k; d[o + 1] = G * (1 - k) + 255 * k; d[o + 2] = B * (1 - k) + 255 * k;
        }
    }
    for (let x = Math.ceil(s.x / 64) * 64; x < s.x + s.w; x += 64) text(p, MARGIN + (x - s.x) * zoom + 2, 14, String(x), [255, 230, 120], 1);
    for (let y = Math.ceil(s.y / 64) * 64; y < s.y + s.h; y += 64) text(p, 2, MARGIN + (y - s.y) * zoom + 2, String(y), [255, 230, 120], 1);
    text(p, MARGIN, 2, title, [120, 220, 255], 1);
    return p;
}

export function tile(rows: Pic[][], gap = 6): Pic {
    const width = Math.max(...rows.map(row => row.reduce((s, p) => s + p.width + gap, -gap))), height = rows.reduce((s, row) => s + Math.max(...row.map(p => p.height)) + gap, -gap);
    const out = canvas(width, height, [60, 60, 70]);
    let y = 0;
    for (const row of rows) {
        let x = 0;
        for (const p of row) { for (let j = 0; j < p.height; j++) out.data.set(p.data.subarray(j * p.width * 4, (j + 1) * p.width * 4), ((y + j) * width + x) * 4); x += p.width + gap; }
        y += Math.max(...row.map(p => p.height)) + gap;
    }
    return out;
}

export const colourAt = (d: Uint8Array, i: number): Rgb | null => d[i * 4 + 3] ? [d[i * 4], d[i * 4 + 1], d[i * 4 + 2]] : null;

/** Blue low, green, yellow, red high; the art shines through; a dark line where the height jumps. */
export function heightColour(h: number): Rgb {
    const t = Math.max(0, Math.min(1, (h + 16) / 160)) * 4, k = Math.min(3, Math.floor(t)), f = t - k;
    const ramp: Rgb[] = [[30, 50, 160], [20, 150, 160], [60, 180, 60], [240, 210, 40], [220, 40, 40]];
    return ramp[k].map((v, n) => v + (ramp[k + 1][n] - v) * f) as Rgb;
}

/* ---- the model -------------------------------------------------------------------------------- */

/** World (x east, y up, z south) to picture x, y and distance. */
export type View = (x: number, y: number, z: number) => [number, number, number];

/** From the side: parallel, turned by `yaw` and looking down by `pitch` degrees, the section in the middle. */
export function sideView(s: Section, yaw: number, pitch: number, zoom: number, width: number, height: number): View {
    const a = yaw * Math.PI / 180, p = pitch * Math.PI / 180, cx = s.x + s.w / 2, cz = s.y + s.h / 2 + 16;
    const ca = Math.cos(a), sa = Math.sin(a), cp = Math.cos(p), sp = Math.sin(p);
    return (x, y, z) => { const dx = x - cx, dz = z - cz, rz = dx * sa + dz * ca; return [width / 2 + zoom * (dx * ca - dz * sa), height / 2 + zoom * (rz * sp - (y - 16) * cp), -(y * sp + rz * cp)]; };
}

/** The player's: the game's framing with depth (docs/renderer/README.md §3). */
export function playerView(x0: number, y0: number, distance: number, zoom: number, width: number, height: number): View {
    return (x, y, z) => { const w = distance - (y + z - y0), k = zoom * distance / w; return [width / 2 + k * (x - x0), height / 2 + k * (z - y - y0), w]; };
}

const STEP = 3;   // a wall climbs one pixel a pixel; anything steeper between neighbours is an edge

export function drawModel(r: Room, m: Model, s: Section, view: View, width: number, height: number, nearest = -Infinity, gain = 1.35): Pic {
    const out = canvas(width, height, [58, 58, 74]), depth = new Float32Array(width * height).fill(Infinity);
    const tri = (ax: number, ay: number, ad: number, bx: number, by: number, bd: number, cx: number, cy: number, cd: number, red: number, green: number, blue: number): void => {
        const area = (bx - ax) * (cy - ay) - (cx - ax) * (by - ay);
        if (Math.abs(area) < 1e-6) return;
        const x0 = Math.max(0, Math.ceil(Math.min(ax, bx, cx) - 0.5)), x1 = Math.min(width - 1, Math.floor(Math.max(ax, bx, cx) - 0.5));
        const y0 = Math.max(0, Math.ceil(Math.min(ay, by, cy) - 0.5)), y1 = Math.min(height - 1, Math.floor(Math.max(ay, by, cy) - 0.5));
        for (let y = y0; y <= y1; y++) for (let x = x0; x <= x1; x++) {
            const u = ((x + 0.5 - ax) * (cy - ay) - (cx - ax) * (y + 0.5 - ay)) / area, v = ((bx - ax) * (y + 0.5 - ay) - (x + 0.5 - ax) * (by - ay)) / area;
            if (u < -1e-4 || v < -1e-4 || u + v > 1.0001) continue;
            const d = ad + (bd - ad) * u + (cd - ad) * v, o = y * width + x;
            if (d >= depth[o]) continue;
            depth[o] = d;
            out.data[o * 4] = red; out.data[o * 4 + 1] = green; out.data[o * 4 + 2] = blue;
        }
    };
    const sheet = (colour: Uint8Array, h: Float32Array, own: Int32Array | null, solid: (i: number) => boolean): void => {
        for (let y = s.y; y < s.y + s.h; y++) for (let x = s.x; x < s.x + s.w; x++) {
            const i = y * r.w + x;
            if ((own && own[i] < 0) || !colour[i * 4 + 3]) continue;
            const joined = (nx: number, ny: number): boolean => nx >= 0 && ny >= 0 && nx < r.w && ny < r.h && (!own || own[ny * r.w + nx] === own[i]) && Math.abs(h[ny * r.w + nx] - h[i]) <= STEP;
            const corner = (cx: number, cy: number): number => {
                let sum = 0, n = 0;
                for (let q = 0; q < 4; q++) { const nx = cx - (q & 1), ny = cy - (q >> 1); if (joined(nx, ny)) { sum += h[ny * r.w + nx]; n++; } }
                return n ? sum / n : h[i];
            };
            const c = [corner(x, y), corner(x + 1, y), corner(x + 1, y + 1), corner(x, y + 1)];
            // Light from the upper left: walls and slopes that face the viewer are a little darker than floors.
            const steep = Math.max(-1, Math.min(1, (c[0] + c[1] - c[2] - c[3]) / 2)), shade = gain * (1 - 0.22 * Math.max(0, steep) + 0.12 * Math.max(-1, Math.min(1, (c[1] + c[2] - c[0] - c[3]) / 2)));
            const R = Math.min(255, colour[i * 4] * shade), G = Math.min(255, colour[i * 4 + 1] * shade), B = Math.min(255, colour[i * 4 + 2] * shade);
            const p = [view(x, c[0], y + c[0]), view(x + 1, c[1], y + c[1]), view(x + 1, c[2], y + 1 + c[2]), view(x, c[3], y + 1 + c[3])];
            if (p.some(q => q[2] < nearest)) continue;   // beside or behind the player's eye
            tri(...p[0], ...p[1], ...p[2], R, G, B); tri(...p[0], ...p[2], ...p[3], R, G, B);
            if (!solid(i)) continue;
            // The side of what ends here: down to what lies beside it, which nobody ever painted.
            for (const side of [-1, 1]) {
                const nx = x + side, n = y * r.w + nx;
                if (nx < 0 || nx >= r.w || joined(nx, y)) continue;
                const down = own ? m.ground[n] : h[n], ex = side < 0 ? x : x + 1, ha = side < 0 ? c[0] : c[1], hb = side < 0 ? c[3] : c[2];
                if (down >= Math.min(ha, hb) - 1) continue;
                const q = [view(ex, ha, y + ha), view(ex, hb, y + 1 + hb), view(ex, down, y + 1 + hb), view(ex, down, y + ha)];
                tri(...q[0], ...q[1], ...q[2], R * 0.5, G * 0.5, B * 0.5); tri(...q[0], ...q[2], ...q[3], R * 0.5, G * 0.5, B * 0.5);
            }
        }
    };
    sheet(r.picture.data, m.over, m.owner, i => m.placed[m.owner[i]].thing.form === 'box');
    sheet(m.plate, m.ground, null, () => true);
    return out;
}
