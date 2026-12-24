// The room tour's checkboxes (its manifest) and its rooms (src/soe_room_tour.c) are the same rooms in the same acts and order.
// No ROM. Run: node tests/room-tour.test.mts
import assert from 'node:assert';
import { readFileSync } from 'node:fs';
import { join, resolve } from 'node:path';

const root = resolve(import.meta.dirname, '..'), read = (path: string): string => readFileSync(join(root, path), 'utf8');
const code = read('src/soe_room_tour.c'), manifest = read('mods/preloaded/packages/soe.practice.room_tour/1.0.0/manifest.toml');
const list = (name: string): string[] => code.match(new RegExp(`${name}\\[\\] = \\{([^}]*)\\}`))![1].match(/\w+/g)!;

const rooms = list('kRooms').map(r => r.slice(2).toLowerCase()), sizes = list('kActRooms').map(Number), want = ['shuffle'];
assert.equal(new Set(rooms).size, 127);
assert.equal(sizes.reduce((a, b) => a + b), 127);
let at = 0;
sizes.forEach((n, act) => { want.push(`act_${act}`, ...rooms.slice(at, at += n).map(r => `room_${r}`)); });

const options = manifest.split('[[option]]').slice(1).map(o => Object.fromEntries([...o.matchAll(/^(\w+) = "?(.*?)"?$/gm)].map(m => [m[1], m[2]])));
assert.deepEqual(options.map(o => o.id), want);
let act = '';
for (const o of options.slice(1)) {
    if (o.id.startsWith('act_')) act = o.group;
    else assert.ok(o.label.toLowerCase().endsWith(`(0x${o.id.slice(5)})`), o.label);
    assert.equal(o.group, act, o.id);
    assert.equal(o.default, 'true', o.id);
}
console.log('ok   127 rooms, each with its checkbox');
