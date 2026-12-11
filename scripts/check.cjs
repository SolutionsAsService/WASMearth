// Loads site/earth.wasm + world.bin, renders frames headless, checks blue disc, green land, black outlines and rotation. Exit 1 on failure.
const fs = require('fs'), assert = require('assert'), d = __dirname + '/../site/';
WebAssembly.instantiate(fs.readFileSync(d + 'earth.wasm'), { env: { sin: Math.sin, cos: Math.cos, sqrt: Math.sqrt } }).then(({ instance: { exports: e } }) => {
  const w = fs.readFileSync(d + 'world.bin'); new Uint8Array(e.memory.buffer, e.W.value, w.length).set(w); e.load(w.length);
  const count = c => { const f = new Uint32Array(e.memory.buffer, e.FB.value, 900 * 900); return f.reduce((n, v) => n + (v === c), 0); };
  e.frame(0, 0, 0, 0, 50);
  const blue = count(0xffff0000), green = count(0xff00ff00), black = count(0xff000000);
  assert.ok(blue > 1e5 && green > 1e5 && black > 2e5, `pixels blue=${blue} green=${green} black=${black}`);
  const f0 = new Uint32Array(e.memory.buffer, e.FB.value, 900 * 900).slice(); e.frame(90, 0, 0, 0, 50);
  assert.ok(new Uint32Array(e.memory.buffer, e.FB.value, 900 * 900).some((v, i) => v !== f0[i]), 'rotation changes the frame');
  console.log('ok', { blue, green, black });
}).catch(err => { console.error(err.message); process.exit(1); });
