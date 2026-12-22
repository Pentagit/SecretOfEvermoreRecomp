// The files agents load (AGENTS.md, .agents/) stay small, loadable and true: frontmatter every YAML parser takes, a budget
// for what is always in context, and paths, scripts and switches that exist. No ROM. Run: node tests/ai-context.test.mts
import assert from 'node:assert';
import { execFileSync } from 'node:child_process';
import { existsSync, readFileSync, readdirSync } from 'node:fs';
import { basename, dirname, join, resolve } from 'node:path';

const root = resolve(import.meta.dirname, '..');
const read = (path: string) => readFileSync(join(root, path), 'utf8');
let failed = 0;
function test(name: string, fn: () => void) {
    try { fn(); console.log(`ok   ${name}`); } catch (e) { failed++; console.error(`FAIL ${name}\n     ${(e as Error).message}`); }
}

const LIMITS = { alwaysLoaded: 8500, agentsLines: 80, skillLines: 110, description: 260 };
// Not in a fresh clone: derived from the ROM, built, or one machine's own.
const LOCAL = /^(src\/gen|tests\/recorded\/local|tools\/compare\/replays\/local)(\/|$)/;
// Repository folders a backticked path can start with. Another repository's path is written <everscript>/...
const PATH = /^(\.agents|\.github|docs|framework|mods|recomp|scripts|snesrecomp|src|tests|tools)\/[\w.\/-]+$/;

const tracked = execFileSync('git', ['ls-files', '--cached', '--others', '--exclude-standard'], { cwd: root, encoding: 'utf8', maxBuffer: 1 << 26 })
    .split('\n').filter(f => f && existsSync(join(root, f)));
const names = new Set(tracked.map(f => basename(f)));
const skills = readdirSync(join(root, '.agents/skills')).filter(d => existsSync(join(root, '.agents/skills', d, 'SKILL.md')));
const personas = readdirSync(join(root, '.agents/agents')).filter(f => f.endsWith('.md')).map(f => f.slice(0, -3));
const loaded = [...skills.map(n => [n, `.agents/skills/${n}/SKILL.md`]), ...personas.map(n => [n, `.agents/agents/${n}.md`])];
const aiFiles = ['AGENTS.md', ...tracked.filter(f => f.startsWith('.agents/') && f.endsWith('.md'))];

/** The frontmatter's `key: value` lines; throws on a value that plain YAML reads as something else. */
function frontmatter(file: string): Map<string, string> {
    const block = read(file).match(/^---\n([\s\S]*?)\n---\n/)?.[1];
    assert.ok(block, `${file}: no frontmatter`);
    return new Map(block.split('\n').map(line => {
        const m = line.match(/^([\w-]+): (.+)$/);
        assert.ok(m, `${file}: not a "key: value" line: ${line}`);
        assert.ok(!/: | #|:$|^[\[{&*!|>%@`"']/.test(m[2]), `${file}: "${m[1]}" is not a plain YAML value (": ", " #" or a special first character)`);
        return [m[1], m[2]] as [string, string];
    }));
}

test('frontmatter loads everywhere, names match, descriptions are short', () => {
    for (const [name, file] of loaded) {
        const meta = frontmatter(file);
        assert.equal(meta.get('name'), name, `${file}: name`);
        const length = meta.get('description')?.length ?? 0;
        assert.ok(length > 0 && length <= LIMITS.description, `${file}: description has ${length} characters (max ${LIMITS.description})`);
    }
});

test('the always-loaded context stays in its budget', () => {
    const size = read('AGENTS.md').length + loaded.reduce((n, [, file]) => n + frontmatter(file).get('description')!.length, 0);
    assert.ok(size <= LIMITS.alwaysLoaded, `${size} characters (max ${LIMITS.alwaysLoaded}): move detail into a skill or a doc`);
    const lines = (file: string) => read(file).split('\n').length - 1;
    assert.ok(lines('AGENTS.md') <= LIMITS.agentsLines, `AGENTS.md: ${lines('AGENTS.md')} lines (max ${LIMITS.agentsLines})`);
    for (const n of skills) assert.ok(lines(`.agents/skills/${n}/SKILL.md`) <= LIMITS.skillLines, `${n}: over ${LIMITS.skillLines} lines, disclose reference in a file beside it`);
});

test('AGENTS.md routes to every skill and persona', () => {
    assert.deepEqual(loaded.map(([name]) => name).filter(name => !read('AGENTS.md').includes(`\`${name}\``)), []);
});

test('paths, scripts and skills the AI files name exist', () => {
    const missing: string[] = [];
    for (const file of aiFiles) {
        const text = read(file);
        const paths = [...text.matchAll(/(?<![\w./>-])((?:\.agents|\.github|docs|framework|mods|recomp|scripts|snesrecomp|src|tests|tools)\/[\w.\/-]*\w)(?![\w<*]|\.[.*]|\/[<*])/g)].map(m => m[1]);
        for (const p of paths) if (PATH.test(p) && !p.includes('..') && !LOCAL.test(p) && !existsSync(join(root, p))) missing.push(`${file}: ${p}`);
        for (const m of text.matchAll(/(?<![\w./>-])([\w-]+\.(?:mts|js|sh|py))\b/g)) if (!names.has(m[1])) missing.push(`${file}: ${m[1]}`);
        for (const m of text.matchAll(/(?<!<everscript>`?'?s? ?)\bskill `([\w-]+)`/g)) if (!skills.includes(m[1])) missing.push(`${file}: skill ${m[1]}`);
    }
    assert.ok(!missing.length, missing.join('\n     '));
});

test('environment switches and macros the AI files name exist in the code', () => {
    const code = [...tracked.filter(f => /^(src|tools|tests|recomp)\/|^CMakeLists/.test(f) && f !== 'tests/ai-context.test.mts' && !f.endsWith('.md')).map(f => join(root, f)),
        ...execFileSync('git', ['-C', 'snesrecomp', 'ls-files', 'runner', 'tools'], { cwd: root, encoding: 'utf8' }).split('\n')
            .filter(f => /\.(c|h|py|cmake|sh)$/.test(f)).map(f => join(root, 'snesrecomp', f))]
        .filter(f => /\.(c|h|mts|js|sh|py|cmake|txt|toml|cfg|inc)$/.test(f)).map(f => readFileSync(f, 'utf8')).join('\n');
    const known = new Set(code.match(/\b(?:SOE|SNESRECOMP)_[A-Z0-9_]+\b/g));
    const missing = aiFiles.flatMap(file => [...read(file).matchAll(/\b((?:SOE|SNESRECOMP)_[A-Z0-9_]*[A-Z0-9])\b(?!_?[<*])/g)]
        .map(m => m[1]).filter(s => !known.has(s)).map(s => `${file}: ${s}`));
    assert.ok(!missing.length, missing.join('\n     '));
});

test('relative links in every Markdown file resolve', () => {
    const missing: string[] = [];
    for (const file of tracked.filter(f => f.endsWith('.md'))) {
        const text = read(file).replace(/^\s*```[\s\S]*?^\s*```/gm, '');
        for (const m of text.matchAll(/\]\(([^)#\s]+)(?:#[^)]*)?\)/g))
            if (!/^[a-z]+:/i.test(m[1]) && !existsSync(join(root, dirname(file), m[1]))) missing.push(`${file}: ${m[1]}`);
    }
    assert.ok(!missing.length, missing.join('\n     '));
});

process.exitCode = failed ? 1 : 0;
