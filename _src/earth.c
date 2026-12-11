// Earth in WASM (the "light file": builds to earth.wasm, ~1 KB). px() -> 0xAABBGGRR for one pixel of an n*n frame.
// t = spin (rad), tilt = axial tilt (rad), sun = sun azimuth (rad), cloud = 0..1 cloud cover.
float sinf(float), cosf(float), sqrtf(float);
static float h(float x, float y, float z) { return sinf(2.1f*x+1.3f*sinf(3*y)+1)*sinf(1.7f*y+2*z)*cosf(2.3f*z-x)+.5f*sinf(5*x+4*z)*sinf(5*y-3*x); }
unsigned px(int i, int j, int n, float t, float tilt, float sun, float cloud) {
  float u = (2.f*i/n-1)*1.15f, v = (1-2.f*j/n)*1.15f, d = 1-u*u-v*v;
  if (d < 0) return 0xff000000 | (((i*7919+j*104729)%997 < 2) * 0x00ffffff);
  float z = sqrtf(d), c = cosf(t), s = sinf(t), x = u*c+z*s, w = z*c-u*s, y = v;  // spin about the axis
  float l = .2f + .8f*(u*sinf(sun)*.8f + v*.3f + z*cosf(sun)*.8f);                  // sun light, screen space
  c = cosf(tilt); s = sinf(tilt); float ty = y*c-w*s, tw = y*s+w*c; y = ty; w = tw;   // axial tilt
  float land = h(x, y, w) > .15f, ice = y > .85f || y < -.88f, cl = sinf(4*x+t)*sinf(5*y)*cosf(4*w) > 1-cloud*.9f;
  float r = ice ? .95f : land ? .25f+.3f*h(x,y,w) : .05f, g = ice ? .95f : land ? .5f : .25f, b = ice ? 1 : land ? .2f : .65f;
  if (cl) r = g = b = .95f;
  l += (1-z)*(1-z)*.5f*(b > .6f ? 1 : .3f);
  #define K(a) (unsigned)((a*l > 1 ? 1 : a*l < 0 ? 0 : a*l) * 255)
  return 0xff000000 | K(b)<<16 | K(g)<<8 | K(r);
}
