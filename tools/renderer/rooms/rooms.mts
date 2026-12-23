// Rooms as 3D models, room by room (docs/3d/pipeline.md):
//   node tools/renderer/rooms/rooms.mts look <room> --from <everscript>    what the room is made of: pictures and a list
//   node tools/renderer/rooms/rooms.mts build <room> --from <everscript>   model from things.json and shape.json: checks and pictures
//   node tools/renderer/rooms/rooms.mts zoom <room> <x,y,w,h> --from <everscript>   one place, large: picture, classes, ground, both layers
//   node tools/renderer/rooms/rooms.mts status                             where every room stands
//   node tools/renderer/rooms/rooms.mts archive <topic> [room ...]         keep the review pictures, dated
// Everything is written to out/renderer/rooms/<room>/. It holds the game's art and traces of its maps: never commit it.
import { spawn } from 'node:child_process';
import { copyFileSync, existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { openDecoder } from '../decoder.mts';
import { colourAt, drawModel, frame, heightColour, panel, playerView, sections, sideView, text, tile } from './draw.mts';
import type { Rgb } from './draw.mts';
import { hex, loadRoom } from './room.mts';
import type { Pic, Room } from './room.mts';
import { CLASSES, buildModel, candidates, findTiles, lint, tilesOf } from './shape.mts';
import type { Class, ShapeFile, Thing, ThingsFile } from './shape.mts';

const OUT = resolve(import.meta.dirname, '../../../out/renderer');
const [command, ...rest] = process.argv.slice(2);
const names = rest.filter((a, i) => !a.startsWith('--') && rest[i - 1] !== '--from');
const folder = (id: string): string => join(OUT, 'rooms', id);
const json = <T,>(file: string): T | null => existsSync(file) ? JSON.parse(readFileSync(file, 'utf8')) as T : null;

/** Several rooms: a process each, at most four at once (the owner's Mac has no fan); each room's report in one piece. */
async function several(): Promise<void> {
    const queue = [...names], from = rest.includes('--from') ? ['--from', rest[rest.indexOf('--from') + 1]] : [];
    await Promise.all(Array.from({ length: Math.min(4, queue.length) }, async () => {
        for (let name; (name = queue.shift());) await new Promise<void>(done => {
            const child = spawn(process.execPath, [import.meta.filename, command, name!, ...from]), said: Buffer[] = [];
            child.stdout.on('data', d => said.push(d)); child.stderr.on('data', d => said.push(d));
            child.on('close', code => { console.log(`== ${name}${code ? ` FAILED (${code})` : ''}\n${Buffer.concat(said)}`); if (code) process.exitCode = 1; done(); });
        });
    }));
}

const COLOUR: Partial<Record<Class, Rgb>> = { canopy: [90, 230, 90], fixture: [90, 150, 255], decoration: [255, 160, 50], sprite: [255, 90, 210] };

interface Known { room: string; thing: Thing; layer: 1 | 2; x: number; y: number; cells: [number, number, number][] }

if (command === 'status') status();
else if (command === 'archive') archive(names[0], names.slice(1));
else if (command === 'zoom') zoom(names[0], names[1]);
else if ((command === 'look' || command === 'build') && names.length > 1) await several();
else if (command === 'look' || command === 'build') {
    const decoder = openDecoder();
    for (const name of names) {
        const id = hex(parseInt(name, 16)), r = loadRoom(decoder, parseInt(name, 16));
        mkdirSync(folder(id), { recursive: true });
        const save = (file: string, p: Pic): string => { const f = join(folder(id), file); writeFileSync(f, decoder.encodePng(p.width, p.height, p.data)); return f; };
        (command === 'look' ? look : build)(r, id, save);
    }
} else { console.error('rooms.mts look|build|zoom|status|archive (see the head of this file)'); process.exit(2); }

function look(r: Room, id: string, save: (f: string, p: Pic) => string): void {
    const list = candidates(r), groups = new Map<string, typeof list>();
    for (const c of list) groups.set(c.key, [...(groups.get(c.key) ?? []), c]);
    const label = new Map([...groups.values()].flatMap((g, n) => g.map(c => [c, `C${n + 1}`] as const)));
    console.log(`room ${id}: ${r.w} x ${r.h} pixels, ${r.cw} x ${r.ch} cells`);
    for (const s of sections(r)) {
        const shapeOf = (i: number): Rgb => {
            const c = colourAt(r.picture.data, i) ?? [0, 0, 0], cell = (i / r.w >> 4) * r.cw + (i % r.w >> 4), g = (c[0] + c[1] + c[2]) / 3;
            const tint: Rgb = r.liquid[cell] ? [0, 200, 220] : r.open[i] ? (r.stairs[cell] ? [255, 212, 0] : heightColour(r.level[i])) : [200, 50, 45];
            return tint.map(v => v * 0.45 + g * 0.55) as Rgb;
        };
        const zoom = 2, facts = panel(r, s, zoom, 'WHERE ONE CAN STAND = BLUE.. BY LEVEL  BLOCKED = RED  STAIRS = YELLOW  LIQUID = CYAN  MOVING TILES = PINK', shapeOf);
        const at = (x: number, y: number): [number, number] => [26 + (x - s.x) * zoom, 26 + (y - s.y) * zoom];
        for (let cy = s.y >> 4; cy < s.y + s.h >> 4; cy++) for (let cx = s.x >> 4; cx < s.x + s.w >> 4; cx++) if (r.animated[cy * r.cw + cx] && !r.liquid[cy * r.cw + cx]) frame(facts, ...at(cx * 16, cy * 16), 32, 32, [255, 90, 200]);
        for (const [c, name] of label) if (c.x >= s.x && c.y >= s.y && c.x < s.x + s.w && c.y < s.y + s.h) { frame(facts, ...at(c.x, c.y), c.w * zoom, c.h * zoom, [255, 255, 255]); text(facts, ...at(c.x, c.y), name, [255, 255, 255], 1); }
        console.log(save(`look-${s.name}.png`, tile([
            [panel(r, s, zoom, 'THE PICTURE', i => colourAt(r.picture.data, i), true, 1.3), facts],
            [panel(r, s, zoom, 'BG2 ALONE (MAGENTA = NOT PAINTED)', i => r.bg2.data[i * 4 + 3] ? colourAt(r.under.data, i) : null, true, 1.3), panel(r, s, zoom, 'BG1 ALONE', i => colourAt(r.bg1.data, i), true, 1.3)],
        ])), `x ${s.x}..${s.x + s.w}, y ${s.y}..${s.y + s.h}`);
    }
    if (sections(r).length > 1) console.log(save('look-whole.png', panel(r, { name: '', x: 0, y: 0, w: r.w, h: r.h }, 1, 'WHOLE ROOM', i => colourAt(r.picture.data, i), true, 1.3)));
    console.log('\nBG1 pieces (one drawing repeated is one line): name, size, places x,y');
    [...groups.values()].slice(0, 70).forEach((g, n) => console.log(`C${n + 1}  ${g[0].w}x${g[0].h}  ${g[0].blocked ? 'blocks' : 'walk-through'}${g[0].moves ? '  MOVES' : ''}  at ${g.slice(0, 12).map(c => `${c.x},${c.y}`).join('  ')}${g.length > 12 ? `  +${g.length - 12}` : ''}`));
    const found = known(id).flatMap(k => findTiles(r, k.layer, k.cells).map(p => ({ k, p })));
    const byThing = new Map<Known, [number, number][]>();
    for (const { k, p } of found) byThing.set(k, [...(byThing.get(k) ?? []), [(p[0] - k.x) * 16, (p[1] - k.y) * 16]]);
    if (byThing.size) console.log('\nKnown from other rooms (ready to paste; check it):');
    for (const [k, at] of byThing) {
        const [[dx, dy], ...more] = at, t = k.thing, move = (q: [number, number][]): [number, number][] => q.map(([x, y]) => [x + dx, y + dy]);
        const { base, repeat, behind, ...rest } = t;
        console.log(JSON.stringify({ ...rest, ...(t.at ? { at: [t.at[0] + dx, t.at[1] + dy, t.at[2], t.at[3]] } : {}), ...(t.poly ? { poly: move(t.poly) } : {}), ...(t.like ? { like: [t.like[0] + dx, t.like[1] + dy, t.like[2], t.like[3]] } : {}),
            ...(t.not ? { not: t.not.map(q => [q[0] + dx, q[1] + dy, q[2], q[3]]) } : {}), ...(t.foot === undefined ? {} : { foot: t.foot + dy }), ...(more.length ? { repeat: true } : {}) }));
    }
}

/** Things other rooms already describe, each drawing once. */
function known(but: string): Known[] {
    const root = join(OUT, 'rooms'), seen = new Set<string>(), out: Known[] = [];
    if (existsSync(root)) for (const id of readdirSync(root).sort()) for (const k of id === but ? [] : json<Known[]>(join(root, id, 'library.json')) ?? []) {
        const key = JSON.stringify([k.layer, k.cells]);
        if (!seen.has(key)) { seen.add(key); out.push(k); }
    }
    return out;
}

function zoom(name: string, where: string): void {
    const decoder = openDecoder(), id = hex(parseInt(name, 16)), r = loadRoom(decoder, parseInt(name, 16)), [x, y, w, h] = where.split(',').map(Number);
    const s = { name: '', x: Math.max(0, x), y: Math.max(0, y), w: Math.min(w, r.w - x), h: Math.min(h, r.h - y) }, by = Math.max(1, Math.min(8, Math.floor(480 / Math.max(w, h))));
    const m = buildModel(r, json<ThingsFile>(join(folder(id), 'things.json')), json<ShapeFile>(join(folder(id), 'shape.json')));
    const view = (title: string, at: (i: number) => Rgb | null): Pic => panel(r, s, by, title, at, true, 1.35), grey: Rgb = [70, 70, 86];
    const p = tile([[view('PICTURE', i => colourAt(r.picture.data, i)), view('THINGS', i => m.owner[i] < 0 ? grey : colourAt(r.picture.data, i)), view('GROUND', i => colourAt(m.plate, i))],
        [view('BG1', i => colourAt(r.bg1.data, i)), view('BG2', i => r.bg2.data[i * 4 + 3] ? colourAt(r.under.data, i) : null)]]);
    mkdirSync(folder(id), { recursive: true });
    const f = join(folder(id), `zoom-${s.x}-${s.y}.png`);
    writeFileSync(f, decoder.encodePng(p.width, p.height, p.data)); console.log(f);
}

function build(r: Room, id: string, save: (f: string, p: Pic) => string): void {
    const things = json<ThingsFile>(join(folder(id), 'things.json')), shape = json<ShapeFile>(join(folder(id), 'shape.json'));
    if (!things && !shape) { console.error(`${id}: neither things.json nor shape.json in ${folder(id)}`); process.exitCode = 1; return; }
    const m = buildModel(r, things, shape), { faults, facts } = lint(r, m, shape);
    const lib: Known[] = [...(things?.things ?? []), ...(shape?.things ?? [])].map(t => ({ room: id, thing: t, ...tilesOf(r, t) })).filter(k => k.cells.length > 1 && k.cells.length < 200 && k.thing.class !== 'ground');
    writeFileSync(join(folder(id), 'library.json'), JSON.stringify(lib));
    writeFileSync(join(folder(id), 'check.json'), JSON.stringify({ faults, facts, things: things?.things.length ?? 0, shapes: shape?.shapes.length ?? 0 }, null, 1));
    const gain = 1.35, classOf = (i: number): Class => m.owner[i] < 0 ? 'ground' : m.placed[m.owner[i]].thing.class, art = (i: number): Rgb | null => colourAt(r.picture.data, i);
    // The separation itself: one picture per class, as large as the room, transparent where the class is not. Ground is the plate.
    // A thing on BG2 keeps the dots something on BG1 covers.
    for (const c of CLASSES) {
        const data = c === 'ground' ? m.plate : Uint8Array.from(r.picture.data);
        if (c !== 'ground') for (let i = 0; i < r.w * r.h; i++) if (classOf(i) !== c) data[i * 4 + 3] = 0;
        for (const p of m.placed) if (p.thing.class === c) for (const i of p.hidden) if (!data[i * 4 + 3]) data.set(r.under.data.subarray(i * 4, i * 4 + 4), i * 4);
        save(`layer-${c}.png`, { width: r.w, height: r.h, data });
    }
    const grey: Rgb = [70, 70, 86], only = (...c: Class[]) => (i: number): Rgb | null => c.includes(classOf(i)) ? art(i) : grey;
    for (const s of sections(r)) {
        const zoom = s.w <= 384 ? 2 : 1, whole = panel(r, s, zoom, 'BY CLASS: CANOPY GREEN  GROUND PLAIN  FIXTURE BLUE  DECORATION ORANGE  SPRITE PINK', i => {
            const c = art(i) ?? [0, 0, 0], k = COLOUR[classOf(i)], g = (c[0] + c[1] + c[2]) / 3 * gain;
            return k ? k.map(v => v * (0.3 + g / 300)) as Rgb : c.map(v => v * gain) as Rgb;
        });
        console.log(save(`classes-${s.name}.png`, tile([
            [panel(r, s, zoom, `ROOM ${id} THE PICTURE`, art, true, gain), whole],
            [panel(r, s, zoom, 'GROUND: EVERYTHING ELSE CARRIED AWAY', i => colourAt(m.plate, i), false, gain), panel(r, s, zoom, 'CANOPY AND FIXTURES', only('canopy', 'fixture'), false, gain)],
            [panel(r, s, zoom, 'DECORATION', only('decoration'), false, gain), panel(r, s, zoom, 'SPRITES', only('sprite'), false, gain)],
        ])));
    }
    for (const s of sections(r)) {
        const heights = panel(r, s, 1, 'HEIGHT OF THE PLATE: BLUE 0 .. GREEN 64 .. RED 144', i => {
            const c = colourAt(m.plate, i) ?? [0, 0, 0], g = (c[0] + c[1] + c[2]) / 765, k = i + 1 < r.w * r.h && Math.abs(m.ground[i] - m.ground[i + 1]) > 3 ? 0.3 : 0.55 + g;
            return heightColour(m.ground[i]).map(v => v * k) as Rgb;
        }, false);
        for (let y = Math.ceil(s.y / 48) * 48 + 24; y < s.y + s.h; y += 48) for (let x = Math.ceil(s.x / 48) * 48 + 24; x < s.x + s.w - 12; x += 48) text(heights, 26 + x - s.x, 26 + y - s.y, m.ground[y * r.w + x].toFixed(0), [255, 255, 255], 1);
        const cut = panel(r, s, 1, 'THINGS ALONE  (FRAME = CLASS)', i => m.owner[i] < 0 ? [70, 70, 86] : colourAt(r.picture.data, i), false, gain);
        for (const p of m.placed) if (p.mask.length) {
            let x0 = r.w, y0 = r.h, x1 = 0;
            for (const i of p.mask) { x0 = Math.min(x0, i % r.w); x1 = Math.max(x1, i % r.w); y0 = Math.min(y0, i / r.w | 0); }
            if (x0 < s.x || y0 < s.y || x0 >= s.x + s.w || y0 >= s.y + s.h) continue;
            const c: Rgb = COLOUR[p.thing.class] ?? [160, 160, 180];
            frame(cut, 26 + x0 - s.x, 26 + y0 - s.y, x1 - x0 + 1, p.foot - y0, c);
        }
        const W = s.w + 26, H = s.h + 26, side = (yaw: number, title: string): Pic => { const p = drawModel(r, m, s, sideView(s, yaw, 38, 0.82, W, H), W, H, -Infinity, gain); text(p, 4, 4, title, [120, 220, 255], 1); return p; };
        if (shape) console.log(save(`model-${s.name}.png`, tile([
            [panel(r, s, 1, `ROOM ${id} THE PICTURE`, i => colourAt(r.picture.data, i), false, gain), panel(r, s, 1, 'THE PLATE: THINGS CARRIED AWAY', i => colourAt(m.plate, i), false, gain), cut],
            [heights, side(28, 'THE MODEL FROM THE SIDE (A)'), side(-28, 'THE MODEL FROM THE SIDE (B)')],
        ])));
    }
    // What a player would see: a screen's worth, large, looked at from the west and from the east of it.
    const mid = busiest(r, m.owner), screen = (dx: number): Pic => { const p = drawModel(r, m, { name: '', ...clip(r, mid) }, playerView(mid[0] + dx, mid[1], 600, 3, 768, 672), 768, 672, 220, gain); text(p, 4, 4, `PLAYER ${dx < 0 ? 'FROM THE WEST' : 'FROM THE EAST'}, SCREEN AROUND ${mid[0]},${mid[1]}`, [120, 220, 255], 2); return p; };
    if (shape) console.log(save('player.png', tile([[screen(-48), screen(48)]])));
    console.log(faults.length ? `\nFAULTS\n- ${faults.join('\n- ')}` : '\nno faults a machine can see', `\n\nfacts\n- ${facts.join('\n- ')}`);
}

function clip(r: Room, [x, y]: [number, number]): { x: number; y: number; w: number; h: number } {
    const x0 = Math.max(0, x - 220), y0 = Math.max(0, y - 220);
    return { x: x0, y: y0, w: Math.min(r.w, x + 220) - x0, h: Math.min(r.h, y + 260) - y0 };
}

/** The screen with the most to see: the most different things and walkable ground. */
function busiest(r: Room, owner: Int32Array): [number, number] {
    let best = -1, at: [number, number] = [Math.min(128, r.w >> 1), Math.min(112, r.h >> 1)];
    for (let y = Math.min(112, r.h >> 1); y <= Math.max(r.h - 112, r.h >> 1); y += 48) for (let x = Math.min(128, r.w >> 1); x <= Math.max(r.w - 128, r.w >> 1); x += 48) {
        const seen = new Set<number>(); let open = 0;
        for (let j = Math.max(0, y - 112); j < Math.min(r.h, y + 112); j += 4) for (let i = Math.max(0, x - 128); i < Math.min(r.w, x + 128); i += 4) { seen.add(owner[j * r.w + i]); open += r.open[j * r.w + i]; }
        const v = seen.size * 100 + Math.min(open, 1400);
        if (v > best) { best = v; at = [x, y]; }
    }
    return at;
}

function rooms(): string[] { return existsSync(join(OUT, 'rooms')) ? readdirSync(join(OUT, 'rooms')).filter(d => /^[0-9a-f]{2}$/.test(d)).sort() : []; }

function status(): void {
    const tally = { separated: 0, modelled: 0, judged: 0, passed: 0 };
    for (const id of rooms()) {
        const dir = folder(id), check = json<{ faults: string[]; things: number; shapes: number }>(join(dir, 'check.json')), v = json<{ pass: boolean; scores: Record<string, number>; faults: unknown[] }>(join(dir, 'verdict.json'));
        const has = (f: string): boolean => existsSync(join(dir, f));
        tally.separated += +has('things.json'); tally.modelled += +has('shape.json'); tally.judged += +!!v; tally.passed += +!!v?.pass;
        console.log(`${id}  ${has('things.json') ? `${check?.things ?? '?'} things` : 'no things'}  ${has('shape.json') ? `${check?.shapes ?? '?'} shapes, ${check?.faults.length ?? '?'} machine faults` : 'no shape'}  ${v ? `${v.pass ? 'PASS' : 'fail'} ${Object.entries(v.scores).map(([k, n]) => `${k} ${n}`).join(', ')}` : 'not judged'}`);
    }
    console.log(JSON.stringify(tally));
}

function archive(topic: string | undefined, which: string[]): void {
    if (!topic || !/^[\w-]+$/.test(topic)) { console.error('archive <topic> [room ...]'); process.exitCode = 2; return; }
    const day = new Date().toLocaleDateString('sv'), to = join(OUT, 'archive', `${day}-${topic}`, 'steps');
    mkdirSync(to, { recursive: true });
    let n = Math.max(0, ...readdirSync(to).map(f => parseInt(f, 10) || 0));
    for (const id of which.length ? which : rooms()) for (const f of readdirSync(folder(id)).filter(f => /^(classes-|model-|player).*\.png$/.test(f))) copyFileSync(join(folder(id), f), join(to, `${String(++n).padStart(3, '0')}-${id}-${f}`));
    console.log(`${to}: ${n} pictures`);
}
