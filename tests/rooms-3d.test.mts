// The shape language of docs/3d on a made-up room: dots go to the right thing, the plate has no hole, heights follow the
// rules, and the checks find what is wrong. No ROM. Run: node tests/rooms-3d.test.mts
import assert from 'node:assert';
import type { Room } from '../tools/renderer/rooms/room.mts';
import { doorScript, emptyRoomRom, place, standScript } from '../tools/renderer/lab.mts';
import { faults, parse, picture, shade } from '../tools/renderer/heights.mts';
import { buildModel, lint } from '../tools/renderer/rooms/shape.mts';
import type { Shape, ShapeFile, Thing, ThingsFile } from '../tools/renderer/rooms/shape.mts';

let failed = 0;
function test(name: string, fn: () => void): void { try { fn(); console.log(`ok   ${name}`); } catch (e) { failed++; console.error(`FAIL ${name}\n     ${(e as Error).message}`); } }

/** 8 x 6 cells: a wall on top (rows 0..47), floor below. BG1 has the same post twice; BG2 a stone at (96, 64). */
function room(): Room {
    const cw = 8, ch = 6, w = cw * 16, h = ch * 16, n = w * h;
    const pic = () => ({ width: w, height: h, data: new Uint8Array(n * 4) });
    const bg1 = pic(), bg2 = pic(), picture = pic(), front = new Uint8Array(n), open = new Uint8Array(n);
    const key1 = new Int32Array(cw * ch).fill(-1), key2 = new Int32Array(cw * ch).fill(4);
    for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
        const i = y * w + x, stone = x >= 100 && x < 108 && y >= 68 && y < 76, post = (x >= 20 && x < 28 || x >= 68 && x < 76) && y >= 52 && y < 76;
        open[i] = y >= 48 ? 1 : 0;
        bg2.data.set(stone ? [200, 200, 200, 255] : y < 48 ? [90, 60, 60, 255] : [60, 120 + (x & 15), 60, 255], i * 4);
        if (post) { bg1.data.set([250, 10, 10, 255], i * 4); front[i] = 1; key1[(y >> 4) * cw + (x >> 4)] = 40 + (y >> 4); }
        picture.data.set((post ? bg1 : bg2).data.subarray(i * 4, i * 4 + 4), i * 4);
    }
    return { id: 0, w, h, cw, ch, picture, under: bg2, bg1, bg2, front, open, key1, key2, stairs: new Uint8Array(cw * ch), animated: new Uint8Array(cw * ch),
        liquid: new Uint8Array(cw * ch), level: new Float32Array(n), rise: new Float32Array(n) };
}
const r = room(), at = (x: number, y: number): number => y * r.w + x;
const things = (...t: Partial<Thing>[]): ThingsFile => ({ room: '00', things: t.map((q, n) => ({ id: `t${n}`, what: '', layers: '1', class: 'decoration', form: 'card', ...q }) as Thing), fills: [] });
const shape = (...s: Partial<Shape>[]): ShapeFile => ({ room: '00', shapes: s.map((q, n) => ({ id: `s${n}`, ...q }) as Shape) });
const FLOOR: Partial<Shape> = { kind: 'floor', at: [0, 0, 128, 96], h: 0 }, WALL: Partial<Shape> = { kind: 'wall', foot: [[0, 48], [128, 48]], height: 48 };

test('a thing on BG1 is found again by its tiles and leaves the floor behind', () => {
    const m = buildModel(r, things({ at: [16, 48, 16, 32], repeat: true }), shape(FLOOR, WALL));
    assert.deepEqual(m.placed.map(p => [p.dx, p.mask.length, p.foot]), [[0, 192, 76], [48, 192, 76]]);
    assert.deepEqual([...m.plate.subarray(at(22, 60) * 4, at(22, 60) * 4 + 3)], [60, 126, 60]);
    assert.equal(m.over[at(22, 75)], 0.5); assert.equal(m.over[at(22, 52)], 23.5);
});
test('a thing on BG2 gives up only the dots that are not floor', () => {
    const t = things({ at: [96, 64, 16, 16], layers: '2' });
    t.fills = [{ to: [96, 64, 16, 16], from: [80, 64] }];
    const m = buildModel(r, t, null);
    assert.equal(m.placed[0].mask.length, 64);
    assert.equal(m.plate[at(102, 70) * 4], 60);
});
test('a thing on BG2 keeps the dots a thing on BG1 covers, where clean ground was named', () => {
    const q = room(), rug = { id: 'rug', at: [16, 64, 16, 16], layers: '2', form: 'flat' } as Partial<Thing>, post = { id: 'post', at: [16, 48, 16, 32] } as Partial<Thing>;
    for (let y = 66; y < 78; y++) for (let x = 18; x < 30; x++) { const i = at(x, y) * 4; q.bg2.data.set([30, 30, 220, 255], i); if (!q.front[i / 4]) q.picture.data.set([30, 30, 220, 255], i); }
    const hidden = (t: Partial<Thing>): number => buildModel(q, things(t, post), null).placed[0].hidden.length;
    assert.equal(hidden({ ...rug, behind: [32, 64] }), 8 * 10);
    assert.equal(hidden(rug), 0);
});
test('ground on BG1 has to be named; then it stays', () => {
    const post = { at: [16, 48, 16, 32] as [number, number, number, number] };
    assert.match(lint(r, buildModel(r, things(post), null), null).faults.join(), /no entry speaks for/);
    const m = buildModel(r, things(post, { class: 'ground', at: [64, 48, 16, 32] }), null);
    assert.ok(!lint(r, m, null).faults.join().includes('no entry'));
    assert.equal(m.owner[at(70, 60)], -1); assert.equal(m.plate[at(70, 60) * 4], 250);
});
test('water lies on a bed; a sample picks cells by their graphic', () => {
    const m = buildModel(r, things({ class: 'fixture', form: 'water', layers: '2', at: [0, 80, 32, 16] }), shape(FLOOR));
    assert.deepEqual([m.over[at(5, 90)], m.ground[at(5, 90)]], [0, -16]);
    const picked = buildModel(r, things({ at: [0, 48, 128, 32], like: [16, 48, 16, 16] }), null);
    assert.equal(picked.placed[0].mask.length, 2 * 8 * 12);
});
test('the bed of water goes on under what stands in it, and does not show it', () => {
    const m = buildModel(r, things({ class: 'fixture', form: 'water', layers: '2', at: [16, 48, 16, 32] }, { at: [16, 48, 16, 32] }), shape(FLOOR));
    assert.equal(m.ground[at(22, 60)], m.ground[at(17, 60)]);
    assert.deepEqual([...m.plate.subarray(at(22, 60) * 4, at(22, 60) * 4 + 3)], [21, 44, 21]);
});
test('heights: a wall climbs a dot per row, a ramp is straight, a box has a level top', () => {
    const m = buildModel(r, things({ at: [16, 48, 16, 32], form: 'box', deep: 8 }), shape(FLOOR, WALL, { kind: 'ramp', at: [0, 80, 16, 16], a: [0, 0, 0], b: [16, 0, 16] }));
    assert.equal(m.ground[at(60, 47)], 1); assert.equal(m.ground[at(60, 0)], 48); assert.equal(m.ground[at(60, 48)], 0);
    assert.equal(m.ground[at(8, 90)], 8.5);
    assert.equal(m.over[at(22, 53)], m.over[at(22, 59)]);
});
test('the checks: a good room has no fault; a ledge without a wall and a step in the floor are found', () => {
    assert.deepEqual(lint(r, buildModel(r, things({ at: [16, 48, 16, 32], repeat: true }), shape(FLOOR, WALL)), shape(FLOOR, WALL)).faults, []);
    const ledge = shape(FLOOR, { kind: 'floor', at: [0, 0, 128, 48], h: 40 }), step = shape(FLOOR, WALL, { kind: 'floor', at: [64, 48, 64, 48], h: 20 });
    assert.match(lint(r, buildModel(r, null, ledge), ledge).faults.join(), /no wall drawn/);
    assert.match(lint(r, buildModel(r, null, step), step).faults.join(), /a jump in height/);
});
test('a mistake in a file is named, not swallowed', () => {
    const m = buildModel(r, things({ id: 'ghost', at: [48, 80, 16, 16] }), shape({ id: 'bad', kind: 'wall' }));
    assert.match(m.errors.join('\n'), /ghost.*no dots[\s\S]*bad.*needs "foot"/);
});
test('the lab: a place is read, the Boy is put there, a door script takes the last free slot', () => {
    assert.deepEqual(place('0x6@430,960'), { room: '06', x: 430, y: 960, name: '06-430-960' });
    assert.throws(() => place('hut'), /a room in hex/);
    assert.match(standScript({ x: 430, y: 960 }, 280), /pokefor 4ea3 ae01 3\npokefor 4ea5 c003 3/);
    const wram = new Uint8Array(0x20000), last = 0x28FC + 79 * 19;
    wram[last + 3] = 1, wram[0x86] = 4;                                  /* the last slot is taken, two scripts run */
    const text = doorScript(wram, 0x96BF64);
    assert.match(text, new RegExp(`poke ${(last - 79).toString(16)} 64bf960200`));
    assert.match(text, /poke 2f2c 8a2e0000\npoke 86 0600/);
});
test('the lab: an empty room only fades in, and the teleport stands behind it', () => {
    const rom = Buffer.alloc(0x300000), pointer = 0x12801B;
    rom.writeUIntLE(0x18123, pointer, 3);                                /* packed: bank 3, offset $0123 */
    const { rom: out, teleport } = emptyRoomRom(rom, 5, 128, 256);
    assert.equal(teleport, 0x958126);                                    /* room 5 has no script: it takes room 0's */
    assert.deepEqual([...out.subarray(0x158123, 0x15812C)], [0xA3, 0x36, 0, 0x22, 16, 32, 5, 0, 0]);
    assert.equal(rom[0x158123], 0, 'the ROM given stays as it was');
});
test('height maps: a dump is read, floors get their colours, what sticks out is found', () => {
    assert.deepEqual([0, 48, 96, 20, -30].map(h => shade(h, 48)), [0, 1, 2, 8, 30]);
    const w = 20, h = 20, n = w * h, dump = Buffer.alloc(8 + 20 * n);
    dump.writeInt32LE(w, 0), dump.writeInt32LE(h, 4);
    for (let i = 0; i < n; i++) dump[8 + 16 * n + i] = 1;                  /* open everywhere */
    const flat = parse(dump);
    assert.deepEqual([flat.w, flat.h, flat.high.length, flat.walk[n - 1]], [w, h, n, 1]);
    assert.deepEqual(faults(flat), []);
    for (const k of [0, 1, 2]) dump.writeFloatLE(48, 8 + 4 * (n * k + 10 * w + 10));       /* one spot stands up in the middle of the floor */
    const found = faults(parse(dump));
    assert.ok(found.some(f => Math.abs(f.x - 40) <= 4 && Math.abs(f.y - 40) <= 4), JSON.stringify(found));
    assert.equal(picture(flat, 48).toString('latin1', 1, 4), 'PNG');
});
process.exitCode = failed ? 1 : 0;
