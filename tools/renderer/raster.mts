// A small software rasteriser: textured triangles, depth buffer, nearest-pixel sampling. No GPU and no dependency, so a
// picture is the same everywhere and a test can compare it. The real renderer would hand the same meshes to a GPU.
import type { Image } from './scene.mts';
import type { Mesh, Vertex } from './mesh.mts';

/** World → [screen x, screen y, depth (larger = farther), w]. */
export type Camera = (v: Vertex) => [number, number, number, number];

/** The game's own projection: ground undistorted, height straight up the picture. */
export const gameCamera: Camera = ([x, y, z]) => [x, z - y, -(y + z), 1];

/** The game's framing with depth: a fixed 45° camera whose picture is stretched so that ground and height keep their full
 *  size, as the game draws them. `distance` in map pixels: far away it is `gameCamera`, closer means more depth. */
export function vanillaCamera(target: [number, number], distance: number, scale: number, width: number, height: number): Camera {
    return ([x, y, z]) => {
        const w = distance - (y + z - target[1]), s = scale * distance / w;
        return [width / 2 + s * (x - target[0]), height / 2 + s * (z - y - target[1]), w, w];
    };
}

/** Free view, to check a model: `yaw` 0 looks north as the game does, `pitch` is degrees downwards. */
export function orbitCamera(target: [number, number, number], yaw: number, pitch: number, distance: number, fov: number, width: number, height: number): Camera {
    const a = yaw * Math.PI / 180, p = pitch * Math.PI / 180, f = height / 2 / Math.tan(fov * Math.PI / 360);
    return ([x, y, z]) => {
        const dx = x - target[0], dy = y - target[1], dz = z - target[2];
        const rx = dx * Math.cos(a) - dz * Math.sin(a), rz = dx * Math.sin(a) + dz * Math.cos(a);
        const up = dy * Math.cos(p) - rz * Math.sin(p), depth = distance - dy * Math.sin(p) - rz * Math.cos(p);
        return [width / 2 + f * rx / depth, height / 2 - f * up / depth, depth, depth];
    };
}

export function rasterize(meshes: Mesh[], camera: Camera, width: number, height: number, background: [number, number, number] = [12, 13, 18]): Image {
    const data = new Uint8Array(width * height * 4);
    for (let i = 0; i < data.length; i += 4) data.set([...background, 255], i);
    const depth = new Float32Array(width * height).fill(Infinity);
    for (const mesh of meshes) for (const tri of mesh.triangles) {
        const p = tri.map(camera);
        if (p.some((q) => q[3] < 1)) continue; // behind the camera
        const area = (p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[2][0] - p[0][0]) * (p[1][1] - p[0][1]);
        if (area === 0 || (mesh.oneSided && area < 0)) continue;
        const xs = p.map((q) => q[0]), ys = p.map((q) => q[1]);
        const xa = Math.max(0, Math.ceil(Math.min(...xs) - 0.5)), xb = Math.min(width - 1, Math.floor(Math.max(...xs) - 0.5));
        const ya = Math.max(0, Math.ceil(Math.min(...ys) - 0.5)), yb = Math.min(height - 1, Math.floor(Math.max(...ys) - 0.5));
        for (let y = ya; y <= yb; y++) for (let x = xa; x <= xb; x++) {
            const b1 = ((x + 0.5 - xs[0]) * (ys[2] - ys[0]) - (xs[2] - xs[0]) * (y + 0.5 - ys[0])) / area;
            const b2 = ((xs[1] - xs[0]) * (y + 0.5 - ys[0]) - (x + 0.5 - xs[0]) * (ys[1] - ys[0])) / area;
            const b0 = 1 - b1 - b2;
            if (b0 < -1e-6 || b1 < -1e-6 || b2 < -1e-6) continue;
            const q = [b0 / p[0][3], b1 / p[1][3], b2 / p[2][3]], sum = q[0] + q[1] + q[2];
            const mix = (f: (i: number) => number): number => (f(0) * q[0] + f(1) * q[1] + f(2) * q[2]) / sum;
            const d = mix((i) => p[i][2]);
            const o = y * width + x;
            if (d >= depth[o]) continue;
            const u = Math.floor(mix((i) => tri[i][3]) + 1e-4), v = Math.floor(mix((i) => tri[i][4]) + 1e-4);
            if (u < 0 || v < 0 || u >= mesh.texture.width || v >= mesh.texture.height) continue;
            const t = (v * mesh.texture.width + u) * 4;
            if (!mesh.texture.data[t + 3]) continue;
            depth[o] = d;
            const light = mix((i) => tri[i][5]);
            for (let c = 0; c < 3; c++) data[o * 4 + c] = Math.min(255, Math.round(mesh.texture.data[t + c] * light));
        }
    }
    return { width, height, data };
}

/** Average n×n pixels into one. */
export function shrink(img: Image, n: number): Image {
    const width = Math.floor(img.width / n), height = Math.floor(img.height / n);
    const data = new Uint8Array(width * height * 4);
    for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) for (let c = 0; c < 4; c++) {
        let s = 0;
        for (let j = 0; j < n; j++) for (let i = 0; i < n; i++) s += img.data[((y * n + j) * img.width + x * n + i) * 4 + c];
        data[(y * width + x) * 4 + c] = s / (n * n);
    }
    return { width, height, data };
}

/** How many pixels a mesh drew (background magenta) and how many equal the reference picture. */
export function agreement(drawnImage: Image, reference: Image): { same: number; drawn: number } {
    let same = 0, drawn = 0;
    for (let i = 0; i < drawnImage.data.length; i += 4) {
        const [r, g, b] = drawnImage.data.subarray(i, i + 3);
        if (r === 255 && g === 0 && b === 255) continue;
        drawn++;
        if (r === reference.data[i] && g === reference.data[i + 1] && b === reference.data[i + 2]) same++;
    }
    return { same, drawn };
}
