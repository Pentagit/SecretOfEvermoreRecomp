// The split room as triangles (docs/renderer/README.md §4). World units are map pixels: x east, y up, z south.
// One rule makes every texture: the game draws a point (x, y, z) at picture pixel (x, z - y). So a surface needs no
// UV map, only a shape, and drawing the mesh with that projection must give the game's own picture back.
import type { Image, Part, Scene } from './scene.mts';
import { alphaAt } from './scene.mts';
import { SHAPES } from './profiles.mts';
import type { RoomProfile, ShapeHint } from './profiles.mts';

/** x, y, z, texture u, texture v, light 0..1. */
export type Vertex = [number, number, number, number, number, number];
export interface Mesh { name: string; texture: Image; triangles: [Vertex, Vertex, Vertex][]; /** Seen from its front only: near walls open up like a doll's house. */ oneSided: boolean }
export interface Shell { x0: number; x1: number; back: number[]; front: number[]; /** Columns whose wall is drawn to its full height. */ whole: boolean[]; height: number }

const median = (v: number[]): number => v.slice().sort((a, b) => a - b)[v.length >> 1];
const smooth = (v: number[], r: number): number[] => {
    const window = (a: number[], i: number) => a.slice(Math.max(0, i - r), i + r + 1);
    const m = v.map((_, i) => median(window(v, i)));
    return m.map((_, i) => { const w = window(m, i); return w.reduce((a, b) => a + b, 0) / w.length; });
};
const isOneOf = (img: Image, x: number, y: number, set: number[][]): boolean => {
    const i = (y * img.width + x) * 4;
    return set.some((c) => c[0] === img.data[i] && c[1] === img.data[i + 1] && c[2] === img.data[i + 2]);
};

/** The room's outline and wall height, measured per pixel column from the terrain without its furniture. */
export function measureShell(scene: Scene, profile: RoomProfile): Shell {
    const { terrain, clean } = scene;
    const columns: { x: number; top: number; foot: number; edge: number }[] = [];
    for (let x = 0; x < terrain.width; x++) {
        let top = -1, foot = -1, edge = -1;
        for (let y = 0; y < terrain.height; y++) {
            if (isOneOf(terrain, x, y, profile.wall)) { if (top < 0) top = y; foot = y; }
            if (isOneOf(clean, x, y, profile.floor)) edge = y;
        }
        if (foot >= 0 && edge > foot) columns.push({ x, top, foot: foot + 1, edge: edge + 1 });
    }
    if (!columns.length) throw new Error('no wall above a floor in this room: its profile does not fit');
    const x0 = columns[0].x, x1 = columns[columns.length - 1].x;
    const middle = columns.filter((c) => Math.abs(c.x - (x0 + x1) / 2) < (x1 - x0) / 4);
    const height = Math.round(median(middle.map((c) => c.foot - c.top)));
    // Only the outer ends can be cut off by the surround; a gap further in is noise in the picture.
    const full = smooth(columns.map((c) => +(c.foot - c.top >= height - 6)), 4).map((v) => v > 0.5);
    const from = full.indexOf(true), to = full.lastIndexOf(true);
    return {
        x0, x1, back: smooth(columns.map((c) => c.foot), 4), front: smooth(columns.map((c) => c.edge), 8),
        whole: columns.map((_, i) => i >= from && i <= to), height,
    };
}

const quad = (out: Mesh['triangles'], a: Vertex, b: Vertex, c: Vertex, d: Vertex): void => { out.push([a, b, c], [a, c, d]); };

/** 1 in the open, darker towards the wall and around standing things. */
function contactLight(shell: Shell, feet: Foot[]): (x: number, z: number) => number {
    return (x, z) => {
        const i = Math.min(shell.back.length - 1, Math.max(0, Math.round(x - shell.x0)));
        let light = Math.min(1, 0.55 + Math.max(0, z - shell.back[i]) / 40);
        for (const f of feet) {
            const d = Math.hypot((x - f.x) / f.rx, (z - f.z) / f.rz);
            light *= Math.min(1, 0.45 + Math.max(0, d - 0.8) * 0.9);
        }
        return light;
    };
}

export function floorMesh(scene: Scene, shell: Shell, profile: RoomProfile, feet: Foot[], flat: boolean): Mesh {
    const light = flat ? () => 1 : contactLight(shell, feet);
    const at = (x: number, z: number): Vertex => [x, 0, z, x, z, light(x, z)];
    const triangles: Mesh['triangles'] = [];
    for (let i = 0; i + 1 < shell.back.length; i++) {
        const x = shell.x0 + i;
        const door = x >= profile.door[0] && x < profile.door[1];
        const f0 = door ? scene.clean.height : shell.front[i], f1 = door ? scene.clean.height : shell.front[i + 1];
        const n = Math.max(1, Math.ceil((f0 - shell.back[i]) / 4));
        for (let k = 0; k < n; k++) {
            const z = (b: number, f: number, t: number) => b + (f - b) * t / n;
            quad(triangles, at(x, z(shell.back[i], f0, k)), at(x + 1, z(shell.back[i + 1], f1, k)), at(x + 1, z(shell.back[i + 1], f1, k + 1)), at(x, z(shell.back[i], f0, k + 1)));
        }
    }
    // The rug and its kind are paint on the floor.
    const texture: Image = { ...scene.clean, data: scene.clean.data.slice() };
    for (const p of scene.parts) if (p.kind === 'flat') {
        for (let y = p.y0; y <= p.y1; y++) for (let x = p.x0; x <= p.x1; x++) {
            const o = (y * texture.width + x) * 4;
            if (scene.canopy.data[o + 3] && p.cells.some(([cx, cy]) => cx === x >> 4 && cy === y >> 4)) texture.data.set(scene.canopy.data.subarray(o, o + 4), o);
        }
    }
    return { name: 'floor', texture, triangles, oneSided: false };
}

/** The walls all the way round. The game shows only the back ones; the rest repeats a clean stretch of those. */
export function wallMesh(scene: Scene, shell: Shell, profile: RoomProfile, flat: boolean): Mesh {
    const n = shell.back.length;
    const ring: [number, number][] = [];
    for (let i = 0; i < n; i += 2) ring.push([shell.x0 + i, shell.back[i]]);
    ring.push([shell.x1, shell.back[n - 1]]);
    const seen = ring.length;
    for (let i = n - 1; i >= 0; i -= 2) ring.push([shell.x0 + i, shell.front[i]]);
    ring.push([shell.x0, shell.front[0]], ring[0]);

    // The clean stretch: the longest run of columns with no window glow and no steep turn.
    const lit = new Set(scene.parts.filter((p) => p.kind === 'light').flatMap((p) => p.cells.flatMap(([cx]) => Array.from({ length: 48 }, (_, k) => cx * 16 - 16 + k))));
    let best = [0, 0], start = 0;
    for (let i = 0; i < n; i++) {
        const steep = i > 2 && Math.abs(shell.back[i] - shell.back[i - 2]) > 3;
        if (steep || !shell.whole[i] || lit.has(shell.x0 + i)) { start = i + 1; continue; }
        if (i - start > best[1] - best[0]) best = [start, i];
    }
    const span = Math.max(1, best[1] - best[0]);
    const triangles: Mesh['triangles'] = [];
    let along = 0;
    for (let i = 0; i + 1 < ring.length; i++) {
        const [xa, za] = ring[i], [xb, zb] = ring[i + 1];
        const length = Math.hypot(xb - xa, zb - za);
        const mid = (xa + xb) / 2;
        const atDoor = i >= seen && mid > profile.door[0] - 12 && mid < profile.door[1] + 12;
        if (length > 0 && !atDoor) {
            const drawn = i + 1 < seen && length < 5 && shell.whole[Math.min(n - 1, i * 2)] && shell.whole[Math.min(n - 1, i * 2 + 2)];
            const steps = drawn ? 1 : Math.max(1, Math.ceil(length / 4));
            // A soft light from the north-west keeps the round shape readable.
            const facing = ((zb - za) * 0.35 + (xb - xa) * 0.65) / length;
            for (let s = 0; s < steps; s++) {
                const corner = (t: number, y: number): Vertex => {
                    const x = xa + (xb - xa) * t, z = za + (zb - za) * t;
                    const light = flat ? 1 : (0.8 + 0.2 * facing) * (0.7 + 0.3 * Math.min(1, y / 24));
                    if (drawn) return [x, y, z, x, z - y, light];
                    const wave = (along + length * t) % (2 * span);
                    const c = best[0] + (wave < span ? wave : 2 * span - wave);
                    return [x, y, z, shell.x0 + c, shell.back[Math.round(c)] - y, light];
                };
                for (let y = 0; y < shell.height; y += 8) {
                    const top = Math.min(shell.height, y + 8);
                    quad(triangles, corner(s / steps, y), corner(s / steps, top), corner((s + 1) / steps, top), corner((s + 1) / steps, y));
                }
            }
        }
        along += length;
    }
    return { name: 'wall', texture: scene.clean, triangles, oneSided: true };
}

export interface Foot { x: number; z: number; rx: number; rz: number }

/** The part's own pixels, bled outwards so a rounded side never samples a hole. */
function partTexture(scene: Scene, part: Part, bleed: number): Image {
    const { width, height } = scene.canopy;
    const img: Image = { width, height, data: new Uint8Array(width * height * 4) };
    for (const [cx, cy] of part.cells) for (let y = cy * 16; y < cy * 16 + 16; y++) {
        const o = (y * width + cx * 16) * 4;
        img.data.set(scene.canopy.data.subarray(o, o + 64), o);
    }
    for (let pass = 0; pass < bleed; pass++) {
        const from = img.data.slice();
        for (let y = Math.max(1, part.y0 - 12); y <= Math.min(height - 2, part.y1 + 12); y++) for (let x = Math.max(1, part.x0 - 12); x <= Math.min(width - 2, part.x1 + 12); x++) {
            const o = (y * width + x) * 4;
            if (from[o + 3]) continue;
            for (const n of [o - 4, o + 4, o - width * 4, o + width * 4]) if (from[n + 3]) { img.data.set(from.subarray(n, n + 4), o); break; }
        }
    }
    return img;
}

/** A standing thing as a turned body: its outline gives the radius at every height,
 *  and it is as deep as the artist drew it, so the game's camera sees the game's picture. */
export function standingMesh(scene: Scene, part: Part, flat: boolean, hint: ShapeHint): { mesh: Mesh; foot: Foot } {
    const cx = (part.x0 + part.x1 + 1) / 2;
    const half = (row: number): number => {
        let r = 0;
        for (let x = part.x0; x <= part.x1; x++) if (alphaAt(scene.canopy, x, row) && part.cells.some(([a, b]) => a === x >> 4 && b === row >> 4)) r = Math.max(r, Math.abs(x + 0.5 - cx) + 0.5);
        return r;
    };
    // The drawn bottom is the front of the base circle, so the base's middle lies `squash` radii above it.
    let base = part.y1;
    while (base > part.y0 && base + hint.squash * half(base) > part.y1 + 1) base--;
    let top = part.y0;
    if (hint.flatTop) while (top < base && top - hint.squash * half(top) < part.y0) top++;
    const radii = smooth(Array.from({ length: base - top + 1 }, (_, h) => half(base - h)), 1);

    const TURN = 32, foot = base + 0.5;
    const triangles: Mesh['triangles'] = [];
    const point = (h: number, r: number, k: number): Vertex => {
        const a = (k / TURN) * 2 * Math.PI, sin = Math.sin(a), cos = Math.cos(a);
        const x = cx + r * sin, z = foot + r * cos * hint.squash;
        const light = flat ? 1 : (0.88 + 0.12 * (cos - sin * 0.5)) * (0.75 + 0.25 * Math.min(1, h / 8));
        return [x, h, z, x, z - h, light];
    };
    for (let k = 0; k < TURN; k++) {
        for (let h = 0; h + 1 < radii.length; h++) quad(triangles, point(h, radii[h], k), point(h, radii[h], k + 1), point(h + 1, radii[h + 1], k + 1), point(h + 1, radii[h + 1], k));
        const last = radii.length - 1;
        if (hint.flatTop) for (let r = 0; r < 4; r++) {
            const a = radii[last] * r / 4, b = radii[last] * (r + 1) / 4;
            quad(triangles, point(last, a, k), point(last, b, k), point(last, b, k + 1), point(last, a, k + 1));
        }
    }
    const rx = Math.max(...radii.slice(0, 4));
    return { mesh: { name: hint.name, texture: partTexture(scene, part, 1), triangles, oneSided: false }, foot: { x: cx, z: foot, rx, rz: rx * hint.squash } };
}

/** A thing nobody told us the shape of: the picture itself, standing on its lowest row. */
export function cardMesh(scene: Scene, part: Part): { mesh: Mesh; foot: Foot } {
    const z = part.y1 + 1, x0 = part.x0, x1 = part.x1 + 1, top = z - part.y0;
    const triangles: Mesh['triangles'] = [];
    quad(triangles, [x0, 0, z, x0, z, 1], [x0, top, z, x0, z - top, 1], [x1, top, z, x1, z - top, 1], [x1, 0, z, x1, z, 1]);
    return { mesh: { name: 'card', texture: partTexture(scene, part, 0), triangles, oneSided: false }, foot: { x: (x0 + x1) / 2, z, rx: (x1 - x0) / 2, rz: 6 } };
}

/** A character: a card on its feet, turned to the camera. */
export function billboard(texture: Image, x: number, z: number, yaw: number, ground = 0): Mesh {
    const w = texture.width / 2, c = Math.cos(yaw), s = Math.sin(yaw);
    const v = (side: number, y: number): Vertex => [x + side * w * c, ground + y, z - side * w * s, side < 0 ? 0 : texture.width - 0.01, texture.height - 0.01 - y, 1];
    const triangles: Mesh['triangles'] = [];
    quad(triangles, v(-1, 0), v(-1, texture.height - 0.01), v(1, texture.height - 0.01), v(1, 0));
    return { name: 'character', texture, triangles, oneSided: false };
}

/** Everything of an interior but its characters. */
export function buildMeshes(scene: Scene, profile: RoomProfile, flat = false): { shell: Shell; meshes: Mesh[] } {
    const shell = measureShell(scene, profile);
    const standing = scene.parts.filter((p) => p.kind === 'standing').map((p) => (SHAPES[p.graphic] ? standingMesh(scene, p, flat, SHAPES[p.graphic]) : cardMesh(scene, p)));
    return { shell, meshes: [floorMesh(scene, shell, profile, standing.map((s) => s.foot), flat), wallMesh(scene, shell, profile, flat), ...standing.map((s) => s.mesh)] };
}
