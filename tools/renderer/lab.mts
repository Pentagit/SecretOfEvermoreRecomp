// The 3D maps lab: build the mod apart from everyone else's build, walk into any room headless, look at it, compare, replay.
// How to work with it: .agents/skills/maps3d/SKILL.md. Everything lands in out/renderer/lab/ (ignored: pictures hold the game's art).
//
//   node tools/renderer/lab.mts build                        # clone of build/ once, then only src/soe_maps3d*.c, ~5 s, and what others committed since
//   node tools/renderer/lab.mts go <room ...> --from <everscript>       # a save state in each room, through the script of a door
//        [--wait 700]: frames after the door. A room whose enter script sends the Boy on needs fewer
//        [--door 1]: that one of its doors, with what its script sets first. A map of several huts or caves shows the one the door names
//   node tools/renderer/lab.mts empty <room[@x,y] ...>        # the same without the room's own script: teleport, fade in, nobody there.
//        For rooms no door leads into, or whose script leads on. What the script would set (palette, objects) is missing
//   node tools/renderer/lab.mts look <room[@x,y] ...> [--out name] [--frame 280] [--cols 3] [--view grid|shape|bones] [--script file]
//   node tools/renderer/lab.mts flat <room[@x,y] ...>        # the flat picture against a run without the mod
//   node tools/renderer/lab.mts sync                         # the recorded replays, each plain and with widescreen + 3D
//   node tools/renderer/lab.mts play                         # checked: copies the lab's program to build/, as ...-3d
//   SOE_LAB=<name> node tools/renderer/lab.mts freeze        # a lab of one's own: keeps today's program; look, flat and go with the same SOE_LAB use it
//   x,y: where the Boy is put, in room pixels (God mode is on: he may stand anywhere). SOE_MAPS3D_* pass through.
import { execFileSync, spawn } from 'node:child_process';
import { constants, copyFileSync, cpSync, existsSync, linkSync, mkdirSync, readFileSync, readdirSync, renameSync, rmSync, statSync, symlinkSync, writeFileSync } from 'node:fs';
import { cpus } from 'node:os';
import { basename, join, resolve } from 'node:path';
import { REPO, defaultRom } from '../compare/paths.mts';
import { png } from './shots.mts';

// SOE_LAB=<name>: a lab of one's own beside this one, with a program that stays the same while others build (`freeze`), its own runs and sheets.
const OWN = (process.env.SOE_LAB ?? '').replace(/[^\w-]/g, '');
export const LAB = join(REPO, 'out/renderer/lab'), WORK = OWN ? join(LAB, `lab-${OWN}`) : LAB, BUILD = join(LAB, 'build'), GAME = 'SecretOfEvermoreSNESRecomp', EXE = OWN ? join(WORK, GAME) : join(BUILD, GAME), STATES = join(LAB, 'states');
const JOBS = Math.min(4, cpus().length, +(process.env.SOE_LAB_JOBS || 4)), OBJECTS = 'CMakeFiles/SecretOfEvermoreSNESRecomp.dir';
type Run = { name: string; state?: string; script: string; env?: Record<string, string>; frame?: number; rom?: string; timeout?: number };

/* ---- scripts and WRAM, pure: tests/rooms-3d.test.mts ---- */

const word = (v: number): string => Buffer.from([v & 255, v >> 8 & 255]).toString('hex');

/** `06` or `06@430,960`. */
export function place(text: string): { room: string; x?: number; y?: number; name: string } {
    const m = text.toLowerCase().match(/^(?:0x)?([0-9a-f]{1,2})(?:@(\d+),(\d+))?$/);
    if (!m) throw new Error(`${text}: a room in hex, or room@x,y`);
    const room = m[1].padStart(2, '0');
    return m[2] ? { room, x: +m[2], y: +m[3], name: `${room}-${m[2]}-${m[3]}` } : { room, name: room };
}

/** Load the state, put the Boy (and the Dog beside him) somewhere, let the room settle, dump. Fast-forward shifts animations by a frame. */
export function standScript(at: { x?: number; y?: number }, frames: number, turbo = true): string {
    const put = at.x === undefined ? [] : [[0x4EA3, at.x], [0x4EA5, at.y!], [0x4F51, at.x - 20], [0x4F53, at.y! + 6]].map(([a, v]) => `pokefor ${a.toString(16)} ${word(v)} 3`);
    return ['loadstate 0', ...turbo ? ['turbo on'] : [], 'wait 10', ...put, `wait ${frames + 20}`, 'dump z', 'quit', ''].join('\n');
}

/** The script engine starts what lies in a free slot: 20 slots of 79 bytes at $28FC, the running ones listed at $2F28, `$86` bytes long. */
export function doorScript(wram: Uint8Array, address: number, frames = 700): string {
    const W = (a: number): number => wram[a] | wram[a + 1] << 8;
    let slot = -1;
    for (let i = 19; i >= 0 && slot < 0; i--) if (!W(0x28FC + 79 * i + 3)) slot = 0x28FC + 79 * i;
    if (slot < 0) throw new Error('no free script slot in the state one starts from');
    const end = W(0x86), entry = Buffer.alloc(79);
    entry.writeUIntLE(address, 0, 3), entry[3] = 2;
    return ['loadstate 0', 'turbo on', 'wait 60', `poke ${slot.toString(16)} ${entry.toString('hex')}`, `poke ${(0x2F28 + end).toString(16)} ${word(slot)}0000`,
        `poke 86 ${word(end + 2)}`, `wait ${frames}`, 'dump z', 'savestate 1', 'wait 10', 'quit', ''].join('\n');
}

/* ---- the private build ---- */

const clone = (from: string, to: string): void => cpSync(from, to, { recursive: true, verbatimSymlinks: true, mode: constants.COPYFILE_FICLONE });

function build(): void {
    const fresh = !existsSync(BUILD);     // its objects are as new as the copy, and still made from older sources
    if (fresh) {
        const whole = join(REPO, 'build');
        if (!existsSync(join(whole, GAME))) throw new Error('no whole build yet in build/: docs/setup.md');
        mkdirSync(LAB, { recursive: true });
        clone(whole, BUILD);
    }
    const flags = readFileSync(join(BUILD, OBJECTS, 'flags.make'), 'utf8'), flag = (k: string): string => flags.match(new RegExp(`^${k} = (.*)$`, 'm'))?.[1] ?? '';
    // What CMakeLists.txt adds for a single file stands apart: without it the lab once measured, and drew, with -O1.
    const own = (f: string): string => (flags.match(new RegExp(`/src/${f.replace('.', '\\.')}\\.o_OPTIONS = (.*)$`, 'm'))?.[1] ?? '').replaceAll(';', ' ');
    const src = join(REPO, 'src'), ours = readdirSync(src).filter(f => f.startsWith('soe_maps3d')), time = (f: string): number => existsSync(f) ? statSync(f).mtimeMs : 0;
    // A header concerns every file, a table (.inc) only the one that includes it.
    const shared = Math.max(...ours.filter(f => f.endsWith('.h')).map(f => time(join(src, f)))), tables = ours.filter(f => f.endsWith('.inc'));
    const newest = (f: string): number => { const text = readFileSync(join(src, f), 'utf8'); return Math.max(shared, time(join(src, f)), ...tables.filter(t => text.includes(`"${t}"`)).map(t => time(join(src, t)))); };
    const old = ours.filter(f => f.endsWith('.c')).filter(f => fresh || time(join(BUILD, OBJECTS, 'src', `${f}.o`)) <= newest(f));
    // The other files of src/ are as old as the copy: `play` once gave the owner a room tour from before its fix. Committed changes join, half-done ones do not.
    const made = (f: string): number => time(join(fresh ? join(REPO, 'build') : BUILD, OBJECTS, 'src', `${f}.o`));
    const others = readdirSync(src).filter(f => f.endsWith('.c') && !ours.includes(f) && made(f) && made(f) <= time(join(src, f)));
    const half = others.length ? execFileSync('git', ['diff', '--name-only', 'HEAD', '--', ...others.map(f => `src/${f}`)], { cwd: REPO, encoding: 'utf8' }).split('\n') : [];
    old.push(...others.filter(f => !half.includes(`src/${f}`)));
    // One shell runs them side by side; `wait` hides their exit codes, so each leaves a mark when it fails.
    const failed = join(BUILD, 'failed');
    rmSync(failed, { force: true });
    const cc = old.map(f => `(/usr/bin/cc ${flag('C_DEFINES')} ${flag('C_INCLUDES')} ${flag('C_FLAGS')} ${own(f)} -c '${join(src, f)}' -o ${OBJECTS}/src/${f}.o || echo ${f} >> failed) &`).join('\n');
    execFileSync('/bin/sh', ['-c', `${cc}\nwait`], { cwd: BUILD, stdio: 'inherit' });
    if (existsSync(failed)) { for (const f of old) rmSync(join(BUILD, OBJECTS, 'src', `${f}.o`), { force: true }); throw new Error(`does not compile: ${readFileSync(failed, 'utf8').trim()}`); }
    if (old.length) {
        // The copy's list of objects is as old as the copy: a source file added since then joins it here.
        const list = join(BUILD, OBJECTS, 'link.txt'), was = readFileSync(list, 'utf8'), added = ours.filter(f => f.endsWith('.c') && !was.includes(`/src/${f}.o`));
        if (added.length) writeFileSync(list, was.replace(/\S*\/src\/soe_maps3d\.c\.o/, m => [m, ...added.map(f => m.replace('soe_maps3d.c', f))].join(' ')));
        execFileSync('/bin/sh', [join(OBJECTS, 'link.txt')], { cwd: BUILD, stdio: 'inherit' });
        // The runs of the program before this one: each holds on to its 180 MB. The sheets lie beside them and stay.
        rmSync(join(LAB, 'runs'), { recursive: true, force: true });
    }
    clone(join(REPO, 'mods/preloaded/packages'), join(BUILD, 'mods/preloaded/packages'));
    console.log(old.length ? `built: ${old.join(' ')}` : 'nothing to do');
}

/** The common lab's program as it is now, for this lab alone. */
function freeze(): void {
    mkdirSync(WORK, { recursive: true });
    copyFileSync(join(BUILD, GAME), `${EXE}.new`, constants.COPYFILE_FICLONE);
    renameSync(`${EXE}.new`, EXE);
    console.log(EXE);
}

/** One copy per build, hard-linked into every run: macOS checks a program once per file, with a window on the screen. */
function program(): string {
    if (!existsSync(EXE)) throw new Error('no program: run `lab.mts build` first');
    const s = statSync(EXE), dir = join(WORK, 'bin'), file = join(dir, `${s.ino}-${Math.round(s.mtimeMs)}`);
    if (existsSync(file)) return file;
    mkdirSync(dir, { recursive: true });
    for (const f of readdirSync(dir)) rmSync(join(dir, f), { force: true, recursive: true });
    copyFileSync(EXE, file, constants.COPYFILE_FICLONE);
    try { execFileSync(file, ['--help'], { cwd: dir, stdio: 'ignore', timeout: 60000 }); } catch { /* only the first start counts */ }
    return file;
}

/* ---- runs ---- */

export async function run(job: Run): Promise<string> {
    const dir = join(WORK, 'runs', job.name), rom = job.rom ?? defaultRom();
    rmSync(dir, { recursive: true, force: true });
    if (!rom) throw new Error('no ROM: rom.cfg or SNESRECOMP_ROM');
    if (job.state && !existsSync(job.state)) throw new Error(`no state ${basename(job.state)}: run \`lab.mts go ${basename(job.state, '.sav')}\` first`);
    for (const d of ['saves', 'dump', 'shot', 'mods/preloaded']) mkdirSync(join(dir, d), { recursive: true });
    linkSync(program(), join(dir, 'game'));
    symlinkSync(join(BUILD, 'assets'), join(dir, 'assets'));
    // No state.toml: only what the environment switches on.
    // A changed ROM is refused as long as there is a list of mods; one that cannot be read means: no mods.
    if (job.rom) { mkdirSync(join(dir, 'mods/preloaded/packages/none/1.0.0'), { recursive: true }); writeFileSync(join(dir, 'mods/preloaded/packages/none/1.0.0/manifest.toml'), 'none'); writeFileSync(join(dir, 'mods/preloaded/state.toml'), 'none'); }
    else clone(join(BUILD, 'mods/preloaded/packages'), join(dir, 'mods/preloaded/packages'));
    writeFileSync(join(dir, 'config.ini'), readFileSync(join(BUILD, 'config.ini'), 'utf8').replace(/^Autosave.*$/m, 'Autosave = 0'));
    if (existsSync(join(BUILD, 'keybinds.ini'))) copyFileSync(join(BUILD, 'keybinds.ini'), join(dir, 'keybinds.ini'));
    if (job.state) copyFileSync(job.state, join(dir, 'saves/save0.sav'));
    writeFileSync(join(dir, 'script.txt'), job.script);
    const env = { ...(job.rom ? {} : { SOE_GOD_MODE: '1', SOE_MAPS3D: '1' }), SOE_MAPS3D_DEBUG: '1', SOE_MAPS3D_VIEW: 'game', SOE_MAPS3D_LOG: '1', ...process.env, SDL_VIDEODRIVER: 'dummy', SDL_VIDEO_DRIVER: 'dummy',
        SDL_AUDIODRIVER: 'dummy', SDL_AUDIO_DRIVER: 'dummy', SNESRECOMP_DUMP_DIR: join(dir, 'dump'), SOE_MAPS3D_SHOT: join(dir, 'shot'), SOE_MAPS3D_SHOT_FRAMES: String(job.frame ?? 0), ...job.env };
    const child = spawn('./game', ['--no-launcher', '--script', 'script.txt', rom], { cwd: dir, env, stdio: ['ignore', 'pipe', 'pipe'], timeout: job.timeout ?? 100000 });
    let log = '';
    child.stdout.on('data', d => log += d), child.stderr.on('data', d => log += d);
    const code = await new Promise(done => child.on('close', done));
    writeFileSync(join(dir, 'run.log'), log);
    // The game can crash and still leave with 0.
    if (code !== 0 || /\[brk\]/.test(log)) throw new Error(`${job.name}: ${code !== 0 ? `exit ${code}` : 'the game crashed (BRK)'}, see ${join(dir, 'run.log')}`);
    return dir;
}

/** At most four at a time; one that fails is named and does not stop the others. */
export async function each<T>(list: T[], work: (item: T) => Promise<void>): Promise<void> {
    const todo = [...list];
    await Promise.all(Array.from({ length: Math.min(JOBS, todo.length) }, async () => { for (let i = todo.shift(); i !== undefined; i = todo.shift()) await work(i).catch(e => { console.error((e as Error).message); process.exitCode = 1; }); }));
}

/** Pictures of one size side by side; the title line is the caller's: the names in reading order. */
function sheet(file: string, pics: { width: number; data: Buffer }[], cols: number): void {
    const w = Math.max(...pics.map(p => p.width)) + 6, h = Math.max(...pics.map(p => p.data.length / 4 / p.width)) + 6, wide = Math.min(cols, pics.length) * w;
    const out = Buffer.alloc(wide * h * Math.ceil(pics.length / cols) * 4, 90);
    pics.forEach((p, n) => { for (let y = 0; y < p.data.length / 4 / p.width; y++) p.data.copy(out, ((Math.floor(n / cols) * h + y) * wide + n % cols * w) * 4, y * p.width * 4, (y + 1) * p.width * 4); });
    writeFileSync(file, png(out, wide));
}

async function go(rooms: string[], from: string | undefined, frames: number, only?: number): Promise<void> {
    if (!from) throw new Error('--from <everscript>: its door graph says which script leads into a room');
    const graph = join(resolve(from), 'out/door-graph.json');
    if (!existsSync(graph)) throw new Error(`${graph} is missing: npm run door:graph there`);
    const edges = (JSON.parse(readFileSync(graph, 'utf8')) as { edges: { targetMap: number; sourceMap: number; changeMapAt: number; scriptEntry: number }[] }).edges;
    mkdirSync(STATES, { recursive: true });
    // Any room where the Boy can walk does as a start; 08 has been the one.
    const start = ['08', ...readdirSync(STATES).map(f => basename(f, '.sav'))].map(r => join(STATES, `${r}.sav`)).find(existsSync);
    if (!start) throw new Error(`no state to start from: put one of a walkable room into ${STATES}/08.sav (docs/headless-exploration.md)`);
    const wram = readFileSync(join(await run({ name: 'go-start', state: start, script: 'loadstate 0\nturbo on\nwait 60\ndump z\nquit\n' }), 'dump/z.wram.bin'));
    await each(rooms.map(r => place(r).room), async room => {
        const id = parseInt(room, 16), doors = edges.filter(e => e.targetMap === id && e.changeMapAt);
        for (const door of only === undefined ? doors.slice(0, 4) : doors.slice(only, only + 1)) {
            const dir = await run({ name: `go-${room}`, state: start, script: doorScript(wram, only === undefined ? door.changeMapAt : door.scriptEntry, frames) }), now = readFileSync(join(dir, 'dump/z.wram.bin'));
            const there = now[0xADB];
            if (there !== id) { console.log(`${room}: the door at ${door.changeMapAt.toString(16)} led to ${there.toString(16)}`); continue; }
            copyFileSync(join(dir, 'saves/save1.sav'), join(STATES, `${room}.sav`));
            console.log(`${room}: from ${door.sourceMap.toString(16)}, the Boy at ${now.readUInt16LE(0x4EA3)},${now.readUInt16LE(0x4EA5)}`);
            return;
        }
        console.log(`${room}: ${doors.length ? 'none of its doors led there' : 'no door leads there'}`), process.exitCode = 1;
    });
}

/** A copy of the ROM in which a room's enter script only fades in (call_id $36), with a teleport into the room right behind it. */
export function emptyRoomRom(rom: Uint8Array, room: number, x: number, y: number): { rom: Buffer; teleport: number } {
    const out = Buffer.from(rom), head = out.length % 0x8000, at = (r: number): number => head + 0x12801B + 5 * r;
    if (!out.readUIntLE(at(room), 3)) out.copy(out, at(room), at(0), at(0) + 3);      // no script of its own: borrow the title's
    const packed = out.readUIntLE(at(room), 3);
    const enter = 0x928000 + (packed & 0x7FFF) + ((packed & 0xFF8000) << 1);
    Buffer.from([0xA3, 0x36, 0x00, 0x22, x >> 3, y >> 3, room, 0x00, 0x00]).copy(out, head + (enter & 0x3FFFFF));
    return { rom: out, teleport: enter + 3 };
}

async function empty(places: string[], frames: number): Promise<void> {
    const start = join(STATES, '08.sav'), rom = readFileSync(defaultRom() ?? '');
    const wram = readFileSync(join(await run({ name: 'go-start', state: start, script: 'loadstate 0\nturbo on\nwait 60\ndump z\nquit\n' }), 'dump/z.wram.bin'));
    await each(places.map(place), async p => {
        const id = parseInt(p.room, 16), made = emptyRoomRom(rom, id, p.x ?? 128, p.y ?? 128), file = join(LAB, `empty-${p.room}.sfc`);
        writeFileSync(file, made.rom);
        try {
            const dir = await run({ name: `go-${p.room}`, state: start, rom: file, script: doorScript(wram, made.teleport, frames) }), now = readFileSync(join(dir, 'dump/z.wram.bin'));
            if (now[0xADB] !== id) { console.log(`${p.room}: ended in ${now[0xADB].toString(16)}`), process.exitCode = 1; return; }
            copyFileSync(join(dir, 'saves/save1.sav'), join(STATES, `${p.room}.sav`));
            console.log(`${p.room}: empty, the Boy at ${now.readUInt16LE(0x4EA3)},${now.readUInt16LE(0x4EA5)}`);
        } finally { rmSync(file, { force: true }); }
    });
}

async function look(places: string[], opt: Record<string, string>): Promise<void> {
    const at = places.map(place), frame = +(opt.frame ?? 280), pics: { width: number; data: Buffer }[] = [];
    await each(at.map((p, n) => ({ p, n })), async ({ p, n }) => {
        const dir = await run({ name: `look-${p.name}`, state: join(STATES, `${p.room}.sav`), frame, script: opt.script ? readFileSync(opt.script, 'utf8') : standScript(p, frame), env: opt.view ? { SOE_MAPS3D_VIEW: opt.view } : {} });
        const shot = readdirSync(join(dir, 'shot')).find(f => f.startsWith(`${frame}-window-`));
        if (!shot) throw new Error(`${p.name}: the mod drew nothing at frame ${frame}, see ${join(dir, 'run.log')}`);
        pics[n] = { width: +shot.match(/-(\d+)\.bgrx/)![1], data: readFileSync(join(dir, 'shot', shot)) };
        console.log(`${p.name}: ${readFileSync(join(dir, 'run.log'), 'utf8').match(/[\d.]+ ms a frame, worst [\d.]+/g)?.at(-1) ?? 'no time'}`);
    });
    // The skeleton view says what is wrong with the net: docs/renderer/bones.md.
    for (const p of opt.view === 'bones' ? at : []) console.log(readFileSync(join(WORK, 'runs', `look-${p.name}`, 'run.log'), 'utf8').match(/room \$.. faults: .*/g)?.at(-1) ?? `${p.name}: no faults measured`);
    const file = join(WORK, `${opt.out ?? 'look'}.png`), seen = at.filter((_, n) => pics[n]);
    if (!seen.length) return;
    sheet(file, pics.filter(Boolean), +(opt.cols ?? 3));
    console.log(`${file}: ${seen.map(p => p.name).join('  ')}`);
}

async function flat(places: string[]): Promise<void> {
    const off = { SOE_MAPS3D_DEPTH: '2d', SOE_MAPS3D_LIGHT: 'off', SOE_MAPS3D_WATER: '0', SOE_MAPS3D_SMOKE: '0', SOE_MAPS3D_SCALE: '1' };
    const at = places.map(place), pic = (n: string): Buffer => readFileSync(join(WORK, 'runs', n, 'dump/z.fb.bgrx'));
    await each(at.flatMap(p => [0, 1].map(m => ({ p, m }))), async ({ p, m }) => {
        await run({ name: `flat${m}-${p.name}`, state: join(STATES, `${p.room}.sav`), script: standScript(p, 280, false), env: { ...off, SOE_MAPS3D: String(m) } });
    });
    for (const p of at) {
        if (![0, 1].every(m => existsSync(join(WORK, 'runs', `flat${m}-${p.name}`, 'dump/z.fb.bgrx')))) continue;
        const a = pic(`flat0-${p.name}`), b = pic(`flat1-${p.name}`);
        let n = 0, x0 = 256, y0 = 256, x1 = 0, y1 = 0;
        for (let i = 0; i < a.length; i += 4) if ([0, 1, 2].some(k => Math.abs(a[i + k] - b[i + k]) > 2)) { const x = i / 4 % 256, y = Math.floor(i / 1024); n++, x0 = Math.min(x0, x), x1 = Math.max(x1, x), y0 = Math.min(y0, y), y1 = Math.max(y1, y); }
        console.log(`${p.name}: ${(n * 400 / a.length).toFixed(2)} %${n ? ` between ${x0},${y0} and ${x1},${y1}` : ''}`);
    }
}

async function sync(): Promise<void> {
    const all = { SOE_WIDESCREEN: '1', SNESRECOMP_WS_EXTRA: '96', SOE_HUD: '1', SOE_HUD_POSITION: 'top', SOE_HUD_LAYOUT: 'edges', SOE_DEBUG_OVERLAY: '1', SOE_MAPS3D: '1', SOE_MAPS3D_SCALE: '1' };
    const jobs = ['01-no-inputs-1-loop', '02-new-game-to-flowers'].flatMap(r => [{ r, env: {}, how: 'plain' }, { r, env: all, how: 'widescreen and 3D' }]);
    await each(jobs, async ({ r, env, how }) => {
        const child = spawn('bash', [join(REPO, 'tests/replay_recorded.sh'), EXE, defaultRom() ?? '', r], { env: { ...process.env, ...env }, stdio: ['ignore', 'pipe', 'pipe'] });
        let log = '';
        child.stdout.on('data', d => log += d), child.stderr.on('data', d => log += d);
        const code = await new Promise(done => child.on('close', done));
        console.log(`${r}, ${how}: exit ${code}${code ? `\n${log.slice(-600)}` : ''}`);
        if (code) process.exitCode = 1;
    });
}

/** The owner's copy: beside whatever build/ holds, swapped in one step so that a running game keeps its own file. */
function play(): void {
    const to = join(REPO, 'build', `${GAME}-3d`), next = join(REPO, 'build', '.new-3d'), packs = 'mods/preloaded/packages';
    copyFileSync(EXE, next, constants.COPYFILE_FICLONE);
    renameSync(next, to);
    clone(join(BUILD, packs), join(REPO, 'build', packs));
    console.log(to);
}

async function main(argv: string[]): Promise<void> {
    const names: string[] = [], opt: Record<string, string> = {};
    for (let i = 1; i < argv.length; i++) if (argv[i].startsWith('--')) opt[argv[i].slice(2)] = argv[++i]; else names.push(argv[i]);
    if (OWN && (argv[0] === 'build' || argv[0] === 'play')) throw new Error(`${argv[0]}: not in the lab ${OWN}, only in the common one (unset SOE_LAB)`);
    if (argv[0] === 'build') build();
    else if (argv[0] === 'freeze' && OWN) freeze();
    else if (argv[0] === 'go' && names.length) await go(names, opt.from ?? process.env.EVERSCRIPT, +(opt.wait ?? 700), opt.door === undefined ? undefined : +opt.door);
    else if (argv[0] === 'empty' && names.length) await empty(names, +(opt.wait ?? 700));
    else if (argv[0] === 'look' && names.length) await look(names, opt);
    else if (argv[0] === 'flat' && names.length) await flat(names);
    else if (argv[0] === 'sync') await sync();
    else if (argv[0] === 'play') play();
    else console.log(readFileSync(import.meta.filename, 'utf8').split('\n').filter(l => l.startsWith('//')).map(l => l.slice(3)).join('\n'));
}

if (process.argv[1] && resolve(process.argv[1]) === import.meta.filename) await main(process.argv.slice(2)).catch(e => { console.error((e as Error).message); process.exitCode = 1; });
