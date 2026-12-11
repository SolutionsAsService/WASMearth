# WASMearth

A spinning Earth in about 1 KB of WebAssembly, deployed as a static fluid site (same layout as `esoteric-languages`).

## Where the light file is

**[`site/earth.wasm`](site/earth.wasm)** is the light file: the whole planet in about 1.3 KB. Its source is **[`_src/earth.c`](_src/earth.c)** (about 20 lines; `site/earth.c` is a copy so the page can link it). It exports one function:

```
px(i, j, n, t, tilt, sun, cloud) -> 0xAABBGGRR   // one pixel of an n*n frame
```

`t` spin, `tilt` axial tilt, `sun` sun azimuth (radians), `cloud` cover 0..1. The page imports only `sinf`, `cosf`, `sqrtf` from `Math` and paints the pixels on a canvas.

## Layout and deploy

| Path | What it is |
|---|---|
| `site/` | The deployed static site: `index.html`, `earth.wasm`, `earth.c` |
| `_src/earth.c` | Source of the light file |
| `fluid.json` | Fluid project: `static_dir` is `site`, route `/` is static |
| `vercel.json`, `site/vercel.json` | `fluid: true`, no framework, **empty** `installCommand` and `buildCommand`, `earth.wasm` served as `application/wasm` |
| `scripts/check.cjs` | Local check of the wasm; never run at deploy |

There is no build step on deploy: the wasm is committed, so no repository-controlled command runs and no isolated build executor is needed (the `BUILD_ISOLATION_UNAVAILABLE` failure comes from a command step).

## Rebuild the light file, test, run

```bash
clang --target=wasm32 -O3 -nostdlib -ffast-math -fno-builtin -Wl,--no-entry -Wl,--export=px -Wl,--allow-undefined -o site/earth.wasm _src/earth.c
cp _src/earth.c site/earth.c
node scripts/check.cjs
python3 -m http.server -d site   # open http://localhost:8000
```

## Honest limits

Continents are procedural noise, not real geography; ice caps are bands. Checked in headless Chromium and by `scripts/check.cjs`; not deployed from here.
