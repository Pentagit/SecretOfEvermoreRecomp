// Every bound C routine against the ROM's own code, inside the recomp (src/soe_bind_check.c): each row runs once as ROM code and
// once as C from the same entry state, and registers, all of WRAM (the dead stack too), VRAM, CGRAM, OAM and the master clock must
// agree; also when the C stops at a loop head and the ROM code goes on there. The replays prove what they reach, this the rest.
//
//   node tools/compare/probes/bind-check.mts <rom> [name ...] [--states <dir>[,<dir>]] [--exe path] [--max N] [--fuzz N] [--sweep] [--jobs N] [--out file]
//
//   name      rows to check (none: every row of src/soe_leaves.inc)
//   --states  capture-states.mts's folders (<everscript>/out/c-to-rom/states by default). A row without a state of its own borrows
//             some of other routines with the same widths ("borrowed": real memory, but not this routine's)
//   --sweep   for a row that starts a DMA: its states as they are, each started --fuzz times, 2 clocks earlier before line 0 each time
//             (MesenCE's HDMA event there moves a DMA's start)
//   --max     states a row (12), spread over what was captured; --fuzz: random variants of each (7: registers, direct page, DB, WRAM)
// Needs the small pack (docs/small-pack.md) on macOS or Linux (it forks). Exit 1 when a state as recorded differs.
import { spawn } from 'node:child_process';
import { copyFileSync, existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { REPO } from '../paths.mts';

const WRAM = 0x20000;
const args = process.argv.slice(2);
const opt = (name: string) => { const i = args.indexOf('--' + name); return i >= 0 ? args.splice(i, 2)[1] : undefined; };
const exe = resolve(opt('exe') ?? join(REPO, 'out/build-small/SecretOfEvermoreSNESRecomp'));
const dirs = (opt('states') ?? join(REPO, '../everscript-vscode/out/c-to-rom/states')).split(',').map(d => resolve(d));
const max = +(opt('max') ?? 12), fuzz = opt('fuzz') ?? '7', jobs = +(opt('jobs') ?? 2), out = opt('out');
const sweep = args.includes('--sweep');
const [rom, ...only] = args.filter(a => a !== '--sweep');
if (!rom || !existsSync(rom)) { console.error('usage: bind-check.mts <rom> [name ...] [--states <dir>[,<dir>]] [--exe path] [--max N] [--fuzz N] [--sweep] [--jobs N] [--out file]'); process.exit(2); }
if (!existsSync(exe)) { console.error(`no ${exe}: build the small pack first (docs/small-pack.md)`); process.exit(1); }

interface Row { name: string; entry: number; m8: boolean; x8: boolean }
const manifest = new Map<string, any>(JSON.parse(readFileSync(join(REPO, 'src/bound-c/bindings.json'), 'utf8')).bindings.map((b: any) => [b.name, b]));
const rows: Row[] = [...readFileSync(join(REPO, 'src/soe_leaves.inc'), 'utf8').split('#define SOE_DB_GATES')[0].matchAll(/X\(LEAF_\w+, (\w+),/g)]
    .map(m => manifest.get(m[1])).map(b => ({ name: b.name, entry: parseInt(b.entry, 16), m8: !!b.m8, x8: !!b.x8 }))
    .filter(r => !only.length || only.includes(r.name));
for (const n of only) if (!rows.some(r => r.name === n)) console.error(`${n}: no generic row`);

type State = { regs: any; frame: number; wram: Buffer };
const files = new Map<string, string[]>();                 // entry (hex) -> its state files
for (const d of dirs) if (existsSync(d)) for (const f of readdirSync(d)) {
    const m = /^([0-9a-f]+)-.*\.bin$/i.exec(f);
    if (m) { const k = m[1].toLowerCase(); files.set(k, [...(files.get(k) ?? []), join(d, f)]); }
}
if (!files.size) { console.error(`no states in ${dirs.join(', ')}: capture some first (capture-states.mts)`); process.exit(1); }
function read(file: string): State[] {
    const b = readFileSync(file), n = b.readUInt32LE(0), meta = JSON.parse(b.subarray(4, 4 + n).toString()), r: State[] = [];
    let at = 4 + n;
    for (const m of meta) { r.push({ regs: m.regs, frame: m.frame, wram: b.subarray(at, at + WRAM) }); at += WRAM * (m.after ? 2 : 1); }
    return r;
}
const fits = (s: State, r: Row) => !!(s.regs.p & 0x20) === r.m8 && !!(s.regs.p & 0x10) === r.x8;
/** The same states for the same row every time. */
function shuffled<T>(list: T[], seed: number): T[] {
    const a = [...list];
    for (let i = a.length - 1; i > 0; i--) { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; const j = (seed >>> 8) % (i + 1); [a[i], a[j]] = [a[j], a[i]]; }
    return a;
}
function borrowed(r: Row): State[] {
    const bank = (r.entry >> 16).toString(16), own = [...files].filter(([k]) => k.startsWith(bank)).flatMap(([, f]) => f).sort(), got: State[] = [];
    for (const f of shuffled(own, r.entry).slice(0, 60)) {
        const s = shuffled(read(f), r.entry)[0];
        // S close under $2000 would pull from an I/O address
        if (s && fits(s, r) && s.regs.s <= 0x1FF0) got.push(s);
        if (got.length >= 8) break;
    }
    return got;
}
function record(s: State, r: Row): Buffer {
    const h = Buffer.alloc(24), g = s.regs;
    h.writeUInt32LE(s.frame, 0); h.writeUInt32LE(r.entry, 4);
    [g.a, g.x, g.y, g.s, g.d].forEach((v: number, i: number) => h.writeUInt16LE(v, 8 + 2 * i)); h[18] = g.db; h[19] = g.p;
    return Buffer.concat([h, s.wram]);
}

/* a folder of its own per job: a child that crashes writes its report beside the game */
const tmp = mkdtempSync(join(tmpdir(), 'soe-bind-check-')), text = new Map<string, string[]>();
async function batch(list: Row[], job: number): Promise<void> {
    const dir = join(tmp, String(job)), src = new Map<string, string>(), lines: string[] = [];
    mkdirSync(dir, { recursive: true });
    if (!existsSync(join(dir, 'game'))) copyFileSync(exe, join(dir, 'game'));
    for (const r of list) {
        let s = (files.get(r.entry.toString(16)) ?? []).flatMap(read).filter(q => fits(q, r));
        src.set(r.name, s.length ? 'own' : 'borrowed');
        if (!s.length) s = borrowed(r);
        if (s.length > max) s = Array.from({ length: max }, (_, k) => s[Math.floor(k * s.length / max)]);
        const f = join(dir, `${r.name}.raw`);
        writeFileSync(f, Buffer.concat(s.map(q => record(q, r))));
        lines.push(`${r.name} ${r.entry.toString(16)} ${f}`);
    }
    writeFileSync(join(dir, 'list'), lines.join('\n') + '\n');
    const env = { ...process.env, SOE_BIND_CHECK: join(dir, 'list'), SOE_BIND_CHECK_FUZZ: fuzz, ...(sweep ? { SOE_BIND_CHECK_SWEEP: '1' } : {}), SDL_VIDEODRIVER: 'dummy', SDL_AUDIODRIVER: 'dummy',
        SOE_WS_ALIVE: '0', SOE_CHEATS: '0', SOE_GOD_MODE: '0', SOE_ROOM_TOUR: '0', SOE_CONVENIENCE: '0' };
    // `ulimit -s`: a tail run as C nests on the host's stack here, where no scheduler takes it up (TAIL_NEST); 1 GB, for a variant may never end
    const child = spawn('/bin/sh', ['-c', 'ulimit -s 1048576 2>/dev/null || ulimit -s hard 2>/dev/null; exec "$0" "$1"', join(dir, 'game'), resolve(rom)], { cwd: dir, env });
    let said = '', err = '';
    child.stdout.on('data', b => { said += b; }); child.stderr.on('data', b => { err = (err + b).slice(-2000); });
    const code = await new Promise(done => child.on('close', done));
    let cur = '';
    for (const l of said.split('\n')) {
        const m = /^(\w+) real /.exec(l);
        if (m && src.has(m[1])) { cur = m[1]; text.set(cur, [`${l}  (${src.get(cur)} states)`]); } else if (cur && l.startsWith('  ')) text.get(cur)!.push(l);
    }
    for (const r of list) if (!text.has(r.name)) text.set(r.name, [`${r.name} NOT CHECKED (exit ${code}): ${err.trim().split('\n').pop()}`]);
}
const todo: Row[][] = [];
for (let i = 0; i < rows.length; i += 12) todo.push(rows.slice(i, i + 12));
await Promise.all(Array.from({ length: jobs }, async (_, j) => { for (let b; (b = todo.shift());) await batch(b, j); }));
rmSync(tmp, { recursive: true, force: true });

let same = 0, real = 0, variant = 0, clock = 0, none = 0;
for (const r of rows) {
    const t = text.get(r.name)!, m = /real (\d+)\/(\d+) fuzz (\d+)\/(\d+) clock (\d+)\/(\d+) io \d+ stop (\d+)\/(\d+)/.exec(t[0]);
    const n = m?.slice(1).map(Number) ?? [];
    if (!m || (!n[1] && !n[3])) { none++; if (only.length) console.log(t.join('\n')); continue; }
    if (n[0] !== n[1]) real++; else if (n[2] !== n[3] || n[6] !== n[7]) variant++; else if (n[4] !== n[5]) clock++; else same++;
    if (only.length || n[0] !== n[1] || n[2] !== n[3] || n[4] !== n[5] || n[6] !== n[7]) console.log(t.join('\n'));
}
if (out) writeFileSync(out, rows.flatMap(r => text.get(r.name)!).join('\n') + '\n');
console.log(`${rows.length} rows: ${same} the same in every state; ${real} differ in a state as recorded, ${variant} in a random variant only, ${clock} in the clock only; ${none} could not be compared`);
process.exit(real ? 1 : 0);
