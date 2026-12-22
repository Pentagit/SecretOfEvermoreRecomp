// Outdoors (docs/renderer/README.md §6): ground that rises where nobody can walk, a canopy hanging over it, and a round
// hut. Every surface is the picture itself, lifted: a pixel of row v raised by h moves to z = v + h, along the game's
// line of sight. So the game's own camera cannot tell the difference, whatever the heights are; they only decide what
// moves when the camera has perspective.
import type { Image, Part, Scene } from './scene.mts';
import { alphaAt } from './scene.mts';
import type { Mesh, Vertex } from './mesh.mts';
import type { Building, OutdoorProfile } from './profiles.mts';

const GRID = 4;
const smoothstep = (t: number): number => { const c = Math.min(1, Math.max(0, t)); return c * c * (3 - 2 * c); };

/** Distance in pixels to the nearest set pixel (two chamfer passes, good to a few per cent). */
export function distanceTo(set: Uint8Array, width: number, height: number): Float32Array {
    const d = Float32Array.from(set, (v) => (v ? 0 : 1e6));
    const pull = (o: number, x: number, y: number, dx: number, dy: number): void => {
        if (x + dx < 0 || x + dx >= width || y + dy < 0 || y + dy >= height) return;
        d[o] = Math.min(d[o], d[o + dy * width + dx] + (dx && dy ? Math.SQRT2 : 1));
    };
    for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) for (const [dx, dy] of [[-1, 0], [0, -1], [-1, -1], [1, -1]]) pull(y * width + x, x, y, dx, dy);
    for (let y = height - 1; y >= 0; y--) for (let x = width - 1; x >= 0; x--) for (const [dx, dy] of [[1, 0], [0, 1], [1, 1], [-1, 1]]) pull(y * width + x, x, y, dx, dy);
    return d;
}

/** Share of set pixels in the (2r+1)² box around each pixel. */
function boxShare(set: Uint8Array, width: number, height: number, r: number): Float32Array {
    const sum = new Float64Array((width + 1) * (height + 1));
    for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) sum[(y + 1) * (width + 1) + x + 1] = set[y * width + x] + sum[y * (width + 1) + x + 1] + sum[(y + 1) * (width + 1) + x] - sum[y * (width + 1) + x];
    return Float32Array.from({ length: width * height }, (_, o) => {
        const x = o % width, y = (o / width) | 0;
        const x0 = Math.max(0, x - r), x1 = Math.min(width, x + r + 1), y0 = Math.max(0, y - r), y1 = Math.min(height, y + r + 1);
        return (sum[y1 * (width + 1) + x1] - sum[y0 * (width + 1) + x1] - sum[y1 * (width + 1) + x0] + sum[y0 * (width + 1) + x0]) / ((x1 - x0) * (y1 - y0));
    });
}

/** The ground that stays at height 0: where the Boy can stand, and everything of the path's colour around it. */
export function lowGround(scene: Scene, profile: OutdoorProfile): Uint8Array {
    const { width, height, data } = scene.terrain;
    const path = new Uint8Array(width * height);
    for (let o = 0; o < path.length; o++) {
        // Nothing drawn: the artist left out what the building hides.
        path[o] = data[o * 4 + 3] === 0 || profile.path.some((c) => c[0] === data[o * 4] && c[1] === data[o * 4 + 1] && c[2] === data[o * 4 + 2]) ? 1 : 0;
    }
    const share = boxShare(path, width, height, 4);
    return Uint8Array.from(path, (_, o) => (scene.open[o] || share[o] > 0.45 ? 1 : 0));
}

/** Height per picture pixel: a bank at the edge of the low ground, then a slow rise. It never climbs faster than one
 *  pixel per pixel: beyond that the lifted picture would fold over itself. */
export function groundHeight(scene: Scene, profile: OutdoorProfile): Float32Array {
    const { width, height } = scene.terrain;
    const { bank, over, beyond } = profile.rise;
    return distanceTo(lowGround(scene, profile), width, height).map((d) => bank * smoothstep(d / over) + Math.min(beyond, Math.max(0, d - over) * 0.25));
}

/** The terrain with what the building hid filled in: the nearest drawn pixels to the side, whole tiles away. */
function filledTerrain(scene: Scene): Image {
    const { width, height, data } = scene.terrain;
    const out = data.slice();
    for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) {
        if (data[(y * width + x) * 4 + 3]) continue;
        for (let step = 16; step < width; step += 16) {
            const side = [x - step, x + step].find((sx) => sx >= 0 && sx < width && data[(y * width + sx) * 4 + 3]);
            if (side === undefined) continue;
            out.set(data.subarray((y * width + side) * 4, (y * width + side) * 4 + 4), (y * width + x) * 4);
            break;
        }
    }
    return { width, height, data: out };
}

/** The picture as a sheet: each grid point lifted to `h` along the line of sight. */
function sheet(name: string, texture: Image, h: (x: number, v: number) => number, light: (x: number, v: number, h: number) => number, skip: (x: number, v: number) => boolean = () => false): Mesh {
    const triangles: Mesh['triangles'] = [];
    const at = (x: number, v: number): Vertex => { const y = h(x, v); return [x, y, v + y, x, v, light(x, v, y)]; };
    for (let v = 0; v < texture.height; v += GRID) for (let x = 0; x < texture.width; x += GRID) {
        if (skip(x, v)) continue;
        const a = at(x, v), b = at(x + GRID, v), c = at(x + GRID, v + GRID), d = at(x, v + GRID);
        triangles.push([a, b, c], [a, c, d]);
    }
    return { name, texture, triangles, oneSided: false };
}

const sampler = (map: Float32Array, width: number, height: number) => (x: number, v: number): number =>
    map[Math.min(height - 1, Math.max(0, Math.round(v))) * width + Math.min(width - 1, Math.max(0, Math.round(x)))];

/** Leaves over the scene: higher the further they are from the clearing, so the edge hangs down into view. */
function canopyMesh(scene: Scene, profile: OutdoorProfile): { mesh: Mesh; cover: Float32Array } | null {
    const { width, height } = scene.canopy;
    const drawn = new Uint8Array(width * height);
    const texture: Image = { width, height, data: new Uint8Array(width * height * 4) };
    for (const p of scene.parts) if (p.kind === 'mask') for (const [cx, cy] of p.cells) for (let y = cy * 16; y < cy * 16 + 16; y++) for (let x = cx * 16; x < cx * 16 + 16; x++) {
        const o = y * width + x;
        if (!scene.canopy.data[o * 4 + 3]) continue;
        drawn[o] = 1;
        texture.data.set(scene.canopy.data.subarray(o * 4, o * 4 + 4), o * 4);
    }
    if (!drawn.some((v) => v)) return null;
    const inside = sampler(distanceTo(drawn.map((v) => 1 - v), width, height), width, height);
    const { height: low, rise } = profile.canopy;
    const empty = (x: number, v: number): boolean => {
        for (let j = v; j < Math.min(height, v + GRID); j++) for (let i = x; i < Math.min(width, x + GRID); i++) if (drawn[j * width + i]) return false;
        return true;
    };
    return { mesh: sheet('canopy', texture, (x, v) => low + Math.min(rise, inside(x, v) * 0.5), () => 1, empty), cover: boxShare(drawn, width, height, 8) };
}

/** A ring of the hut as drawn: circles flattened by `squash`, its middle on the ground at (x, base). */
export function buildingMesh(part: Part, b: Building, canopy: Image, flat: boolean): Mesh {
    const { width, height } = canopy;
    const texture: Image = { width, height, data: new Uint8Array(width * height * 4) };
    for (const [cx, cy] of part.cells) for (let y = cy * 16; y < cy * 16 + 16; y++) {
        const o = (y * width + cx * 16) * 4;
        texture.data.set(canopy.data.subarray(o, o + 64), o);
    }
    const inPart = (x: number, y: number): boolean => alphaAt(texture, x, y) !== 0;
    const half = (row: number): number => { let r = 0; for (let x = part.x0; x <= part.x1; x++) if (inPart(x, row)) r = Math.max(r, Math.abs(x + 0.5 - b.x) + 0.5); return r; };

    const TURN = 64;
    const triangles: Mesh['triangles'] = [];
    const point = (r: number, y: number, k: number, light: number): Vertex => {
        const a = (k / TURN) * 2 * Math.PI, x = b.x + r * Math.sin(a), z = b.base + r * b.squash * Math.cos(a);
        return [x, y, z, x, z - y, flat ? 1 : light];
    };
    const band = (r0: number, y0: number, l0: number, r1: number, y1: number, l1: number): void => {
        for (let k = 0; k < TURN; k++) {
            const p = point(r0, y0, k, l0), q = point(r0, y0, k + 1, l0), s = point(r1, y1, k + 1, l1), t = point(r1, y1, k, l1);
            triangles.push([p, s, q], [p, t, s]);
        }
    };
    // Wall: a drum up to the eaves, dark under them. It reaches a little into the ground, where roots hang over its foot.
    const shade = (y: number): number => 1 - 0.55 * smoothstep((y - b.eaves + b.fringe + 14) / 14);
    for (let y = -b.roots; y < b.eaves; y += 4) band(b.radius + b.ivy, y, shade(y), b.radius + b.ivy, Math.min(b.eaves, y + 4), shade(y + 4));
    // Roof: straw hanging from the eaves, then the bowl; the outline is the radius at each height.
    const top = b.base - part.y0;
    band(b.overhang, b.eaves - b.fringe, 0.85, b.overhang, b.eaves, 1);
    let r = b.overhang;
    for (let y = b.eaves; y < top; y += 2) {
        const next = Math.min(top, y + 2), nr = next >= top ? 0 : Math.min(r, half(Math.round(b.base - next)));
        band(r, y, 1, nr, next, 1);
        r = nr;
    }
    return { name: 'hut', texture, triangles, oneSided: true };
}

/** Everything outdoors but the characters. `heightAt` tells where a character's feet are. */
export function buildOutdoor(scene: Scene, profile: OutdoorProfile, flat = false): { meshes: Mesh[]; heightAt: (x: number, z: number) => number } {
    const { width, height } = scene.terrain;
    const rise = sampler(groundHeight(scene, profile), width, height);
    const canopy = canopyMesh(scene, profile);
    const cover = canopy ? sampler(canopy.cover, width, height) : () => 0;
    const b = profile.building;
    // A dark crease at the foot of the bank and a lit crest: the step has to be seen, it says "no way through".
    const bankLight = (h: number): number => (h < 0.2 ? 1 : 0.45 + 0.7 * smoothstep(h / profile.rise.bank));
    const light = (x: number, v: number, h: number): number => {
        if (flat) return 1;
        const under = cover(x, v + h - profile.canopy.height);
        const d = Math.hypot((x - b.x) / b.radius, (v + h - b.base) / (b.radius * b.squash));
        return (1 - 0.45 * under) * (0.5 + 0.5 * smoothstep((d - 0.95) / 0.6)) * bankLight(h);
    };
    const meshes = [sheet('ground', filledTerrain(scene), rise, light)];
    for (const p of scene.parts) if (p.kind === 'standing' && p.graphic === b.graphic) meshes.push(buildingMesh(p, b, scene.canopy, flat));
    if (canopy) meshes.push(canopy.mesh);
    return { meshes, heightAt: rise };
}
