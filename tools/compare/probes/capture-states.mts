// Entry states of unbound routines from a replay, as everscript-vscode's gate G1 reads them (src/soe_state_capture.c): for
// routines the no-input reference of g1.mts never runs. The replay must be in sync with MesenCE, or the states are not the
// game's. Needs the interpreter-only build (docs/small-pack.md): compiled code would pass an entry unseen.
//
//   node tools/compare/probes/capture-states.mts <rom> <replay.mmo> --entries <file> --out <dir> [--exe path] [--max N] [--from N] [--to N]
//
//   --entries   one bus address in hex per line; --out: G1's folder, <everscript>/out/c-to-rom/states
//   --from      nothing before that frame: the entry state with which a replay parts (then probes/bind-check.mts on it)
// Writes <addr>-<replay>.bin per routine that ran (never committed: game memory) and prints how often each ran.
import { existsSync, mkdirSync, mkdtempSync, openSync, readSync, closeSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { basename, join, resolve } from 'node:path';
import { runRecomp } from '../recomp.mts';
import { readReplay } from '../replay.mts';
import { REPO } from '../paths.mts';

const HEADER = 24, WRAM = 0x20000, RECORD = HEADER + WRAM;
const args = process.argv.slice(2);
const opt = (name: string) => { const i = args.indexOf('--' + name); return i >= 0 ? args.splice(i, 2)[1] : undefined; };
const entries = opt('entries'), outDir = opt('out'), max = opt('max') ?? '16', toArg = opt('to'), from = opt('from');
const exe = resolve(opt('exe') ?? join(REPO, 'out/build-small/SecretOfEvermoreSNESRecomp'));
const [rom, replay] = args;
if (!rom || !replay || !entries || !outDir) {
    console.error('usage: capture-states.mts <rom> <replay> --entries <file> --out <dir> [--exe path] [--max N] [--from N] [--to N]'); process.exit(2);
}
if (!existsSync(exe)) { console.error(`no ${exe}: build the small pack first (docs/small-pack.md)`); process.exit(1); }

const raw = mkdtempSync(join(tmpdir(), 'soe-states-'));
const env = { SOE_STATE_CAPTURE: resolve(entries), SOE_STATE_CAPTURE_OUT: raw, SOE_STATE_CAPTURE_MAX: max,
    ...(from ? { SOE_STATE_CAPTURE_FROM: from } : {}), SNESRECOMP_WLOG_STATE: '1' };   // the interpreter then keeps g_cpu at the registers before each instruction
Object.assign(process.env, env);
const to = toArg ? +toArg : readReplay(replay).count;
await runRecomp({ exe, rom: resolve(rom), to, regions: ['wram'], stride: 1_000_000, replay, atNmi: true }, () => {}).done;

mkdirSync(outDir, { recursive: true });
const tag = basename(replay).replace(/\.[^.]+$/, '');
let files = 0;
for (const f of readdirSync(raw).filter(f => f.endsWith('.raw'))) {
    const path = join(raw, f), n = Math.floor(statSync(path).size / RECORD), fd = openSync(path, 'r');
    const meta: object[] = [], wrams: Buffer[] = [];
    for (let i = 0; i < n; i++) {
        const b = Buffer.alloc(RECORD);
        readSync(fd, b, 0, RECORD, i * RECORD);
        meta.push({ frame: b.readUInt32LE(0), after: null, regs: {
            a: b.readUInt16LE(8), x: b.readUInt16LE(10), y: b.readUInt16LE(12), s: b.readUInt16LE(14), d: b.readUInt16LE(16),
            db: b[18], p: b[19], pb: b[6], pc: b.readUInt16LE(4) } });
        wrams.push(b.subarray(HEADER));
    }
    closeSync(fd);
    const head = Buffer.from(JSON.stringify(meta)), len = Buffer.alloc(4);
    len.writeUInt32LE(head.length);
    writeFileSync(join(outDir, `${parseInt(f, 16).toString(16)}-${tag}.bin`), Buffer.concat([len, head, ...wrams]));
    files++;
}
const counts = readFileSync(join(raw, 'counts.txt'), 'utf8');
writeFileSync(join(outDir, `counts-${tag}.txt`), counts);
rmSync(raw, { recursive: true, force: true });
const ran = counts.trim().split('\n').filter(l => +l.split(' ')[1] > 0).length;
console.log(`${tag}: ${ran} of ${counts.trim().split('\n').length} entries ran; ${files} state files in ${outDir}`);
