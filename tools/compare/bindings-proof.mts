// Proof for the generic C bindings (recomp/bindings.txt) against a committed replay's stored MesenCE run (tests/recorded/,
// no MesenCE needed), under the heat governor's job limit:
//
//   node tools/compare/bindings-proof.mts bisect <rom> [--replay 01-no-inputs-1-loop] [--names a,b,...] [--jobs 2]
//       The bindings that break the replay: all on first; on a desync, group testing with SOE_HLE_ONLY (halves, then
//       each half again) until every culprit is named alone. Prints the culprits and the set that stays in sync.
//   node tools/compare/bindings-proof.mts mutate <rom> [--replay ...] [--names ...] [--jobs 2]
//       One run per binding with SOE_HLE_MUTATE=<name> (its C's WRAM writes dropped, A flipped) and SOE_HLE_STATS=1:
//       "caught at key K" is the control passing; "not caught" means the replay cannot tell this binding apart; "C never
//       ran" means the replay gives no proof of it at all.
//
// --exe <path>: another build, such as the small pack's (out/build-small), which needs no regen for a new binding.
// Run it under everscript-vscode's governor: npm run govern -- -- node tools/compare/bindings-proof.mts ... (--jobs <= 4).
import { spawn } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { parseSelection } from '../bindings.mts';

const ROOT = resolve(import.meta.dirname, '..', '..');
const args = process.argv.slice(2);
const opt = (n: string, d?: string) => { const i = args.indexOf('--' + n); return i >= 0 ? args.splice(i, 2)[1] : d; };
const replay = opt('replay', '01-no-inputs-1-loop')!, jobs = Math.max(1, Math.min(4, +opt('jobs', '2')!));
const namesArg = opt('names'), exeArg = opt('exe');
const [mode, romArg] = args;
if (!['bisect', 'mutate'].includes(mode) || !romArg) {
    console.error('usage: bindings-proof.mts bisect|mutate <rom> [--replay <name>] [--names a,b] [--jobs N] [--exe <path>]'); process.exit(2);
}
const rom = resolve(romArg);
const exe = exeArg ? resolve(exeArg) : join(ROOT, 'build', 'SecretOfEvermoreSNESRecomp');
const names = namesArg ? namesArg.split(',') : parseSelection(readFileSync(join(ROOT, 'recomp/bindings.txt'), 'utf8')).map(s => s.name);

interface Run { sync: boolean; key: number | null; stats: string }
/** The replay against its stored run with this environment: in sync, or the first key that differs. */
function run(env: Record<string, string>): Promise<Run> {
    return new Promise(done => {
        const child = spawn('bash', [join(ROOT, 'tests/replay_recorded.sh'), exe, rom, replay], { env: { ...process.env, ...env }, stdio: ['ignore', 'pipe', 'pipe'] });
        let out = '';
        child.stdout.on('data', d => out += d);
        child.stderr.on('data', d => out += d);
        child.on('close', () => {
            const m = /differs at key (\d+)/.exec(out);
            done({ sync: /in sync through/.test(out) && !m, key: m ? +m[1] : null, stats: out });
        });
    });
}
/** At most `jobs` runs at once. */
async function pool<T, R>(items: T[], fn: (t: T) => Promise<R>): Promise<R[]> {
    const out: R[] = new Array(items.length);
    let next = 0;
    await Promise.all(Array.from({ length: Math.min(jobs, items.length) }, async () => {
        while (next < items.length) { const i = next++; out[i] = await fn(items[i]); }
    }));
    return out;
}
const only = (set: string[]) => ({ SOE_HLE_ONLY: set.length ? set.join(',') : 'none' });

if (mode === 'bisect') {
    const base = await run(only([]));
    if (!base.sync) { console.error(`with no generic binding the replay already differs at key ${base.key}: not a binding`); process.exit(1); }
    const culprits: string[] = [];
    // group testing: a set that desyncs is split until single culprits remain; a set in sync is cleared
    let pending: string[][] = [names];
    while (pending.length) {
        const results = await pool(pending, s => run(only(s)));
        const next: string[][] = [];
        pending.forEach((s, i) => {
            if (results[i].sync) return;
            if (s.length === 1) { culprits.push(s[0]); console.log(`culprit: ${s[0]} (key ${results[i].key})`); return; }
            next.push(s.slice(0, s.length >> 1), s.slice(s.length >> 1));
        });
        pending = next;
    }
    const rest = names.filter(n => !culprits.includes(n));
    const all = culprits.length ? await run(only(rest)) : { sync: true, key: null };
    console.log(`${replay}: ${culprits.length} culprit(s) of ${names.length}${culprits.length ? ': ' + culprits.join(', ') : ''}; `
        + `the other ${rest.length} together: ${all.sync ? 'in sync' : 'differ at key ' + all.key}`);
    process.exit(all.sync ? 0 : 1);
} else {
    // how often each binding's C ran on this replay (one stats run; the replay script keeps the game's stderr to itself)
    const stats = await new Promise<string>(done => {
        const c = spawn(process.execPath, [join(ROOT, 'tools/compare/probes/run-stats.mts'), rom, join(ROOT, 'tools/compare/replays', replay + '.mmo'), '--stats', '--exe', exe], { stdio: ['ignore', 'pipe', 'inherit'] });
        let o = ''; c.stdout.on('data', d => o += d); c.on('close', () => done(o));
    });
    const ranC = (n: string) => { const m = new RegExp(`^hle ${n}: (\\d+) in C`, 'm').exec(stats); return m ? +m[1] : 0; };
    const tested = names.filter(n => ranC(n) > 0);
    for (const n of names.filter(n => !ranC(n))) console.log(`${n}: C never ran on ${replay} (no proof here)`);
    const results = await pool(tested, async n => ({ n, r: await run({ SOE_HLE_MUTATE: n }) }));
    for (const { n, r } of results) console.log(`${n}: ${r.sync ? 'NOT caught' : `caught at key ${r.key}`} (${ranC(n)} runs in C)`);
}
