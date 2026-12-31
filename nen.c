// giải nén deflate (RFC 1951), viết gọn cho dữ liệu của chính mình
#include "sao-choi.h"
typedef struct { const uint8_t *v; uint32_t vn, vi; uint8_t *r; uint32_t rn, ri, bit; int nb, loi; } S;
typedef struct { uint16_t dem[16], kh[288]; } H;
static int bit(S *s, int n) { uint32_t b = s->bit; while (s->nb < n) { if (s->vi >= s->vn) { s->loi = 1; return 0; } b |= (uint32_t)s->v[s->vi++] << s->nb; s->nb += 8; } s->bit = b >> n; s->nb -= n; return b & ((1u << n) - 1); }
static void dung(H *h, const uint8_t *l, int n) { uint16_t o[16]; memset(h->dem, 0, sizeof h->dem); for (int i = 0; i < n; i++) h->dem[l[i]]++; h->dem[0] = 0; o[1] = 0; for (int i = 1; i < 15; i++) o[i + 1] = o[i] + h->dem[i]; for (int i = 0; i < n; i++) if (l[i]) h->kh[o[l[i]]++] = i; }
static int giai(S *s, const H *h) { int ma = 0, dau = 0, vt = 0; for (int l = 1; l <= 15; l++) { ma |= bit(s, 1); if (s->loi) return -1; int d = h->dem[l]; if (ma - d < dau) return h->kh[vt + (ma - dau)]; vt += d; dau = (dau + d) << 1; ma <<= 1; } s->loi = 1; return -1; }
static void khoi(S *s, const H *a, const H *b) {
  static const uint16_t L[] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258}, X[] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0},
    D[] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577}, Y[] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};
  for (;;) { int k = giai(s, a); if (s->loi || k == 256) return;
    if (k < 256) { if (s->ri >= s->rn) { s->loi = 1; return; } s->r[s->ri++] = k; continue; }
    k -= 257; if (k >= 29) { s->loi = 1; return; } uint32_t n = L[k] + bit(s, X[k]); int j = giai(s, b); if (s->loi || j < 0 || j >= 30) { s->loi = 1; return; }
    uint32_t d = D[j] + bit(s, Y[j]); if (d > s->ri || s->ri + n > s->rn) { s->loi = 1; return; } for (; n--; s->ri++) s->r[s->ri] = s->r[s->ri - d]; } }
static int giai_nen(uint8_t *r, uint32_t rn, const uint8_t *v, uint32_t vn) {
  S *s = calloc(1, sizeof *s); H *a = malloc(sizeof *a), *b = malloc(sizeof *b); *s = (S){v, vn, 0, r, rn}; int cuoi; uint8_t l[320];
  do { cuoi = bit(s, 1); int k = bit(s, 2);
    if (k == 0) { s->bit = 0; s->nb = 0; if (s->vi + 4 > vn) { s->loi = 1; break; } uint32_t n = v[s->vi] | v[s->vi + 1] << 8; s->vi += 4; if (s->vi + n > vn || s->ri + n > rn) { s->loi = 1; break; } memcpy(r + s->ri, v + s->vi, n); s->vi += n; s->ri += n; }
    else if (k == 1) { int i = 0; for (; i < 144; i++) l[i] = 8; for (; i < 256; i++) l[i] = 9; for (; i < 280; i++) l[i] = 7; for (; i < 288; i++) l[i] = 8; dung(a, l, 288); memset(l, 5, 30); dung(b, l, 30); khoi(s, a, b); }
    else if (k == 2) { static const uint8_t T[] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15}; int nl = bit(s, 5) + 257, nd = bit(s, 5) + 1, nc = bit(s, 4) + 4, i; if (nl > 286 || nd > 30) { s->loi = 1; break; }
      memset(l, 0, sizeof l); for (i = 0; i < nc; i++) l[T[i]] = bit(s, 3); dung(a, l, 19);
      for (i = 0; i < nl + nd && !s->loi;) { int c = giai(s, a); if (c < 0) break; if (c < 16) { l[i++] = c; continue; } int t = 0, n; if (c == 16) { if (!i) { s->loi = 1; break; } t = l[i - 1]; n = 3 + bit(s, 2); } else n = c == 17 ? 3 + bit(s, 3) : 11 + bit(s, 7); if (i + n > nl + nd) { s->loi = 1; break; } while (n--) l[i++] = t; }
      if (s->loi) break; dung(a, l, nl); dung(b, l + nl, nd); khoi(s, a, b); }
    else s->loi = 1;
  } while (!cuoi && !s->loi);
  int ok = !s->loi && s->ri == rn; free(s); free(a); free(b); return ok; }
uint8_t *bung(int id, uint32_t *n) {
  HRSRC h = FindResourceW(0, MAKEINTRESOURCEW(id), (LPCWSTR)RT_RCDATA); if (!h) return 0; DWORD z = SizeofResource(0, h); const uint8_t *v = LockResource(LoadResource(0, h)); if (!v || z < 4) return 0;
  uint32_t rn; memcpy(&rn, v, 4); uint8_t *r = malloc(rn); if (!r || !giai_nen(r, rn, v + 4, z - 4)) { free(r); return 0; } *n = rn; return r; }
