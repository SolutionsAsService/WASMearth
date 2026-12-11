// Earth in WASM: ray-cast sphere, procedural continents, ocean, ice caps, sun shading. px() -> 0xAABBGGRR
float sinf(float), cosf(float), sqrtf(float);
static float h(float x, float y, float z) { return sinf(2.1f*x+1.3f*sinf(3*y)+1)*sinf(1.7f*y+2*z)*cosf(2.3f*z-x)+.5f*sinf(5*x+4*z)*sinf(5*y-3*x); }
unsigned px(int i, int j, int n, float t) {
  float u = (2.f*i/n-1)*1.15f, v = (1-2.f*j/n)*1.15f, d = 1-u*u-v*v;
  if (d < 0) return 0xff000000 | (((i*7919+j*104729)%997 < 2) * 0x00ffffff);
  float z = sqrtf(d), c = cosf(t), s = sinf(t), x = u*c+z*s, w = z*c-u*s;   // spin around Y
  float l = .25f + .75f*(u*-.5f + v*.5f + z*.7f), land = h(x, v, w) > .15f, ice = v > .85f || v < -.88f;
  float r = ice ? .95f : land ? .25f+.3f*h(x,v,w) : .05f, g = ice ? .95f : land ? .5f : .25f, b = ice ? 1 : land ? .2f : .65f;
  float rim = 1-z; l += rim*rim*.5f*(b > .6f ? 1 : .3f);
  #define K(a) (unsigned)((a*l > 1 ? 1 : a*l) * 255)
  return 0xff000000 | K(b)<<16 | K(g)<<8 | K(r);
}
