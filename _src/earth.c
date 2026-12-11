// pyEarth as WebAssembly, 1:1: the whole app lives here -- parse the shapefile data, WGS84 geodetic->ECEF, glRotated stack,
// pyEarth's camera (eye z, frustum +-1 at near 5), blue disc, green country polygons, black outlines -- rasterized into FB.
// JS only loads world.bin into W, calls load(len), then frame(rx, ry, cx, cy, Z) and blits FB.
#define S 900
#define CAP (1 << 17)
double sin(double), cos(double), sqrt(double);
unsigned char W[320000]; unsigned FB[S*S];
static double E[3*90000]; static int RS[2000], RN[2000], NR;
static float QX[CAP], QY[CAP], XS[1 << 19]; static char QC[CAP]; static int cnt[S+2], pos[S+1];
void load(int len) {                                   // world.bin: u32 rings, then per ring u32 n + n x (i16 lon*90, i16 lat*90)
  #define U(o) (W[o] | W[(o)+1] << 8 | W[(o)+2] << 16 | W[(o)+3] << 24)
  #define H(o) ((short)(W[o] | W[(o)+1] << 8))
  int o = 4, n = 0; NR = U(0);
  for (int r = 0; r < NR; r++) {
    int k = U(o); o += 4; RS[r] = n; RN[r] = k;
    for (int i = 0; i < k; i++, n++, o += 4) {          // LLH_to_ECEF(lat, lon, 0) / 1e6, WGS84
      double lo = H(o)/90.*.017453292519943295, la = H(o+2)/90.*.017453292519943295, s = sin(la), N = 6378137/sqrt(1-.0066943799901413165*s*s);
      E[3*n] = N*cos(la)*cos(lo)/1e6; E[3*n+1] = N*cos(la)*sin(lo)/1e6; E[3*n+2] = N*(1-.0066943799901413165)*s/1e6;
    }
  }
}
static void plot(int x, int y) { if ((unsigned)x < S && (unsigned)y < S) FB[y*S+x] = 0xff000000; }
static void line(float x0f, float y0f, float x1f, float y1f) {   // black, ~2 px (glLineWidth(2))
  if (x0f*x0f+y0f*y0f > 1e9f || x1f*x1f+y1f*y1f > 1e9f) return;
  int x0 = x0f, y0 = y0f, x1 = x1f, y1 = y1f, dx = x1 > x0 ? x1-x0 : x0-x1, dy = y1 > y0 ? y0-y1 : y1-y0, sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, e = dx+dy;
  for (;;) {
    plot(x0, y0); plot(x0+1, y0); plot(x0, y0+1); if (x0 == x1 && y0 == y1) break;
    int e2 = 2*e; if (e2 >= dy) { e += dy; x0 += sx; } if (e2 <= dx) { e += dx; y0 += sy; }
  }
}
static void fill(int m, unsigned col) {                // even-odd scanline fill of Q
  for (int r = 0; r <= S+1; r++) cnt[r] = 0;
  for (int pass = 0; pass < 2; pass++) {
    if (pass) { for (int r = 0; r < S; r++) cnt[r+1] += cnt[r]; for (int r = 0; r < S; r++) pos[r] = cnt[r]; if (cnt[S] > 1 << 19) return; }
    for (int i = 0; i < m; i++) {
      int j = (i+1) % m; float x0 = QX[i], y0 = QY[i], x1 = QX[j], y1 = QY[j]; if (y0 == y1) continue;
      float ya = (y0 < y1 ? y0 : y1)-.5f, yb = (y0 < y1 ? y1 : y0)-.5f; int r0 = (int)ya + (ya > (int)ya), r1 = (int)yb + (yb > (int)yb);   // rows whose centre is in [ya, yb)
      if (r0 < 0) r0 = 0; if (r1 > S) r1 = S;
      for (int r = r0; r < r1; r++) { if (pass) XS[pos[r]++] = x0+(r+.5f-y0)*(x1-x0)/(y1-y0); else cnt[r+1]++; }
    }
  }
  for (int r = 0; r < S; r++) {
    float *a = XS + cnt[r]; int k = cnt[r+1] - cnt[r];
    for (int i = 1; i < k; i++) { float v = a[i]; int j = i-1; while (j >= 0 && a[j] > v) { a[j+1] = a[j]; j--; } a[j+1] = v; }
    for (int i = 0; i+1 < k; i += 2) { int xa = (int)(a[i]+.5f), xb = (int)(a[i+1]+.5f); if (xa < 0) xa = 0; if (xb > S) xb = S; for (int x = xa; x < xb; x++) FB[r*S+x] = col; }
  }
}
void frame(double rx, double ry, double cx, double cy, double Z) {
  for (int i = 0; i < S*S; i++) FB[i] = 0xff000000;
  double k0 = S/2.*5/Z, R = 6.370997*k0, mx = S/2.+cx*k0, my = S/2.-cy*k0;            // the blue disc at z = 0
  for (int y = 0; y < S; y++) { double dy = y+.5-my, w = R*R-dy*dy; if (w < 0) continue; w = sqrt(w);
    for (int x = (int)(mx-w+.5); x < (int)(mx+w+.5); x++) if ((unsigned)x < S) FB[y*S+x] = 0xffff0000; }
  double a = rx*.017453292519943295, b = ry*.017453292519943295, ca = cos(a), sa = sin(a), cb = cos(b), sb = sin(b);   // glRotated(rx), (ry)
  for (int r = 0; r < NR; r++) {
    int m = 0, k = RN[r], s = RS[r];
    for (int i = 0; i < k; i++) {                                                     // rotate, clip to z >= 0 (the disc plane)
      double P[2][3]; int v[2];
      for (int q = 0; q < 2; q++) { double *e = E + 3*(s + (i+q) % k), x2 = e[0]*cb+e[2]*sb, z2 = e[2]*cb-e[0]*sb; P[q][0] = x2; P[q][1] = e[1]*ca-z2*sa; P[q][2] = e[1]*sa+z2*ca; v[q] = P[q][2] >= 0; }
      if (v[0] && m < CAP-2) { double kk = S/2.*5/(Z-P[0][2]); QX[m] = S/2.+(P[0][0]+cx)*kk; QY[m] = S/2.-(P[0][1]+cy)*kk; QC[m++] = 0; }
      if (v[0] != v[1] && m < CAP-2) { double t = P[0][2]/(P[0][2]-P[1][2]), kk = S/2.*5/Z; QX[m] = S/2.+(P[0][0]+t*(P[1][0]-P[0][0])+cx)*kk; QY[m] = S/2.-(P[0][1]+t*(P[1][1]-P[0][1])+cy)*kk; QC[m++] = 1; }
    }
    if (m < 3) continue;
    fill(m, 0xff00ff00);                                                              // green
    for (int i = 0; i < m; i++) { int j = (i+1) % m; if (!(QC[i] && QC[j])) line(QX[i], QY[i], QX[j], QY[j]); }   // black outline, minus the horizon cut
  }
}
