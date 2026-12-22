// 2D rooms in 3D (tools/renderer, docs/renderer/README.md) on a made-up room, no ROM: the outline is measured, the
// game's own projection gives the picture back, near walls open, standing things keep their height.
// Run: node tests/renderer.test.mts
import assert from 'node:assert';
import type { Image, Part, Scene } from '../tools/renderer/scene.mts';
import { cardMesh, floorMesh, measureShell, standingMesh, wallMesh } from '../tools/renderer/mesh.mts';
import type { OutdoorProfile, RoomProfile } from '../tools/renderer/profiles.mts';
import { buildOutdoor, groundHeight } from '../tools/renderer/outdoor.mts';
import { agreement, gameCamera, orbitCamera, rasterize, vanillaCamera } from '../tools/renderer/raster.mts';

let passed = 0;
const test = (name: string, fn: () => void) => { fn(); passed++; console.log('  ✓ ' + name); };
console.log('\n3D renderer:');

const W = 128, H = 128;
const paint = (f: (x: number, y: number) => number[] | null): Image => {
    const data = new Uint8Array(W * H * 4);
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const c = f(x, y); if (c) data.set([...c, 255], (y * W + x) * 4); }
    return { width: W, height: H, data };
};
// Wall rows 16..47 (two shades), floor rows 48..111, x 16..111. A 32 px drum stands on it.
const profile: RoomProfile = { kind: 'interior', name: 'box', wall: [[90, 80, 70], [60, 50, 40]], floor: [[20, 40, 20], [30, 50, 30]], door: [56, 72] };
const room = paint((x, y) => x < 16 || x > 111 || y < 16 || y > 111 ? null : y < 48 ? profile.wall[(x >> 2) & 1] : profile.floor[(x + y) & 1]);
const drum = paint((x, y) => x >= 48 && x < 80 && y >= 64 && y < 96 ? [200, y < 74 ? 0 : 200, 0] : null);
const part: Part = { kind: 'standing', graphic: 0, cells: [[3, 4], [4, 4], [3, 5], [4, 5]], x0: 48, y0: 64, x1: 79, y1: 95 };
const scene: Scene = { widthTiles: 8, heightTiles: 8, parts: [part], terrain: room, clean: room, canopy: drum, composite: room, open: new Uint8Array(W * H) };
const shell = measureShell(scene, profile);

test('the outline and the wall height come out of the picture', () => {
    assert.deepStrictEqual([shell.x0, shell.x1, shell.height, shell.back[40], shell.front[10]], [16, 111, 32, 48, 112]);
});

test("the game's camera gives the game's picture back", () => {
    const img = rasterize([floorMesh(scene, shell, profile, [], true), wallMesh(scene, shell, profile, true)], gameCamera, W, H, [255, 0, 255]);
    const { same, drawn } = agreement(img, room);
    assert.ok(drawn > 90 * 90, `drew ${drawn} pixels`);
    assert.ok(same / drawn > 0.98, `${same} of ${drawn} equal`);
});

test('a wall is seen from inside only', () => {
    const wall = [wallMesh(scene, shell, profile, true)];
    const count = (yaw: number) => agreement(rasterize(wall, orbitCamera([64, 16, 80], yaw, 5, 300, 30, W, H), W, H, [255, 0, 255]), room).drawn;
    const cut = { ...wall[0], triangles: wall[0].triangles.filter((t) => t.every((v) => v[2] > 110 && v[0] > 20 && v[0] < 108)) };
    assert.ok(cut.triangles.length > 20 && count(0) > 500);
    assert.strictEqual(agreement(rasterize([cut], orbitCamera([64, 16, 80], 0, 5, 300, 30, W, H), W, H, [255, 0, 255]), room).drawn, 0);
});

test('a standing thing gets its foot and height from its outline', () => {
    const { mesh, foot } = standingMesh(scene, part, true, { name: 'drum', squash: 0.25, flatTop: true });
    const height = Math.max(...mesh.triangles.flat().map((v) => v[1]));
    assert.deepStrictEqual([foot.x, foot.rx], [64, 16]);
    assert.ok(Math.abs(foot.z - 92) <= 1 && Math.abs(height - 24) <= 2, `foot ${foot.z}, height ${height}`);
});

test('a thing of unknown shape stays a flat card on its lowest row', () => {
    const { mesh } = cardMesh(scene, part);
    assert.ok(mesh.triangles.flat().every((v) => v[2] === 96));
});

// A path through green, canopy along the top, a hut-less clearing.
const outdoor: OutdoorProfile = {
    kind: 'outdoor', name: 'path', path: [[90, 60, 30]], rise: { bank: 20, over: 32, beyond: 10 }, canopy: { height: 40, rise: 10 },
    building: { graphic: -1, x: 64, base: 64, radius: 10, squash: 0.4, ivy: 0, roots: 0, eaves: 10, overhang: 12, fringe: 2 },
};
const land = paint((x, y) => (x >= 48 && x < 80 ? [90, 60, 30] : [20, 90 + ((x ^ y) & 7), 20]));
const leaves = paint((x, y) => (y < 16 && (x + y) % 5 ? [0, 50, 0] : null));
const both = paint((x, y) => { const o = (y * W + x) * 4, from = leaves.data[o + 3] ? leaves : land; return [...from.data.subarray(o, o + 3)]; });
const mask: Part = { kind: 'mask', graphic: 1, cells: Array.from({ length: 8 }, (_, i) => [i, 0]), x0: 0, y0: 0, x1: 127, y1: 15 };
const clearing: Scene = { widthTiles: 8, heightTiles: 8, parts: [mask], terrain: land, canopy: leaves, clean: both, composite: both, open: Uint8Array.from({ length: W * H }, (_, o) => (o % W >= 40 && o % W < 48 ? 1 : 0)) };

test('what can be walked on and the path stay low, the green beside them rises, never folding over', () => {
    const h = groundHeight(clearing, outdoor);
    const row = 64 * W;
    assert.deepStrictEqual([h[row + 64], h[row + 44]], [0, 0]);
    assert.ok(h[row + 120] > 15 && h[row + 4] > 15, `${h[row + 120]} ${h[row + 4]}`);
    for (let o = W; o < h.length; o++) assert.ok(Math.abs(h[o] - h[o - W]) < 1);
});

test('the lifted outdoors is the same picture through the game\'s camera', () => {
    const img = rasterize(buildOutdoor(clearing, outdoor, true).meshes, gameCamera, W, H, [255, 0, 255]);
    const { same, drawn } = agreement(img, both);
    assert.ok(drawn === W * H && same / drawn > 0.99, `${same} of ${drawn}`);
});

test('the fixed camera is the game\'s camera when it is far away, and magnifies what is high when near', () => {
    const far = vanillaCamera([64, 64], 1e7, 1, W, H), near = vanillaCamera([64, 64], 300, 1, W, H);
    const v: [number, number, number, number, number, number] = [100, 30, 90, 0, 0, 1];
    const a = far(v), b = gameCamera(v);
    assert.ok(Math.abs(a[0] - b[0]) < 0.01 && Math.abs(a[1] - b[1]) < 0.01);
    assert.ok(near(v)[0] > near([100, 0, 90, 0, 0, 1])[0]);
});
console.log(`${passed} passed`);
