// tools/import.mts and tools/annotate.mts on synthetic folders: the seeds replace our bank cfgs and leave one data-region
// block in bank00.cfg however often they are imported, the bound C is the CMake list plus the headers, and the comments
// for the generated C replace each other. No ROM, no plugin checkout.
// Run: node tests/import.test.mts
import assert from 'node:assert';
import { existsSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { spawnSync } from 'node:child_process';
import { importSeeds, importBoundC } from '../tools/import.mts';
import { generate, parseSelection, withHleBlock, HLE_BEGIN, HLE_END, type ManifestRow } from '../tools/bindings.mts';

const scratch = mkdtempSync(join(tmpdir(), 'import-units-'));
let passed = 0, failed = 0;
function test(name: string, fn: () => void) {
    try { fn(); console.log('  ✓ ' + name); passed++; }
    catch (e) { console.error('  ✗ ' + name + '\n    ' + ((e as Error).stack || e)); failed++; }
}
const write = (file: string, text: string) => { mkdirSync(resolve(file, '..'), { recursive: true }); writeFileSync(file, text); };

test('seeds: bank cfgs replaced, bank00 keeps its block and gains one data-region block', () => {
    const root = join(scratch, 'seeds-root'), seeds = join(scratch, 'seeds');
    write(join(root, 'recomp', 'bank00.cfg'), 'bank = 0\nauto_vectors\n');
    write(join(root, 'recomp', 'bank8f.cfg'), 'stale\n');
    write(join(seeds, 'bank00.cfg'), 'bank = 00\nfunc x 8000\ndata_region c0 0000 08000\n');
    write(join(seeds, 'bank80.cfg'), 'bank = 80\nfunc random_number_generator 859b\n');
    importSeeds(seeds, root);
    const r = importSeeds(seeds, root);
    const b00 = readFileSync(join(root, 'recomp', 'bank00.cfg'), 'utf8');
    assert.deepStrictEqual(r, { banks: 1, regions: 1 });
    assert.ok(b00.startsWith('bank = 0\nauto_vectors\n'), 'our block kept');
    assert.strictEqual((b00.match(/^data_region/gm) || []).length, 1, 'idempotent');
    assert.strictEqual((b00.match(/^# >>> everscript data regions/gm) || []).length, 1, 'one block');
    assert.ok(!/func x/.test(b00), 'the plugin\'s bank00 funcs are not copied');
    assert.ok(!existsSync(join(root, 'recomp', 'bank8f.cfg')), 'stale bank removed');
    assert.ok(readFileSync(join(root, 'recomp', 'bank80.cfg'), 'utf8').includes('random_number_generator'));
});

test('bound C: the CMake list and every header, old files gone, a missing file refused', () => {
    const root = join(scratch, 'c-root'), source = join(scratch, 'reconstructed-c');
    write(join(root, 'CMakeLists.txt'), 'set(SOE_BOUND_C 80/80859B_rng.c\n    8F/8FA914_plane.c)\n');
    write(join(root, 'src', 'bound-c', 'old.c'), 'gone\n');
    write(join(source, '80', '80859B_rng.c'), 'rng\n');
    write(join(source, '8F', '8FA914_plane.c'), 'plane\n');
    write(join(source, '8F', 'unbound.c'), 'not listed\n');
    write(join(source, 'include', 'soe_ram.h'), 'ram\n');
    assert.deepStrictEqual(importBoundC(source, root), { files: 3, bindings: 0 });
    const bound = join(root, 'src', 'bound-c');
    assert.strictEqual(readFileSync(join(bound, '80', '80859B_rng.c'), 'utf8'), 'rng\n');
    assert.ok(existsSync(join(bound, 'include', 'soe_ram.h')) && existsSync(join(bound, 'README.md')));
    assert.ok(!existsSync(join(bound, 'old.c')) && !existsSync(join(bound, '8F', 'unbound.c')));
    rmSync(join(source, '8F', '8FA914_plane.c'));
    assert.throws(() => importBoundC(source, root), /8FA914_plane/);
    assert.ok(existsSync(join(bound, '8F', '8FA914_plane.c')), 'a refused import leaves the old copy');
});

test('bound C: the manifest\'s files come too, and the manifest itself', () => {
    const root = join(scratch, 'm-root'), source = join(scratch, 'm-c'), mf = join(scratch, 'bindings.json');
    write(join(root, 'CMakeLists.txt'), 'set(SOE_BOUND_C 80/80859B_rng.c)\n');
    write(join(source, '80', '80859B_rng.c'), 'rng\n');
    write(join(source, '8F', '8FAB92_dog.c'), 'dog\n');
    write(join(source, 'include', 'soe.h'), 'h\n');
    write(mf, JSON.stringify({ format: 1, bindings: [{ file: 'reconstructed-c/8F/8FAB92_dog.c' }] }));
    assert.deepStrictEqual(importBoundC(source, root, 'x', mf), { files: 3, bindings: 1 });
    assert.ok(existsSync(join(root, 'src', 'bound-c', '8F', '8FAB92_dog.c')) && existsSync(join(root, 'src', 'bound-c', 'bindings.json')));
});

const row = (o: Partial<ManifestRow>): ManifestRow => ({ name: 'dog', file: 'reconstructed-c/8F/8FAB92_dog.c', entry: '8FAB92', body: '8FAB94',
    ret: 'RTL', m8: false, x8: false, wdb: true, sdb: false, bound: 3200, blockers: [], ...o });

test('bindings: a row, an hle line and the file per selected name; blockers, loops and unknown names refused', () => {
    const sel = parseSelection('# c\ndog\nloop bound=900  # measured\nnoloop\nblocked\nghost\n');
    const g = generate([row({}), row({ name: 'loop', entry: '90A000', body: '90A002', ret: 'RTS', m8: true, wdb: false, bound: null, file: 'reconstructed-c/90/90A000_loop.c' }),
        row({ name: 'noloop', bound: null }), row({ name: 'blocked', blockers: ['3 branches and no SOE_AT marks'] })], sel);
    assert.ok(g.inc.includes('X(LEAF_DOG, dog, 0xAB92, 0xAB94, true, false, false, true, false, 0, 3200)'));
    assert.ok(g.inc.includes('X(LEAF_LOOP, loop, 0xA000, 0xA002, false, true, false, false, false, 0, 900)'));
    assert.deepStrictEqual(g.hle.map(l => l.split(' ').slice(0, 4).join(' ')), ['hle 8FAB92 HleLeaf_dog body=8FAB94', 'hle 90A000 HleLeaf_loop body=90A002']);
    assert.ok(g.hle[1].endsWith('(measured)'));
    assert.ok(g.cmake.includes('set(SOE_GENERIC_C\n    8F/8FAB92_dog.c\n    90/90A000_loop.c)'));
    assert.deepStrictEqual(g.refused.map(r => r.split(':')[0]), ['noloop', 'blocked', 'ghost']);
    assert.throws(() => parseSelection('dog\ndog\n'), /twice/);
    assert.ok(g.inc.includes('#define SOE_DB_GATES(X) \\\n    /* none */'));
    const gated = generate([row({ db_gate: true })], parseSelection('dog\n'));
    assert.ok(gated.inc.includes('#define SOE_DB_GATES(X) \\\n    X(LEAF_DOG, dog)'));
    const withDep = generate([row({ c_deps: ['helper'] }), row({ name: 'helper', file: 'reconstructed-c/80/808000_helper.c', blockers: ['x'] })], parseSelection('dog\n'));
    assert.ok(withDep.cmake.includes('80/808000_helper.c'), 'a C dependency is compiled even when it is not bound itself');
    assert.throws(() => parseSelection('dog speed=1\n'), /unknown option/);
    const hand = new Map([['8FAB92', 'HleDog']]);
    assert.match(generate([row({})], parseSelection('dog\n'), hand).refused[0], /HleDog .* binds it by hand/);
    const hooked = generate([row({ any_mx: true })], parseSelection('dog bound=80 hook  # a mod decides first\n'), hand);
    assert.ok(hooked.rows === 1 && !hooked.hle.length && !hooked.refused.length, 'behind a hand-written helper: a row, but no hle line of its own');
    assert.ok(hooked.inc.includes('0, 80)') && hooked.inc.includes('#define SOE_ANY_WIDTHS(X) \\\n    X(LEAF_DOG, dog)'));
    assert.match(generate([row({})], parseSelection('dog hook\n')).refused[0], /no hand-written hle line/);
});

test('bindings: the generated hle block replaces itself and keeps the rest', () => {
    const once = withHleBlock('# head\nfunc 8CF170 x\n', ['hle 1', 'hle 2']);
    assert.ok(once.startsWith('# head\nfunc 8CF170 x\n\n' + HLE_BEGIN + '\nhle 1\nhle 2\n' + HLE_END));
    const twice = withHleBlock(once + '# tail\n', ['hle 3']);
    assert.strictEqual((twice.match(/^hle /gm) || []).length, 1);
    assert.ok(twice.includes('# tail') && twice.includes('func 8CF170'));
});

test('annotate: routine and instruction comments, a second run replaces them', () => {
    const gen = join(scratch, 'gen'), table = join(scratch, 'annotations.tsv');
    write(table, '# off\tkind\ttext\n00859b\tf\trandom_number_generator: four reads\n00859b\ti\tLDA $0E\n');
    const c = 'RecompReturn f(CpuState *cpu) {\n  cpu_trace_func_entry(cpu, 0x80859B, 0);\n  cpu_aot_insn_begin(cpu, 0x859Bu);\n}\n';
    write(join(gen, 'bank80.c'), c);
    const run = () => spawnSync(process.execPath, [join(import.meta.dirname, '..', 'tools', 'annotate.mts'), gen, table], { encoding: 'utf8' });
    assert.strictEqual(run().status, 0);
    const once = readFileSync(join(gen, 'bank80.c'), 'utf8');
    assert.ok(once.includes('/* evs: random_number_generator: four reads */'));
    assert.ok(once.includes('/* evs: $80:859B  LDA $0E */'));
    run();
    assert.strictEqual(readFileSync(join(gen, 'bank80.c'), 'utf8'), once);
});

rmSync(scratch, { recursive: true, force: true });
console.log(`${passed} passed, ${failed} failed`);
if (failed) process.exit(1);
