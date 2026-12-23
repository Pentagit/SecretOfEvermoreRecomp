// What every described tile is and how high it stands (docs/3d/tiles.md): from all things.json to src/soe_maps3d_tiles.inc.
//   node tools/renderer/rooms/tiles.mts --from <everscript>
// A tile is named by a hash of its dots, as the running game sees them; no room, place or picture is written down.
import { existsSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { openDecoder } from '../decoder.mts';
import { loadRoom } from './room.mts';
import { buildModel } from './shape.mts';
import type { ThingsFile } from './shape.mts';

const ROOT = resolve(import.meta.dirname, '../../..'), OUT = join(ROOT, 'out/renderer/rooms'), TARGET = join(ROOT, 'src/soe_maps3d_tiles.inc');
const { maps, rom, ...rest } = openDecoder();
const hash = (tile: number): number => { let h = 0x811C9DC5; for (const b of maps.decompressTile16x16(rom, tile) as Uint8Array) h = Math.imul(h ^ b, 0x01000193) >>> 0; return h; };

/** Per graphic: what it was taken for, by dots; and for things, foot and height per cell. */
interface Vote { ground: number; formed: number; as: Map<string, { dots: number; foot: number[]; cap: number[]; from: string[]; glow: number; cells: number }> }
const votes = new Map<number, Vote>();
let rooms = 0;
for (const id of readdirSync(OUT).filter(d => existsSync(join(OUT, d, 'things.json'))).sort()) {
    const r = loadRoom({ maps, rom, ...rest }, parseInt(id, 16)), file = JSON.parse(readFileSync(join(OUT, id, 'things.json'), 'utf8')) as ThingsFile, m = buildModel(r, file, null);
    rooms++;
    for (let cell = 0; cell < r.cw * r.ch; cell++) for (const layer of [1, 2]) {
        const key = (layer === 1 ? r.key1 : r.key2)[cell] >> 2, top = (cell / r.cw | 0) * 16, left = cell % r.cw * 16, mine = new Map<number, number>();
        if (key < 0) continue;
        let seen = 0;
        for (let y = top; y < top + 16; y++) for (let x = left; x < left + 16; x++) {
            const i = y * r.w + x;
            if (layer === 1 ? r.front[i] : !r.front[i] && r.bg2.data[i * 4 + 3]) { seen++; mine.set(m.owner[i], (mine.get(m.owner[i]) ?? 0) + 1); }
        }
        if (seen < 12) continue;                      // hidden by the other layer: says nothing
        const v = votes.get(key) ?? { ground: 0, formed: 0, as: new Map() }, [owner, dots] = [...mine].sort((a, b) => b[1] - a[1])[0];
        votes.set(key, v);
        // On BG2 a thing's tile shows floor too; a quarter of thing is enough.
        const thing = owner >= 0 ? owner : [...mine].filter(([o, n]) => o >= 0 && layer === 2 && n * 4 >= seen).sort((a, b) => b[1] - a[1])[0]?.[0] ?? -1;
        if (thing < 0) { if (file.rest === 'form') v.formed += dots; else v.ground += dots; continue; }
        // Lava is described like water, but the game's water (waves, mirror) is not for what shines by itself: it lies and glows.
        const p = m.placed[thing], t = p.thing, form = t.form === 'round' || t.form === 'box' ? 'card' : t.form === 'water' && t.glow ? 'flat' : t.form!, name = `${t.class} ${form}`;
        let high = r.h;
        for (const i of p.mask) high = Math.min(high, i / r.w | 0);
        const a = v.as.get(name) ?? { dots: 0, foot: [], cap: [], from: [], glow: 0, cells: 0 };
        a.dots += seen; a.cells++; a.glow += t.glow ? 1 : 0;
        a.foot.push(p.foot - top); a.from.push(`${id} ${t.id}`); a.cap.push(p.foot - high - (t.form === 'box' ? t.deep ?? 0 : 0));
        v.as.set(name, a);
    }
}
// One drawing, two heights in two rooms: one of the two descriptions is wrong. Before the medians below sort the lists.
const quarrels = new Set<string>();
for (const v of votes.values()) for (const a of v.as.values()) {
    const low = a.cap.indexOf(Math.min(...a.cap)), top = a.cap.indexOf(Math.max(...a.cap));
    if (a.cap[top] - a.cap[low] > 16 && a.from[low].slice(0, 2) !== a.from[top].slice(0, 2)) quarrels.add(`${a.from[low]} is ${a.cap[low]} high, ${a.from[top]} ${a.cap[top]}`);
}
for (const q of quarrels) console.log(`same drawing: ${q}`);
const CLASS: Record<string, string> = { canopy: 'kM3dCanopy', fixture: 'kM3dFixture', decoration: 'kM3dDecor', sprite: 'kM3dCreature' };
const FORM: Record<string, string> = { card: 'kStands', flat: 'kLies', hang: 'kHangs', water: 'kWater' };
const middle = (a: number[]): number => a.sort((x, y) => x - y)[a.length >> 1], byte = (n: number): number => Math.max(0, Math.min(255, Math.round(n)));
const lines: string[] = []; let split = 0;
// A drawing of one colour (and its empty dots) has no face: the bay here, the void there. As water it counts beside water only.
const plain = (tile: number): boolean => new Set(maps.decompressTile16x16(rom, tile) as Uint8Array).size <= 2;
for (const [key, v] of votes) {
    const all = [...v.as].sort((a, b) => b[1].dots - a[1].dots), total = v.ground + all.reduce((s, [, a]) => s + a.dots, 0);
    if (v.as.has('fixture water') && plain(key)) { lines.push(`{ 0x${hash(key).toString(16).toUpperCase().padStart(8, '0')}, kM3dFixture, kWaterBeside, 0, 0, 0 },`); continue; }
    if (!all.length) { lines.push(`{ 0x${hash(key).toString(16).toUpperCase().padStart(8, '0')}, kM3dFloor, kStays, 0, 0, 0 },`); continue; }
    const [name, a] = all[0], [cls, form] = name.split(' ');
    if (a.dots < 0.65 * total) { split++; continue; }    // one drawing for two things: the general rule decides
    const lies = form === 'flat' || form === 'water' || form === 'hang';
    lines.push(`{ 0x${hash(key).toString(16).toUpperCase().padStart(8, '0')}, ${CLASS[cls]}, ${FORM[form]}, ${lies ? 0 : byte(middle(a.foot))}, ${lies ? 0 : byte(middle(a.cap))}, ${a.glow * 2 > a.cells ? 1 : 0} },`);
}
const unique = [...new Map(lines.sort((a, b) => Number(a.includes('kWaterBeside')) - Number(b.includes('kWaterBeside'))).map(l => [l.slice(2, 12), l])).values()].sort();
writeFileSync(TARGET, `/* Generated by tools/renderer/rooms/tiles.mts from ${rooms} described rooms (docs/3d/tiles.md); do not edit.\n * hash of the tile's dots, what it is, how it stands, rows from its top to the foot, height of the whole thing, shines */\n${unique.join('\n')}\n`);
console.log(`${TARGET}: ${unique.length} tiles from ${rooms} rooms; ${split} left out, taken for different things in different places`);
