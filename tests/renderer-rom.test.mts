// The two hut rooms out of the user's ROM (docs/renderer/README.md): every part gets its kind, the model gives the
// game's picture back, an opened gourd changes shape. By hand, not in ctest: it needs an everscript-vscode checkout.
// Run: node tests/renderer-rom.test.mts --from <everscript-vscode checkout>
import assert from 'node:assert';
import { openDecoder } from '../tools/renderer/decoder.mts';
import { buildScene } from '../tools/renderer/scene.mts';
import type { Scene } from '../tools/renderer/scene.mts';
import { buildMeshes } from '../tools/renderer/mesh.mts';
import type { Mesh } from '../tools/renderer/mesh.mts';
import { buildOutdoor } from '../tools/renderer/outdoor.mts';
import { PROFILES } from '../tools/renderer/profiles.mts';
import type { OutdoorProfile, RoomProfile } from '../tools/renderer/profiles.mts';
import { agreement, gameCamera, rasterize } from '../tools/renderer/raster.mts';

const { maps, rom } = openDecoder();
const kinds = (s: Scene): string => s.parts.map((p) => p.kind).sort().join(' ');
const back = (scene: Scene, meshes: Mesh[], name: string, atLeast: number): number => {
    const { same, drawn } = agreement(rasterize(meshes, gameCamera, scene.composite.width, scene.composite.height, [255, 0, 255]), scene.composite);
    console.log(`  ${name}: ${(100 * same / drawn).toFixed(1)} % of ${drawn} pixels are the game's picture`);
    assert.ok(same / drawn > atLeast);
    return drawn;
};

const outsideScene = buildScene(maps, rom, maps.decodeRoom(rom, 0x33));
assert.strictEqual(kinds(outsideScene), 'mask standing');
const outside = buildOutdoor(outsideScene, PROFILES[0x33] as OutdoorProfile, true);
assert.deepStrictEqual(outside.meshes.map((m) => m.name), ['ground', 'hut', 'canopy']);
assert.strictEqual(back(outsideScene, outside.meshes, '0x33 outside', 0.995), 320 * 256);
assert.ok(outside.heightAt(152, 200) === 0 && outside.heightAt(40, 200) > 10);

const decoded = maps.decodeRoom(rom, 0x34);
const inside = buildScene(maps, rom, decoded);
assert.strictEqual(kinds(inside), 'flat light mask mask standing standing standing standing standing');
const { shell, meshes } = buildMeshes(inside, PROFILES[0x34] as RoomProfile, true);
assert.ok(shell.height >= 72 && shell.height <= 84, `wall ${shell.height} px`);
assert.ok(back(inside, meshes, '0x34 inside', 0.94) > 45000);
const opened = buildMeshes(buildScene(maps, rom, decoded, { 0: 1 }), PROFILES[0x34] as RoomProfile, true).meshes;
const has = (m: Mesh[]): boolean => m.some((x) => x.name === 'opened gourd');
assert.ok(!has(meshes) && has(opened));
console.log('  ✓ renderer against the ROM');
