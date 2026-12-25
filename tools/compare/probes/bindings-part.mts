/**
 * Where two sets of bound C part, without MesenCE: the first NMI with another byte, the first NMI taken at another clock or
 * address, and the bytes. The way to debug one row (skill c-bindings): `none` against the row alone.
 *
 *   node tools/compare/probes/bindings-part.mts <rom> <replay.mmo> <a> <b> [--to <nmi>] [--stride <n>] [--exe <path>]
 *
 * <a>, <b>: `none`, `all` (every row of recomp/bindings.txt), `name,name`, or `-name,name` (all but these). A run with no C is
 * the ROM's own code: it stands in for a MesenCE recording where none exists (a local replay), and proves only that the C
 * equals the ROM code here. Rows are switched with SOE_HLE_ONLY; hand-written helpers stay on in both runs.
 */
import { readFileSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { byteDiff, runs, type Crcs, type Region } from '../diff.mts';
import { defaultExe, runRecomp, type RecompJob } from '../recomp.mts';
import { readReplay } from '../replay.mts';

const ROOT = resolve(import.meta.dirname, '..', '..', '..');
const args = process.argv.slice(2);
const opt = (n: string) => { const i = args.indexOf('--' + n); return i >= 0 ? args.splice(i, 2)[1] : undefined; };
const toArg = opt('to'), stride = Math.max(1, +(opt('stride') ?? 1)), exe = resolve(opt('exe') ?? defaultExe());
const [rom, replay, a, b] = args;
if (!b) { console.error('usage: bindings-part.mts <rom> <replay.mmo> <a> <b> [--to <nmi>] [--stride <n>] [--exe <path>]'); process.exit(2); }
for (const k of ['SOE_WS_ALIVE', 'SOE_CHEATS', 'SOE_GOD_MODE', 'SOE_ROOM_TOUR', 'SOE_CONVENIENCE']) process.env[k] = '0';

const all = [...new Set(readFileSync(join(ROOT, 'recomp/bindings.txt'), 'utf8').split('\n').map(l => /^[A-Za-z0-9_]+/.exec(l)?.[0]).filter(n => !!n))] as string[];
const setOf = (s: string) => {
    if (s === 'none') return 'none';
    if (s === 'all') return all.join(',');
    const names = s.replace(/^-/, '').split(','), unknown = names.filter(n => !all.includes(n));
    if (unknown.length) { console.error(`not in recomp/bindings.txt: ${unknown.join(', ')}`); process.exit(2); }
    return s.startsWith('-') ? all.filter(n => !names.includes(n)).join(',') : s;
};
const regions: Region[] = ['wram', 'vram', 'cgram', 'oam'], to = toArg ? +toArg : readReplay(replay).count;

/** One run with this set; the game takes its environment when it starts. */
function go(set: string, extra: Partial<RecompJob>, onCp: (key: number, crcs: Crcs) => void = () => {}) {
    process.env.SOE_HLE_ONLY = setOf(set);
    return runRecomp({ exe, rom: resolve(rom), to, regions, stride, replay: resolve(replay), atNmi: true, ...extra }, onCp).done;
}
const sums = [new Map<number, string>(), new Map<number, string>()], nmis = [new Map<number, string>(), new Map<number, string>()];
await Promise.all([a, b].map((s, i) => go(s, { onNmi: (n, clock, pc) => nmis[i].set(n, `clock ${clock} at $${pc.toString(16)}`) }, (k, c) => sums[i].set(k, c.join()))));
const firstOther = (m: Map<number, string>[]) => { for (const [k, v] of m[0]) if (m[1].get(k) !== v) return k; return 0; };
const at = firstOther(sums), clock = firstOther(nmis);
console.log(`${a} against ${b}, ${sums[0].size} keys to NMI ${to}: ${at ? `other bytes from NMI ${at}` : 'identical'}; `
    + (clock ? `NMI ${clock} taken at ${nmis[0].get(clock)} against ${nmis[1].get(clock)}` : 'every NMI at the same clock and address'));
if (at) {
    const dumps = await Promise.all([a, b].map(s => go(s, { dumpAt: at, to: at })));
    regions.forEach((r, i) => {
        const { diffs, total } = byteDiff(dumps[0]![i], dumps[1]![i], 4000);
        if (!total) return;
        console.log(`${r}: ${total} byte(s)`);
        for (const [from, last] of runs(diffs.map(d => d.offset)).slice(0, 24))
            console.log(`  ${from.toString(16)}-${last.toString(16)}: ` + diffs.filter(d => d.offset >= from && d.offset <= last).slice(0, 12).map(d => `${d.a.toString(16)}/${d.b.toString(16)}`).join(' '));
    });
}
process.exit(at || clock ? 1 : 0);
