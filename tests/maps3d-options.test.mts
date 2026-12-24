// The options of the 3D maps (their manifest) and what the code asks for (src/soe_maps3d.c) are the same, with the same words and defaults.
// No ROM. Run: node tests/maps3d-options.test.mts
import assert from 'node:assert';
import { readFileSync } from 'node:fs';
import { join, resolve } from 'node:path';

const root = resolve(import.meta.dirname, '..'), read = (path: string): string => readFileSync(join(root, path), 'utf8');
const code = read('src/soe_maps3d.c'), manifest = read('mods/preloaded/packages/soe.enhancement.maps3d/1.0.0/manifest.toml'), page = read('docs/mods/maps3d.md');
const field = (text: string, name: string): string => text.match(new RegExp(`^${name} = "?(.*?)"?$`, 'm'))?.[1] ?? '';
const options = manifest.split(/^\[\[(?:option|plugin|feature|target)\]\]$/m).filter(b => field(b, 'label')).map(b => ({ id: field(b, 'id'), feature: field(b, 'feature'), type: field(b, 'type'),
    label: field(b, 'label'), group: field(b, 'group'), default: field(b, 'default'), values: [...b.matchAll(/^value = "(.*?)"$/gm)].map(m => m[1]) })).filter(o => o.feature === 'maps3d');
assert.ok(options.length > 20);

/** `Option("light", ...)`, `Yes("rain", ...)`, `Choice("sun", ...)`: every one has its checkbox or list, and the other way round. */
const asked = new Set([...code.matchAll(/\b(?:Option|Yes|Choice)\("(\w+)"/g)].map(m => m[1]));
assert.deepEqual([...asked].sort(), options.map(o => o.id).sort());

for (const o of options) {
    if (o.type === 'choice') {
        assert.ok(o.values.includes(o.default), `${o.id}: default ${o.default}`);
        const list = code.match(new RegExp(`\\.${o.id} = (?:\\(\\w+\\))?Choice\\("${o.id}", "\\w+", (\\w+), \\w+, (\\w+)\\)`));
        if (!list) continue;
        const words = [...code.match(new RegExp(`${list[1]}\\[\\w*\\] = \\{([^}]*)\\}`))![1].matchAll(/"(\w+)"/g)].map(m => m[1]);
        assert.deepEqual(words, o.values, o.id);
        /* kWeatherChanging, kThunderGentle, kSandAtTimes: the default without a setting is the one the launcher shows. */
        const at = { kWeatherChanging: 'changing', kSunDrawn: 'drawn', kThunderGentle: 'gentle', kSandAtTimes: 'sometimes' }[list[2]];
        assert.equal(at, o.default, o.id);
    } else assert.equal(o.default, 'true', o.id);
    assert.ok(page.includes(o.label), `docs/mods/maps3d.md names ${o.label}`);
}
const groups = new Map<string, number>();
for (const o of options) if (o.group) groups.set(o.group, (groups.get(o.group) ?? 0) + 1);
assert.deepEqual([...groups.keys()], ['Weather', 'Environment']);
console.log(`ok   ${options.length} options, ${[...groups].map(([g, n]) => `${n} ${g}`).join(', ')}`);
