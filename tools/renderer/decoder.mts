// The room decoder and the ROM for the picture tool, both from an everscript-vscode checkout: --from <path> or
// EVERSCRIPT=<path>, as tools/import.mts. Only the tool and the ROM check need it; the build and ctest never do. In the
// game the same data comes out of WRAM and VRAM (docs/renderer/README.md §9).
import { createRequire } from 'node:module';
import { existsSync, readFileSync } from 'node:fs';
import { join, resolve } from 'node:path';

export interface Decoder { maps: any; rom: Uint8Array; encodePng: (width: number, height: number, rgba: Uint8Array) => Uint8Array }

export function openDecoder(argv: string[] = process.argv): Decoder {
    const i = argv.indexOf('--from');
    const from = i >= 0 ? argv[i + 1] : process.env.EVERSCRIPT;
    const fail = (why: string): never => { console.error('renderer: ' + why); process.exit(2); };
    if (!from) return fail('name the everscript-vscode checkout: --from <path> or EVERSCRIPT=<path>');
    const dist = join(resolve(from), 'dist');
    if (!existsSync(join(dist, 'games'))) return fail(`no build in ${dist}: run \`npm run build:ts\` there`);
    const require = createRequire(import.meta.url);
    require(join(dist, 'games')).registerGames();
    const file = require(join(dist, 'platform')).baseRom('evermore')?.path;
    if (!file) return fail('no Evermore ROM in the ROM library (npm run roms -- add <path>, there)');
    return { maps: require(join(dist, 'games/evermore/maps')), rom: readFileSync(file), encodePng: require(join(dist, 'platform/png')).encodePng };
}
