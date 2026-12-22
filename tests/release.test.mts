// The release's own rules: every license in the tree is in THIRD_PARTY_NOTICES.md and every path it names exists, the
// generation switches live in recomp/generate.toml, and tools/ci/version.sh numbers builds as docs/releasing.md says.
// No ROM. Run: node tests/release.test.mts
import assert from 'node:assert';
import { execFileSync, spawnSync } from 'node:child_process';
import { copyFileSync, existsSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';

const root = resolve(import.meta.dirname, '..');
const read = (path: string) => readFileSync(join(root, path), 'utf8');
let failed = 0;
function test(name: string, fn: () => void) {
    try { fn(); console.log(`ok   ${name}`); } catch (e) { failed++; console.error(`FAIL ${name}\n     ${(e as Error).message}`); }
}

const notices = read('THIRD_PARTY_NOTICES.md');
const named = [...notices.matchAll(/`([^`\s]+\/[^`\s]*|LICENSE)`/g)].map(m => m[1]).filter(p => !p.includes('*'));

test('every path the notices name exists', () => {
    assert.deepEqual(named.filter(p => p !== 'assets/' && !existsSync(join(root, p))), []);
});

test('every license file in the tree is covered', () => {
    const tracked = execFileSync('git', ['ls-files', '--recurse-submodules'], { cwd: root, encoding: 'utf8', maxBuffer: 1 << 26 }).split('\n');
    const licenses = tracked.filter(p => /(^|\/)(LICEN[CS]E|COPYING|NOTICE)[^/]*$/i.test(p) || /(^|\/)_?licenses\//i.test(p));
    assert.ok(licenses.length > 40, 'submodules missing?');
    assert.deepEqual(licenses.filter(p => !named.some(n => p === n || (n.endsWith('/') && p.startsWith(n)))), []);
});

test('every crate of the analyzer is named', () => {
    const crates = [...read('snesrecomp/recompiler-rs/Cargo.lock').matchAll(/^name = "(.+)"$/gm)].map(m => m[1]);
    assert.deepEqual(crates.filter(c => c !== 'snesrecomp-analyzer' && !notices.includes(`\`${c}\``)), []);
});

test('the launcher and regen.sh generate from the same switches', () => {
    for (const key of ['cfg_roots', 'instruction_blocks', 'region_paced', 'aot_resume'])
        assert.match(read('recomp/generate.toml'), new RegExp(`^${key} = true$`, 'm'));
    assert.doesNotMatch(read('tools/regen.sh').replace(/^\s*#.*$/gm, ''), /--(region-paced|aot-resume|instruction-blocks)/);
});

test('versions: dev, release, raised, tagged, no changelog', () => {
    const repo = mkdtempSync(join(tmpdir(), 'soe-version-'));
    try {
        const git = (...args: string[]) => execFileSync('git', ['-c', 'user.name=t', '-c', 'user.email=t@example.invalid', ...args], { cwd: repo, stdio: 'pipe' });
        const run = (...args: string[]) => {
            const r = spawnSync('bash', ['tools/ci/version.sh', ...args], { cwd: repo, encoding: 'utf8' });
            return r.status === 0 ? r.stdout.trim() : `exit ${r.status}: ${r.stderr.trim()}`;
        };
        const set = (version: string, changelog: string) => {
            writeFileSync(join(repo, 'VERSION'), `${version}\n`);
            writeFileSync(join(repo, 'CHANGELOG.md'), changelog);
            git('add', '.'); git('commit', '-qm', version);
        };
        const script = join(repo, 'tools/ci/version.sh');
        mkdirSync(dirname(script), { recursive: true });
        copyFileSync(join(root, 'tools/ci/version.sh'), script);
        git('init', '-q');
        set('0.1.0', '# Changelog\n\n## 0.1.0\n\nFirst.\n');
        assert.match(run('dev', '7'), /^0\.1\.0-dev\.7\.g[0-9a-f]{7}$/);
        assert.equal(run('release'), '0.1.0');
        assert.equal(run('release', 'release/0.1.0'), '0.1.0');
        assert.match(run('release', 'release/0.2.0'), /must name the same version/);
        assert.equal(run('notes'), 'First.');
        git('tag', '-a', 'v0.1.0', '-m', 'v0.1.0');
        assert.equal(run('release'), '0.1.0', 'a run repeated on the tagged commit');
        set('0.1.0', '# Changelog\n\n## 0.1.0\n\nFirst, changed.\n');
        assert.match(run('release'), /already released/);
        assert.match(run('dev', '8'), /^0\.1\.1-dev\.8\.g/, 'sorts after the release');
        set('0.2.0', '# Changelog\n\n## 0.1.0\n\nFirst.\n');
        assert.match(run('release'), /no text under/);
        set('0.2.0', '# Changelog\n\n## 0.2.0\n\nSecond.\n\n## 0.1.0\n\nFirst.\n');
        assert.equal(run('release'), '0.2.0');
        assert.equal(run('notes'), 'Second.');
        set('0.0.9', '# Changelog\n\n## 0.0.9\n\nOld.\n');
        assert.match(run('release'), /below the latest/);
    } finally { rmSync(repo, { recursive: true, force: true }); }
});

test('VERSION can be released: its changelog section exists', () => {
    assert.ok(read('CHANGELOG.md').includes(`\n## ${read('VERSION').trim()}\n`));
});

if (failed) process.exit(1);
