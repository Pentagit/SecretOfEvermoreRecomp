// A room in 3D as pictures (docs/renderer/README.md):
//   node tools/renderer/render.mts --from <everscript-vscode checkout> [--room 33] [--open 0,2] [--depth 600] [--flat]
//                                  [--gain 1.35] [--out out/renderer]
// The pictures show the game's art: they stay in out/, never in the repo.
import { mkdirSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { openDecoder } from './decoder.mts';
import { buildScene } from './scene.mts';
import type { Image } from './scene.mts';
import { billboard, buildMeshes } from './mesh.mts';
import type { Mesh } from './mesh.mts';
import { buildOutdoor } from './outdoor.mts';
import { PROFILES } from './profiles.mts';
import { agreement, gameCamera, orbitCamera, rasterize, shrink, vanillaCamera } from './raster.mts';
import type { Camera } from './raster.mts';

const option = (name: string, fallback: string): string => { const i = process.argv.indexOf(`--${name}`); return i < 0 ? fallback : process.argv[i + 1]; };
const roomId = parseInt(option('room', '33'), 16);
const flat = process.argv.includes('--flat');
const gain = Number(option('gain', '1.35')), depth = Number(option('depth', '600'));
const out = option('out', 'out/renderer');
const states = Object.fromEntries(option('open', '').split(',').filter(Boolean).map((o) => [Number(o), 1]));

const profile = PROFILES[roomId];
if (!profile) { console.error(`no profile for room ${roomId.toString(16)} (tools/renderer/profiles.mts)`); process.exit(2); }
const { maps, rom, encodePng } = openDecoder();
const scene = buildScene(maps, rom, maps.decodeRoom(rom, roomId), states);
const build = (plain: boolean): { meshes: Mesh[]; heightAt: (x: number, z: number) => number } =>
    profile.kind === 'outdoor' ? buildOutdoor(scene, profile, plain) : { meshes: buildMeshes(scene, profile, plain).meshes, heightAt: () => 0 };
const { meshes, heightAt } = build(flat);
for (const p of scene.parts) console.log(`${p.kind.padEnd(9)} graphic ${p.graphic.toString(16)} ${p.cells.length} cells, x ${p.x0}..${p.x1} y ${p.y0}..${p.y1}`);

// Who is in the picture. Strong Heart: the enter script's place, half tiles. The Boy: in front of the door, for scale.
const PEOPLE: Record<number, { character: number; x: number; z: number }[]> = {
    0x33: [{ character: 0, x: 176, z: 204 }],
    0x34: [{ character: 35, x: 19 * 8, z: 17 * 8 }],
};
const people = (PEOPLE[roomId] ?? []).map((p) => ({ ...p, sprite: maps.renderCharacterSprite(rom, p.character) as Image })).filter((p) => p.sprite);
const cards = (yaw: number): Mesh[] => people.map((p) => billboard(p.sprite, p.x, p.z, yaw * Math.PI / 180, heightAt(p.x, p.z)));

mkdirSync(out, { recursive: true });
const tag = `${roomId.toString(16)}${Object.keys(states).length ? '-open' : ''}`;
const save = (name: string, img: Image): void => { const f = join(out, `${tag}-${name}.png`); writeFileSync(f, encodePng(img.width, img.height, img.data)); console.log(f); };
const brighten = (img: Image): Image => { for (let i = 0; i < img.data.length; i++) if (i % 4 < 3) img.data[i] = Math.min(255, img.data[i] * gain); return img; };

save('picture', scene.composite);
const again = rasterize(build(true).meshes, gameCamera, scene.composite.width, scene.composite.height, [255, 0, 255]);
save('game-camera', again);
const { same, drawn } = agreement(again, scene.composite);
console.log(`through the game's camera: ${(100 * same / drawn).toFixed(1)} % of ${drawn} drawn pixels are the game's own (${scene.composite.width * scene.composite.height} in the picture)`);

// The game's screen, 256 × 224, five times as large.
const W = 1280, H = 1120, SS = 2;
const middle: [number, number] = [scene.composite.width / 2, scene.composite.height / 2];
const shot = (camera: Camera, yaw = 0): Image => brighten(shrink(rasterize([...meshes, ...cards(yaw)], camera, W * SS, H * SS), SS));
const fixed = (dx: number, dz: number): Image => shot(vanillaCamera([middle[0] + dx, middle[1] + dz], depth, 5 * SS, W * SS, H * SS));
save('fixed', fixed(0, 0));
// As far east as the game's camera goes.
save('fixed-east', fixed(Math.max(0, (scene.composite.width - 256) / 2), 0));
save('check', shot(orbitCamera([middle[0], 20, middle[1] + 20], 28, 32, 420, 35, W * SS, H * SS), 28));
