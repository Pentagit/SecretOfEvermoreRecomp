// A decoded room taken apart for 3D (docs/renderer/README.md §3): the empty shell, the flat decoration, the standing
// decoration and the light. Nothing here knows a room by its number; it reads the tile words, the layer priorities
// and the collision, through the decoder it is handed (decoder.mts).
export interface Image { width: number; height: number; data: Uint8Array }
/** mask: the black surround; light: added onto the terrain (a window's glow); flat: lies on walkable floor; standing: blocks the way. */
export type PartKind = 'mask' | 'light' | 'flat' | 'standing';
export interface Part { kind: PartKind; cells: [number, number][]; graphic: number; x0: number; y0: number; x1: number; y1: number }
export interface Scene { widthTiles: number; heightTiles: number; parts: Part[]; terrain: Image; clean: Image; canopy: Image; composite: Image; /** Per pixel, 1 where the Boy can stand. */ open: Uint8Array }

const PRIORITY = 0x2000;
const paletteOf = (word: number): number => (word >> 10) & 7;

/** The tile graphic a tilemap word shows: the stable name of a picture, whatever slot a room loaded it into. */
export function graphicOf(room: any, word: number): number {
    const c = word & 0x3ff;
    return room.tilePalette.concat(room.animatedTiles)[(c >> 5) * 8 + ((c & 31) >> 1)] ?? 0;
}

export const alphaAt = (img: Image, x: number, y: number): number =>
    x < 0 || y < 0 || x >= img.width || y >= img.height ? 0 : img.data[(y * img.width + x) * 4 + 3];

function cellHasPixels(img: Image, cx: number, cy: number): boolean {
    for (let y = cy * 16; y < cy * 16 + 16; y++) for (let x = cx * 16; x < cx * 16 + 16; x++) if (alphaAt(img, x, y)) return true;
    return false;
}

/** Touching canopy cells of one palette are one part; what kind it is follows from priority, border and collision. */
export function findParts(maps: any, room: any, canopy: Image): Part[] {
    const W = room.header.widthTiles, H = room.header.heightTiles;
    const words: number[][] = room.layer1VramWords;
    const seen = new Set<number>();
    const parts: Part[] = [];
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
        if (seen.has(y * W + x) || !cellHasPixels(canopy, x, y)) continue;
        const palette = paletteOf(words[y][x]);
        const cells: [number, number][] = [];
        const todo: [number, number][] = [[x, y]];
        seen.add(y * W + x);
        while (todo.length) {
            const [cx, cy] = todo.pop()!;
            cells.push([cx, cy]);
            for (const [nx, ny] of [[cx + 1, cy], [cx - 1, cy], [cx, cy + 1], [cx, cy - 1]]) {
                if (nx < 0 || ny < 0 || nx >= W || ny >= H || seen.has(ny * W + nx)) continue;
                if (paletteOf(words[ny][nx]) !== palette || !cellHasPixels(canopy, nx, ny)) continue;
                seen.add(ny * W + nx);
                todo.push([nx, ny]);
            }
        }
        parts.push({ kind: kindOf(maps, room, cells), cells, graphic: graphicOf(room, words[y][x]), ...bounds(canopy, cells) });
    }
    return parts;
}

function kindOf(maps: any, room: any, cells: [number, number][]): PartKind {
    const W = room.header.widthTiles, H = room.header.heightTiles;
    if (cells.some(([x, y]) => x === 0 || y === 0 || x === W - 1 || y === H - 1)) return 'mask';
    // The terrain wins the pixel and the canopy only reaches it through colour math.
    if (cells.every(([x, y]) => !(room.layer1VramWords[y][x] & PRIORITY) && (room.layer2VramWords[y][x] & PRIORITY))) return 'light';
    const blocked = cells.filter(([x, y]) => maps.passability(room.collisionWords[y][x], maps.tilePlane(room.collisionWords[y][x])) !== maps.OPEN);
    return blocked.length ? 'standing' : 'flat';
}

function bounds(img: Image, cells: [number, number][]): { x0: number; y0: number; x1: number; y1: number } {
    let x0 = Infinity, y0 = Infinity, x1 = -1, y1 = -1;
    for (const [cx, cy] of cells) for (let y = cy * 16; y < cy * 16 + 16; y++) for (let x = cx * 16; x < cx * 16 + 16; x++) {
        if (!alphaAt(img, x, y)) continue;
        x0 = Math.min(x0, x); x1 = Math.max(x1, x); y0 = Math.min(y0, y); y1 = Math.max(y1, y);
    }
    return { x0, y0, x1, y1 };
}

/** The room in these object states (`{ 0: 1 }` = object 0 opened), split. Call it again when a tile changes. */
export function buildScene(maps: any, rom: Uint8Array, decoded: any, states: Record<number, number> = {}): Scene {
    const room = maps.applyObjectStates(rom, decoded, states);
    const canopy: Image = maps.renderVramLayer(rom, room, room.layer1VramWords);
    const terrain: Image = maps.renderVramLayer(rom, room, room.layer2VramWords);
    const parts = findParts(maps, room, canopy);

    // The shell as the PPU would show it with the furniture carried out: colour math and surround stay.
    const emptied: Image = { ...canopy, data: canopy.data.slice() };
    for (const p of parts) if (p.kind === 'flat' || p.kind === 'standing') {
        for (const [cx, cy] of p.cells) for (let y = cy * 16; y < cy * 16 + 16; y++) emptied.data.fill(0, (y * canopy.width + cx * 16) * 4, (y * canopy.width + cx * 16 + 16) * 4);
    }
    return {
        widthTiles: room.header.widthTiles, heightTiles: room.header.heightTiles, parts, terrain, canopy,
        clean: maps.compositeLayers(room, emptied, terrain), composite: maps.compositeLayers(room, canopy, terrain), open: openPixels(maps, room),
    };
}

function openPixels(maps: any, room: any): Uint8Array {
    const W = room.header.widthTiles, H = room.header.heightTiles;
    const open = new Uint8Array(W * H * 256);
    for (let cy = 0; cy < H; cy++) for (let cx = 0; cx < W; cx++) {
        const word = room.collisionWords[cy][cx];
        const solid = maps.geometryMask(maps.passability(word, maps.tilePlane(word)));
        for (let y = 0; y < 16; y++) for (let x = 0; x < 16; x++) open[(cy * 16 + y) * W * 16 + cx * 16 + x] = solid[y * 16 + x] ? 0 : 1;
    }
    return open;
}
