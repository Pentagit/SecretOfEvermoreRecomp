// What the map editor's decoder knows about a room, as text, for whoever tests or describes it (.agents/agents/map-3d-tester.md):
//   node tools/renderer/rooms/facts.mts <room> --from <everscript>                      layers, colours, floors, rims, currents, doors, where to look from
//   node tools/renderer/rooms/facts.mts <room> --heights <file> --from <everscript>     places where the mod's heights and those facts do not agree
// The heights lie beside every shot of the lab: out/renderer/lab/<lab>/runs/look-<place>/shot/<frame>-heights.bin
import { readFileSync } from 'node:fs';
import { openDecoder } from '../decoder.mts';
import { hex, loadRoom } from './room.mts';

const argv = process.argv.slice(2), option = (n: string): string | undefined => argv.includes(n) ? argv[argv.indexOf(n) + 1] : undefined;
if (!/^(0x)?[0-9a-f]{1,2}$/i.test(argv[0] ?? '')) { console.error('facts.mts <room> [--heights <file>] --from <everscript>'); process.exit(2); }
const id = parseInt(argv[0], 16), decoder = openDecoder(), { maps, rom } = decoder;
const raw = maps.applyObjectStates(rom, maps.decodeRoom(rom, id), {}), r = loadRoom(decoder, id);
const gw = r.w >> 2, gh = r.h >> 2, n = gw * gh, cellOf = (i: number): number => (i / gw >> 2) * r.cw + (i % gw >> 2);
const open = Uint8Array.from({ length: n }, (_, i) => r.open[(Math.floor(i / gw) * 4 + 2) * r.w + i % gw * 4 + 2]), front = Uint8Array.from({ length: n }, (_, i) => r.front[(Math.floor(i / gw) * 4 + 2) * r.w + i % gw * 4 + 2]);
const word = (i: number): number => raw.collisionWords[i / gw >> 2][i % gw >> 2];
const px = (i: number): string => `${i % gw * 4},${Math.floor(i / gw) * 4}`;

/** Connected nodes of equal value; what `f` gives -1 for is left out. */
function patches(f: (i: number) => number): { at: number[]; v: number }[] {
    const seen = new Uint8Array(n), out: { at: number[]; v: number }[] = [];
    for (let s = 0; s < n; s++) {
        const v = f(s);
        if (seen[s] || v < 0) continue;
        const at = [s];
        seen[s] = 1;
        for (let k = 0; k < at.length; k++) for (const [dx, dy] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) {
            const x = at[k] % gw + dx, y = Math.floor(at[k] / gw) + dy, t = y * gw + x;
            if (x >= 0 && y >= 0 && x < gw && y < gh && !seen[t] && f(t) === v) seen[t] = 1, at.push(t);
        }
        out.push({ at, v });
    }
    return out.sort((a, b) => b.at.length - a.at.length);
}

function box(at: number[]): string {
    const xs = at.map(i => i % gw), ys = at.map(i => Math.floor(i / gw)), min = (a: number[]): number => a.reduce((p, q) => Math.min(p, q)), max = (a: number[]): number => a.reduce((p, q) => Math.max(p, q));
    return `x ${min(xs) * 4}-${max(xs) * 4 + 4}, y ${min(ys) * 4}-${max(ys) * 4 + 4}`;
}

function facts(): void {
    const words: { one: number; two: number }[] = Array.from({ length: r.cw * r.ch }, (_, c) => ({ one: raw.layer1VramWords[Math.floor(c / r.cw)][c % r.cw], two: raw.layer2VramWords[Math.floor(c / r.cw)][c % r.cw] }));
    console.log(`room ${hex(id)}: ${r.w} x ${r.h} pixels, colour math ${raw.header.colorMath.toString(16)}, effect ${raw.header.effectVariant}, ${raw.objects.length} objects, planes ${raw.elevationPlanes?.join(' ') || 'none'}`);
    console.log('\nPALETTES: an artist paints one material with one palette. Mostly open: ground. Mostly blocked and tall: wall. On BG1: rims, tops, things, canopy.');
    for (let p = 0; p < 8; p++) for (const layer of [2, 1] as const) {
        const cells = words.flatMap((w, c) => ((layer === 1 ? w.one : w.two) >> 10 & 7) === p && (layer === 1 ? r.key1 : r.key2)[c] >= 0 ? [c] : []);
        if (!cells.length) continue;
        const free = cells.filter(c => !(maps.passability(raw.collisionWords[Math.floor(c / r.cw)][c % r.cw], maps.tilePlane(raw.collisionWords[Math.floor(c / r.cw)][c % r.cw])) === 15)).length, high = cells.filter(c => (layer === 1 ? words[c].one : words[c].two) & 0x2000).length;
        const c = cells[cells.length >> 1];
        console.log(`  ${p} on BG${layer}: ${cells.length} cells, ${Math.round(free * 100 / cells.length)} % open, ${Math.round(high * 100 / cells.length)} % drawn over people, ${cells.filter(k => r.animated[k] & (layer === 1 ? 1 : 2)).length} moving; e.g. ${c % r.cw * 16},${Math.floor(c / r.cw) * 16}`);
    }
    const rim = (i: number): boolean => front[i] > 0 && (word(i) & 0x1040) !== 0x1000;
    const floors = patches(i => open[i] && !rim(i) ? 1 : -1).filter(p => p.at.length > 30);
    console.log('\nFLOORS one can walk on, apart from each other (another height, or only reached through a door or under a rim):');
    for (const f of floors.slice(0, 24)) console.log(`  ${f.at.length * 16} px² ${box(f.at)}; stands on it: ${px(f.at[f.at.length >> 1])}`);
    const stairs = patches(i => open[i] && r.stairs[cellOf(i)] ? r.stairs[cellOf(i)] : -1), kinds = ['', 'rise to the right', 'rise to the left', 'up the picture'];
    console.log(`\nSTAIRS (the only slopes the game itself knows): ${stairs.map(s => `${kinds[s.v]} ${box(s.at)}`).join('; ') || 'none. A slope one walks on is then only painted, or wrong'}`);
    const rims = patches(i => open[i] && rim(i) ? 1 : -1).filter(p => p.at.length > 12);
    console.log(`\nRIMS (one walks behind what is drawn here: the edge of a higher floor, a roof, a canopy): ${rims.slice(0, 20).map(s => box(s.at)).join('; ') || 'none'}`);
    const flows = patches(i => word(i) & 0x2000 && (word(i) & 15) >= 8 ? word(i) & 15 : -1), ways = ['north', 'north-east', 'east', 'south-east', 'north-west', 'west', 'south-west', 'south'];
    if (flows.length) console.log(`\nCURRENTS carry people 2 pixels a frame, and what is painted there should visibly run the same way: ${flows.slice(0, 20).map(s => `${ways[s.v - 8]} ${box(s.at)}`).join('; ')}${flows.length > 20 ? ` and ${flows.length - 20} more` : ''}`);
    const moving = patches(i => r.animated[cellOf(i)] ? r.animated[cellOf(i)] : -1);
    if (moving.length) console.log(`\nMOVING PICTURES (water, lava, fire, machines; 1 BG1, 2 BG2): ${moving.slice(0, 16).map(s => `${s.v}: ${box(s.at)}`).join('; ')}`);
    const door = (t: { x1: number; y1: number; x2: number; y2: number }): string => `${(t.x1 - raw.header.originX) * 16},${(t.y1 - raw.header.originY) * 16}`;
    console.log(`\nSTEP-ON places (doors, cave mouths: a doorway must be an opening one can walk into): ${raw.triggers.stepOn.map(door).join('  ') || 'none'}`);
    console.log(`B-BUTTON places (signs, chests, people, levers): ${(raw.triggers.bTrigger ?? raw.triggers.bButton)?.map?.(door).join('  ') || 'none'}`);
    // Screens that show every floor once: the greediest first.
    const left = new Set(floors.flatMap(f => f.at)), views: string[] = [];
    while (left.size > 60 && views.length < 24) {
        let best = 0, at = 0, shown: number[] = [];
        for (const i of [...left].filter((_, k) => k % 37 === 0)) {
            const x = i % gw, y = Math.floor(i / gw), sees: number[] = [];
            for (let b = Math.max(0, y - 22); b < Math.min(gh, y + 22); b++) for (let a = Math.max(0, x - 28); a < Math.min(gw, x + 28); a++) if (left.has(b * gw + a)) sees.push(b * gw + a);
            if (sees.length > best) best = sees.length, at = i, shown = sees;
        }
        if (!best) break;
        views.push(`${hex(id)}@${at % gw * 4},${Math.floor(at / gw) * 4}`);
        for (const i of shown) left.delete(i);
    }
    console.log(`\nLOOK FROM (each floor on some screen): ${views.join(' ')}`);
}

function suspects(file: string): void {
    const b = readFileSync(file);
    if (b.readInt32LE(0) !== gw || b.readInt32LE(4) !== gh) { console.error(`${file}: heights of another room`); process.exit(1); }
    const f = (k: number, i: number): number => b.readFloatLE(8 + (k * n + i) * 4), low = (i: number): number => f(0, i), seen = (i: number): number => front[i] ? f(1, i) : f(0, i);
    const say = (title: string, list: { at: number[] }[], more: (at: number[]) => string): void => {
        const big = list.filter(p => p.at.length >= 6);
        console.log(`\n${title}: ${big.length ? '' : 'none'}`);
        for (const p of big.slice(0, 12)) console.log(`  ${box(p.at)}  ${more(p.at)}`);
        if (big.length > 12) console.log(`  and ${big.length - 12} more`);
    };
    const range = (at: number[]): string => { const h = at.map(seen).sort((p, q) => p - q); return `heights ${h[0].toFixed(0)}..${h[h.length - 1].toFixed(0)}`; };
    const beside = (i: number): number[] => [i % gw ? i - 1 : i, i % gw + 1 < gw ? i + 1 : i, i >= gw ? i - gw : i, i + gw < n ? i + gw : i];
    console.log(`room ${hex(id)}: hints, no verdicts. Look at each place before you call it a bug.`);
    say('A FLOOR THAT IS NOT LEVEL although no stairs are there (a painted ramp is right)', patches(i => open[i] && !front[i] && !r.stairs[cellOf(i)] && beside(i).some(k => open[k] && !front[k] && Math.abs(low(k) - low(i)) > 1) ? 1 : -1), range);
    say('A HILL: blocked ground that rises softly on its side, where a wall would stand upright', patches(i => !open[i] && !front[i] && [-1, 1].some(d => { const k = i + d; return i % gw + d >= 0 && i % gw + d < gw && !open[k] && !front[k] && Math.abs(low(k) - low(i)) > 1 && Math.abs(low(k) - low(i)) < 4; }) ? 1 : -1), range);
    say('A SPIKE: far higher or lower than all four beside it', patches(i => i >= gw && i + gw < n && i % gw && i % gw + 1 < gw && (beside(i).every(k => seen(i) - seen(k) > 12) || beside(i).every(k => seen(k) - seen(i) > 12)) ? 1 : -1).map(p => ({ at: p.at.length < 6 ? Array.from({ length: 6 }, () => p.at[0]) : p.at })), range);
    // The same drawing at quite different heights: one of them is wrong, or it is a tall wall.
    const byKey = new Map<number, number[]>();
    for (let c = 0; c < r.cw * r.ch; c++) if (r.key2[c] >= 0 && r.key1[c] < 0) { const i = (Math.floor(c / r.cw) * 4 + 2) * gw + c % r.cw * 4 + 2; if (!open[i]) byKey.set(r.key2[c], [...(byKey.get(r.key2[c]) ?? []), i]); }
    const odd = [...byKey.values()].filter(l => l.length >= 6).map(l => ({ l, h: l.map(low).sort((p, q) => p - q) })).filter(({ h }) => h[h.length - 1] - h[0] > 40).sort((p, q) => q.l.length - p.l.length);
    console.log(`\nONE BLOCKED DRAWING AT MANY HEIGHTS (liquid, crust or rubble that should be level): ${odd.length ? '' : 'none'}`);
    for (const { l, h } of odd.slice(0, 8)) console.log(`  ${l.length} times, ${h[0].toFixed(0)}..${h[h.length - 1].toFixed(0)}: lowest ${px(l.reduce((p, q) => low(p) <= low(q) ? p : q))}, highest ${px(l.reduce((p, q) => low(p) >= low(q) ? p : q))}`);
}

const file = option('--heights');
if (file) suspects(file); else facts();
