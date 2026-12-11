# WASMearth

[pyEarth](https://github.com/SolutionsAsService/LightEarth) copied 1:1, but as WebAssembly: the whole app, not just the math, runs inside the wasm module. JavaScript only loads the data, passes mouse state in and blits the pixels out.

## Where the light file is

**[`site/earth.wasm`](site/earth.wasm)** (about 4.4 KB) is the light file, built from **[`_src/earth.c`](_src/earth.c)** (about 90 lines). It contains everything `pyEarth.py` does:

- parses the shapefile data ([`site/world.bin`](site/world.bin), made from LightEarth's `World countries_1.shp`),
- WGS84 geodetic to ECEF (`LLH_to_ECEF`), the `glRotated` stack, and pyEarth's camera (eye at z, frustum +-1 at near 5),
- rasterizes the blue disc (radius 6.370997), green country polygons and black outlines into a 900x900 framebuffer.

Exports: `load(len)`, `frame(rx, ry, cx, cy, Z)`, buffers `W` (world data in) and `FB` (pixels out).

## Controls (same as pyEarth)

| Input | Action |
|---|---|
| left drag | rotate |
| right drag | move the view |
| wheel | zoom |
| space or double-click | start / stop the continuous spin |

## Layout and deploy (fluid)

| Path | What it is |
|---|---|
| `site/` | Deployed static site: `index.html`, `earth.wasm`, `earth.c`, `world.bin` |
| `_src/earth.c` | Source of the light file (`site/earth.c` is a copy for the page link) |
| `fluid.json` | Fluid project `wasmearth`, `static_dir: site` |
| `vercel.json`, `site/vercel.json` | `fluid: true`, empty `installCommand` and `buildCommand` (no build step on deploy), wasm served as `application/wasm` |
| `tools/make_world.py` | Rebuilds `site/world.bin` from a shapefile (`pip install pyshp`) |
| `scripts/check.cjs` | Headless check: renders frames and counts blue, green, black pixels |

```bash
clang --target=wasm32 -O3 -nostdlib -fno-builtin -Wl,--no-entry -Wl,--export=W -Wl,--export=FB -Wl,--export=load -Wl,--export=frame -Wl,--allow-undefined -o site/earth.wasm _src/earth.c && cp _src/earth.c site/earth.c
node scripts/check.cjs
python3 -m http.server -d site     # http://localhost:8000
```

## Honest limits

South Sudan: the shapefile predates 2011, so `tools/update_sudan.py` splits its single Sudan polygon into Sudan and South Sudan. The two tile the old polygon exactly, so every neighbour border is unchanged and there are no gaps; only the new Sudan / South Sudan border comes from `tools/sudan.json` (Natural Earth 1:50m, public domain). `tools/make_world.py` then builds `world.bin` from the updated shapefile (LightEarth's `shapefiles/World countries_1.shp`). The spin is a slow turn about the vertical axis (0.15 degrees per frame), not pyEarth.py's fast tumble. Like `pyEarth.py`, only outer rings are drawn (lakes are not cut out). The horizon is cut with a straight chord, so a polygon on the limb can be off by a few pixels. Checked in headless Chromium and by `scripts/check.cjs`; not deployed from here.
