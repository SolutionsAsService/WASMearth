# WASMearth

A spinning Earth in about 1 KB of WebAssembly, deployable as a static site in the SHADW format.

## Where the light file is

**[`earth.wasm`](earth.wasm)** is the light file: the whole planet in about 1 KB. It is built from **[`earth.c`](earth.c)** (about 20 lines) and exports one function:

```
px(i, j, n, t, tilt, sun, cloud) -> 0xAABBGGRR   // one pixel of an n*n frame
```

`t` spin, `tilt` axial tilt, `sun` sun azimuth (radians), `cloud` cover 0..1. The page only imports `sinf`, `cosf`, `sqrtf` from `Math` and paints the pixels on a canvas.

## Files

| File | What it is |
|---|---|
| `earth.wasm` | The light file (committed build output) |
| `earth.c` | Its source |
| `index.html` | The site: canvas, drag to turn, sliders for spin, tilt, sun, clouds |
| `shadw.game.json` | SHADW manifest (`deploy.web` is `.`, `light` names the wasm) |
| `vercel.json` | Serves `earth.wasm` as `application/wasm` |
| `scripts/check.cjs` | Test run by the manifest: loads the wasm and checks the output |

## Build, test, run

```bash
clang --target=wasm32 -O3 -nostdlib -ffast-math -fno-builtin -Wl,--no-entry -Wl,--export=px -Wl,--allow-undefined -o earth.wasm earth.c
node scripts/check.cjs
python3 -m http.server   # open http://localhost:8000
```

## Honest limits

The continents are procedural noise, not real geography. Ice caps are bands. Checked in headless Chromium and by `scripts/check.cjs`; not run through the SHADW store or Forge.
