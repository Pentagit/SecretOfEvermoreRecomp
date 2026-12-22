// What a picture cannot say about its own shape, in as few numbers as possible (docs/renderer/README.md §5).
// Keyed by tile graphic, so one entry serves every room that draws the same thing.

export interface ShapeHint {
    name: string;
    /** How much the artist flattened the thing's circles: ellipse height / width as drawn. */
    squash: number;
    /** The top is a surface you look down on (a table), not a dome that closes (a gourd). */
    flatTop: boolean;
}
export interface RoomProfile {
    kind: 'interior';
    name: string;
    /** Terrain colours that are wall; the last one going down a column is the wall's foot. */
    wall: number[][];
    /** Terrain colours that are floor; the last one going down a column is the room's front edge. */
    floor: number[][];
    /** Pixel columns of the doorway, open to the front. */
    door: [number, number];
}

/** A round building, measured in the picture (pixels). */
export interface Building {
    /** First tile graphic of the canopy part it is drawn as. */
    graphic: number;
    /** Middle of the drum: its column, and the row where the drum's foot is widest. */
    x: number; base: number;
    radius: number; squash: number;
    /** What grows on the wall reaches this far out, and the roots this far below the foot. */
    ivy: number; roots: number;
    /** Roof edge: its height, its radius, and how far the straw hangs below it. */
    eaves: number; overhang: number; fringe: number;
}
export interface OutdoorProfile {
    kind: 'outdoor';
    name: string;
    /** Colours only the path has. */
    path: number[][];
    /** Unwalkable ground: a bank of this height over this many pixels, then up to `beyond` more. */
    rise: { bank: number; over: number; beyond: number };
    /** The leaves on top: height of their edge, and how much higher they get away from it. */
    canopy: { height: number; rise: number };
    building: Building;
}

export const SHAPES: Record<number, ShapeHint> = {
    0x106a: { name: 'stump table', squash: 0.4, flatTop: true },
    0x0e98: { name: 'gourd', squash: 0.3, flatTop: false },
    0x0eac: { name: 'opened gourd', squash: 0.35, flatTop: true },
    0x0f1b: { name: 'pot', squash: 0.3, flatTop: false },
    0x0f20: { name: 'opened pot', squash: 0.35, flatTop: true },
    0x1056: { name: 'bowl', squash: 0.4, flatTop: true },
};

export const PROFILES: Record<number, RoomProfile | OutdoorProfile> = {
    0x33: {
        kind: 'outdoor', name: 'Strong Heart\'s hut, outside',
        path: [[41, 33, 8], [33, 24, 16], [49, 41, 33], [33, 24, 0], [24, 16, 8]],
        rise: { bank: 26, over: 42, beyond: 12 },
        canopy: { height: 44, rise: 20 },
        building: { graphic: 0x9c, x: 152, base: 164, radius: 53, squash: 0.4, ivy: 3, roots: 4, eaves: 55, overhang: 68, fringe: 12 },
    },
    0x34: {
        kind: 'interior',
        name: 'Prehistoria hut',
        wall: [[99, 82, 66], [82, 66, 49], [66, 49, 41]],
        floor: [[24, 16, 24], [41, 41, 33], [57, 66, 41], [82, 90, 57]],
        door: [128, 160],
    },
};
