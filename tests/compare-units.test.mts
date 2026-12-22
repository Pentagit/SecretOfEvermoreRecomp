// tools/compare's pure logic (diff.mts): the tracker finds the first diverging checkpoint whatever order the setups
// report in, and the byte differences name where two runs part. Recorded references read back as written. The committed
// replays hold input and settings only, nothing from a ROM. No ROM, no game.
// Run: node tests/compare-units.test.mts
import assert from 'node:assert';
import { mkdtempSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { Tracker, combined, byteDiff, runs, inOrder, ALL_RAM, REGION_SIZE, SOUND_FIELDS, SPC_SIDE, expectedKeys } from '../tools/compare/diff.mts';
import { generateMesenLua, harnessSettings, harnessHome } from '../tools/compare/mesen.mts';
import { summaryLine, type RunInfo } from '../tools/compare/report.mts';
import { parseArgs } from '../tools/compare/compare.mts';
import { nmiKey } from '../tools/compare/game.mts';
import { parseEvsmv, parseMesenMovie, zipNames, unzipText, writeZip, CHECKPOINT_FILE } from '../tools/compare/movie.mts';
import { inputFrom } from '../tools/compare/checkpoints.mts';
import { loadRecorded, saveRecorded } from '../tools/compare/recorded.mts';

const scratch = mkdtempSync(join(tmpdir(), 'compare-units-'));
let passed = 0, failed = 0;
function test(name: string, fn: () => void) {
    try { fn(); console.log('  ✓ ' + name); passed++; }
    catch (e) { console.error('  ✗ ' + name + '\n    ' + ((e as Error).stack || e)); failed++; }
}

/** WRAM and VRAM CRCs at a key; `bad` changes the WRAM one from that key on. */
const stream = (key: number, bad = Infinity) => [key < bad ? key * 7 : key * 7 + 1, key * 13];

test('combined hash changes with any region', () => {
    assert.notStrictEqual(combined([1, 2]), combined([1, 3]));
    assert.strictEqual(combined([5, 6]), combined([5, 6]));
});

test('first divergence with the reference first', () => {
    const t = new Tracker(1);
    for (let k = 60; k <= 600; k += 60) t.addRef(k, stream(k));
    const hits: number[] = [];
    for (let k = 60; k <= 600; k += 60) if (t.addTarget(0, k, stream(k, 300))) hits.push(k);
    assert.deepStrictEqual(hits, [300]);
    assert.deepStrictEqual(t.results[0].first, { lastGood: 240, key: 300, regions: [0] });
    assert.strictEqual(t.results[0].differing, 6);
});

test('first divergence with the target first (pending until the reference arrives)', () => {
    const t = new Tracker(2);
    for (let k = 60; k <= 600; k += 60) { t.addTarget(0, k, stream(k, 420)); t.addTarget(1, k, stream(k)); }
    const hits: number[][] = [];
    for (let k = 1; k <= 600; k++) { const h = t.addRef(k, stream(k)); if (h.length) hits.push([k, ...h]); }
    assert.deepStrictEqual(hits, [[420, 0]]);
    assert.strictEqual(t.results[0].first!.lastGood, 360);
    assert.strictEqual(t.results[1].first, null);
    assert.strictEqual(t.results[1].compared, 10);
});

test('every key from power-on is compared', () => {
    const t = new Tracker(1);
    t.addRef(0, [1, 1]); t.addRef(1, [2, 2]);
    assert.strictEqual(t.addTarget(0, 0, [9, 1]), true);
    assert.strictEqual(t.results[0].first?.key, 0);
});

test('each region keeps its own result, as runs of keys', () => {
    const t = new Tracker(1);
    for (let k = 1; k <= 8; k++) t.addRef(k, [k, k]);
    for (let k = 1; k <= 8; k++) t.addTarget(0, k, [k, [2, 3, 7].includes(k) ? 0 : k]);
    const r = t.results[0];
    assert.strictEqual(r.byRegion[0], undefined);
    assert.strictEqual(r.byRegion[1].differing, 3);
    assert.deepStrictEqual(r.byRegion[1].runs, [[2, 3], [7, 7]]);
    assert.strictEqual(r.compared, 8);
});

test('runs of keys follow the stride', () => {
    const t = new Tracker(1, 60);
    for (const k of [60, 120, 240]) { t.addRef(k, [k]); t.addTarget(0, k, [0]); }
    assert.deepStrictEqual(t.results[0].byRegion[0].runs, [[60, 120], [240, 240]]);
});

test('the keys a run hashes: each multiple of the stride and the run\'s end', () => {
    assert.deepStrictEqual(expectedKeys(5, 5, 1), [1, 2, 3, 4, 5]);
    assert.deepStrictEqual(expectedKeys(200, 150, 60), [60, 120, 150]);
    assert.deepStrictEqual(expectedKeys(130, 150, 60), [60, 120]);
});

test('a key one side never sent is named, not skipped', () => {
    // MesenCE lost keys 4 and 7 (a Lua callback cut short), the recomp key 9: 7 of 10 were compared, and that was all the
    // report used to say.
    const t = new Tracker(1);
    for (let k = 1; k <= 10; k++) if (k !== 4 && k !== 7) t.addRef(k, [k]);
    for (let k = 1; k <= 10; k++) if (k !== 9) t.addTarget(0, k, [k]);
    assert.strictEqual(t.results[0].compared, 7);
    assert.deepStrictEqual(t.checkMissing(0, 10, 10), { reference: [4, 7], target: [9] });
    const run: RunInfo = { reference: { label: 'm', backend: 'mesen', rom: 'r' }, replay: null, frames: 10, align: 'nmi', regions: ['wram'], stride: 1, keepGoing: true };
    const line = summaryLine(run, { setup: { label: 'r', backend: 'recomp', rom: 'r' }, result: t.results[0], ended: 10, details: [] });
    assert.match(line, /MISSING KEYS, not compared: 2 from the reference \(4, 7\); 1 from the target \(9\)/);
});

test('a target that stopped at its divergence owes no keys past it', () => {
    const t = new Tracker(1, 2);
    for (let k = 2; k <= 6; k += 2) { t.addRef(k, [k]); t.addTarget(0, k, [k === 6 ? 0 : k]); }
    const f = t.results[0].first!;
    assert.strictEqual(f.key, 6);
    assert.deepStrictEqual(t.checkMissing(0, f.key, 100), { reference: [], target: [] });
    assert.deepStrictEqual(t.checkMissing(0, 100, 100).target.slice(0, 2), [8, 10]);
    assert.deepStrictEqual(t.checkMissing(0, 100, 7).target, [7]);
});

test('every MesenCE callback runs guarded: a Lua error is a LUAERR line, not a lost key', () => {
    const lua = generateMesenLua({ rom: 't.sfc', to: 10, align: 'nmi', regions: ['wram', 'aram'], stride: 1, atNmi: true }, '', null,
        { fresh: false, midGame: false, state: new Uint8Array([1]), fields: new Uint8Array(), wram: new Uint8Array(), sram: new Uint8Array(), hw: new Uint8Array() } as never);
    assert.match(lua, /pcall\(fn, \.\.\.\)/);
    assert.match(lua, /print\(string.format\("LUAERR /);
    for (const where of ['state', 'spc', 'input', 'endFrame', 'nmi']) assert.ok(lua.includes(`guard("${where}", function()`), where);
    assert.doesNotMatch(lua, /add(Event|Memory)Callback\(function/);
    assert.ok(lua.indexOf('local function guard') < lua.indexOf('guard("state"'), 'guard is defined before the start state uses it');
});

test('MesenCE runs with the owner\'s settings and a Lua timeout that a paused run cannot reach', () => {
    const owner = { Snes: { Region: 'Ntsc' }, Debug: { ScriptWindow: { ScriptTimeout: 1, Font: 'x' }, Other: 2 } };
    const h = harnessSettings(owner) as typeof owner;
    assert.ok(h.Debug.ScriptWindow.ScriptTimeout >= 3600);
    assert.deepStrictEqual({ ...h, Debug: { ...h.Debug, ScriptWindow: { ...h.Debug.ScriptWindow, ScriptTimeout: 1 } } }, owner);
    assert.strictEqual(owner.Debug.ScriptWindow.ScriptTimeout, 1, 'the owner\'s object is not changed');
    assert.ok(((harnessSettings({}) as typeof owner).Debug.ScriptWindow.ScriptTimeout) >= 3600);
});

test('MesenCE runs portable: its executable linked beside the harness settings.json', () => {
    // A HOME of our own was ignored (MesenCE finds ~/Library/Application Support/Mesen2 without it); a settings.json beside
    // the executable makes that folder its home.
    const dir = mkdtempSync(join(tmpdir(), 'mesen-exe-'));
    const exe = join(dir, 'Mesen');
    writeFileSync(exe, 'not MesenCE');
    const saved = process.env.MESEN_OWN_HOME;
    delete process.env.MESEN_OWN_HOME;
    try {
        const h = harnessHome(exe);
        assert.notStrictEqual(h.exe, exe);
        assert.strictEqual(readFileSync(h.exe, 'utf8'), 'not MesenCE');
        assert.deepStrictEqual(h.homes, [join(h.exe, '..')]);
        const settings = JSON.parse(readFileSync(join(h.homes[0], 'settings.json'), 'utf8'));
        assert.ok(settings.Debug.ScriptWindow.ScriptTimeout >= 3600);
        assert.strictEqual(harnessHome(exe).exe, h.exe, 'a second run reuses the link');
        assert.strictEqual(statSync(h.exe).ino, statSync(exe).ino);
        rmSync(h.homes[0], { recursive: true, force: true });
    } finally {
        if (saved !== undefined) process.env.MESEN_OWN_HOME = saved;
        rmSync(dir, { recursive: true, force: true });
    }
});

test('a job hashes the CPU side first, whatever order it was asked in', () => {
    assert.deepStrictEqual(inOrder(['sound', 'aram', 'picture', 'wram']), ['wram', 'picture', 'aram', 'sound']);
    const order = inOrder([...ALL_RAM, 'picture', 'sound']);
    assert.strictEqual(order.findIndex(r => SPC_SIDE.has(r)), order.length - 3);
});

test('the sound region is one 32-bit value a field', () => {
    assert.strictEqual(SOUND_FIELDS.length, 190);
    assert.strictEqual(new Set(SOUND_FIELDS).size, SOUND_FIELDS.length);
    assert.strictEqual(REGION_SIZE.sound, 190 * 4);
});

test('byte diff counts past the cap', () => {
    const a = new Uint8Array(16), b = new Uint8Array(16);
    b[2] = 1; b[3] = 1; b[4] = 1; b[9] = 5;
    const d = byteDiff(a, b, 2);
    assert.strictEqual(d.total, 4);
    assert.deepStrictEqual(d.diffs.map(x => x.offset), [2, 3]);
    assert.deepStrictEqual(runs([9, 2, 3, 4]), [[2, 4], [9, 9]]);
});

test('nmiKey counts NMIs across the attract demo zeroing $0100 and across a wrap', () => {
    const k = nmiKey();
    assert.deepStrictEqual([0x5555, 0, 0, 1, 3, 358, 0, 2].map(k), [-1, 0, 0, 1, 3, 358, 358, 360]);
    const w = nmiKey();
    assert.deepStrictEqual([0, 0xFFFE, 0xFFFF, 0, 1].map(w), [0, 0xFFFE, 0xFFFF, 0x10000, 0x10001]);
});

test('generateMesenLua creates valid script with pad inputs and crc calculations', () => {
    const pads = new Uint16Array([0, 0x1000, 0x8080]);
    const lua = generateMesenLua({
        rom: 'test.sfc',
        to: 120,
        align: 'nmi',
        regions: ['wram', 'vram'],
        stride: 60,
    }, '/tmp/dump.bin', pads);

    assert(lua.includes('local is_nmi = true'));
    assert(lua.includes('local stride = 60'));
    assert(lua.includes('crc_table'));
    assert(lua.includes('emu.addEventCallback'));
    assert(lua.includes('emu.setInput'));
    assert(lua.includes('local pads = { 0,4096,32896 }'));
});

test('parseArgs resolves single ROM across multiple backends without repeating ROM', () => {
    const rom = join(scratch, 'Secret of Evermore (U) [!].smc');
    writeFileSync(rom, '');
    const parsed1 = parseArgs(['mesen', 'recomp', rom]);
    assert.strictEqual(parsed1.setups.length, 2);
    assert.strictEqual(parsed1.setups[0].backend, 'mesen');
    assert.strictEqual(parsed1.setups[0].rom.endsWith(rom), true);
    assert.strictEqual(parsed1.setups[1].backend, 'recomp');
    assert.strictEqual(parsed1.setups[1].rom.endsWith(rom), true);

    const parsed2 = parseArgs([rom, '--backend', 'mesen,recomp']);
    assert.strictEqual(parsed2.setups.length, 2);
    assert.strictEqual(parsed2.setups[0].backend, 'mesen');
    assert.strictEqual(parsed2.setups[1].backend, 'recomp');
});

test('an .evsmv frame line is one column per pad bit, with repeats', () => {
    const pads = parseEvsmv('# Everscript movie 3\nF|B...............\nF|........A.......*2\nS|00000000\nF|................\n');
    assert.deepStrictEqual([...pads], [0x8000, 0x0080, 0x0080, 0]);
    assert.throws(() => parseEvsmv('# Everscript movie 3\nL|3\n'), /rewinds/);
    assert.throws(() => parseEvsmv('nothing'), /not an Everscript/);
});

// A committed movie may hold the input and MesenCE's settings, nothing else: a save state or battery RAM is memory from
// a ROM. The settings must be the ones compare runs MesenCE with (mesen.mts), so the movie replays as it was recorded.
const REPLAYS = new URL('../tools/compare/replays/', import.meta.url);
const committed = readdirSync(REPLAYS).filter(f => f.endsWith('.mmo'));
test('the committed replays are input and settings only, from power-on with zeroed RAM', () => {
    for (const name of ['01-no-inputs-1-loop.mmo', '02-new-game-to-flowers.mmo']) assert.ok(committed.includes(name), name);
    for (const name of committed) {
        const file = readFileSync(new URL(name, REPLAYS));
        assert.deepStrictEqual(zipNames(file).sort(), ['GameSettings.txt', 'Input.txt'], name);
        const movie = parseMesenMovie(file);
        assert.strictEqual(movie.start, null, name);
        const settings = unzipText(file, 'GameSettings.txt');
        assert.match(settings, /^snes\.ramPowerOnState AllZeros$/m, name);
        assert.match(settings, /^snes\.enableRandomPowerOnState false$/m, name);
        assert.match(settings, /^SHA1 79E7738630FFF5699217EF58ECC421BC8FCBCD89$/m, name);
    }
});

test('replay 01 presses no button', () => {
    const movie = parseMesenMovie(readFileSync(new URL('01-no-inputs-1-loop.mmo', REPLAYS)));
    assert.ok(movie.count > 8000);
    assert.ok(movie.pads.every(p => p === 0));
});

test('a recorded reference reads back as written', () => {
    const file = join(scratch, 'sub', 'r.crc');
    const r = { regions: ['wram', 'vram'] as ('wram' | 'vram')[], stride: 60, keys: new Map([[120, [0xDEADBEEF, 1]], [180, [2, 0]]]) };
    saveRecorded(file, r);
    assert.deepStrictEqual(loadRecorded(file), r);
    writeFileSync(file, '# rng 0102 115\n# regions wram\n');
    assert.throws(() => loadRecorded(file), /RNG copied in/);
});

rmSync(scratch, { recursive: true, force: true });
console.log(`\n${passed} passed, ${failed} failed`);
process.exitCode = failed ? 1 : 0;

test('a checkpoint movie holds the input from its frame on and the NMIs before it', () => {
    const pads = Uint16Array.of(0, 0x8000, 0x0080, 0xFFF0, 0x0200, 0x1000);   // pads[0]: before the first row
    const movie = parseMesenMovie(writeZip([
        { name: 'Input.txt', data: Buffer.from(inputFrom(pads, 2)) },
        { name: 'GameSettings.txt', data: Buffer.from('MesenVersion 2.2.1\n') },
        { name: CHECKPOINT_FILE, data: Buffer.from('nmi 20001\n') },
    ]));
    assert.deepStrictEqual([...movie.pads], [0xFFF0, 0x0200, 0x1000]);
    assert.strictEqual(movie.nmi, 20001);
});
