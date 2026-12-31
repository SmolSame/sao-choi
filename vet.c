// vệt nhoè theo chuột: một cửa sổ trong suốt bấm xuyên qua được, chỉ hiện và chỉ vẽ lúc chuột đang chạy
#include "sao-choi.h"
#define TS 64
#define NP 512
#define NS 64
HWND cua_vet; static float DAI = 135, DAM = .74f, RONG = 11, OX = 9, OY = 10, TI = 1; static int W, H, VX, VY, TW, TH;
static uint32_t *px; static uint8_t *ban; static HDC mdc; static HBITMAP hbm; static HGDIOBJ cu;
typedef struct { float x, y, v; double t; } Diem; static Diem P[NP]; static int np;
typedef struct { float x, y, vx, vy, r; double t; float song; int vang; } Sao; static Sao S[NS];
static float eLUT[1024], gLUT[1024], mLUT[256][3], cBui[3], cVang[3]; static int mau_dang = -1, doi_man;
static double now(void) { static LARGE_INTEGER f; LARGE_INTEGER t; if (!f.QuadPart) QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t); return t.QuadPart * 1e3 / f.QuadPart; }
static float rnd(void) { return (float)rand() / RAND_MAX; }
static float kep(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static float ss(float a, float b, float x) { x = kep((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
static void taobang(int k) { mau_dang = k;
  for (int i = 0; i < 1024; i++) { eLUT[i] = expf(-i / 64.f); float u2 = i / 1024.f * 5.f; gLUT[i] = expf(-u2 * 1.35f) * (.86f + .14f * cosf(sqrtf(u2) * 7.5f)); }
  static const float q[5] = {0, .18f, .48f, .78f, 1}; const Mau *m = &MAU[k]; memcpy(cBui, m->bui, 12); memcpy(cVang, m->vang, 12);
  for (int i = 0; i < 256; i++) { float a = i / 255.f; int j = 0; while (j < 3 && a > q[j + 1]) j++; float t = (a - q[j]) / (q[j + 1] - q[j]); for (int c = 0; c < 3; c++) mLUT[i][c] = m->vet[j][c] * (1 - t) + m->vet[j + 1][c] * t; } }
static void theo_cai_dat(float ti) { static const float D[4][3] = {{0, 0, 0}, {85, .60f, 9}, {135, .74f, 11}, {210, .80f, 12}}; int v = cd.vet & 3; TI = ti; DAI = D[v][0]; DAM = D[v][1]; RONG = D[v][2] * ti; OX = 9 * ti; OY = 10 * ti; if (!cd.contro) OX = 5 * ti, OY = 8 * ti; }
static inline void dat(uint32_t *p, float al, const float *c, float tr) { uint32_t a = (uint32_t)(kep(al, 0, 1) * 255 + .5f); if (a <= (*p >> 24)) return; float f = a / 255.f; // giữ điểm đậm nhất để chỗ nối không bị sọc
  *p = a << 24 | (uint32_t)((c[0] + (255 - c[0]) * tr) * f) << 16 | (uint32_t)((c[1] + (255 - c[1]) * tr) * f) << 8 | (uint32_t)((c[2] + (255 - c[2]) * tr) * f); }
static void danhdau(const int *b) { for (int y = b[1] / TS; y <= b[3] / TS; y++) for (int x = b[0] / TS; x <= b[2] / TS; x++) ban[y * TW + x] = 1; }
static int khung4(float x0, float y0, float x1, float y1, int *o) { o[0] = (int)fmaxf(0, floorf(x0)); o[1] = (int)fmaxf(0, floorf(y0)); o[2] = (int)fminf(W - 1, ceilf(x1)); o[3] = (int)fminf(H - 1, ceilf(y1)); return o[0] <= o[2] && o[1] <= o[3]; }
static void doan(const float *A, const float *B, float ma, float mb) { // A, B: x y tuổi độ-đậm
  float wa = RONG * powf(1 - A[2], .75f) + .6f, wb = RONG * powf(1 - B[2], .75f) + .6f, R = fmaxf(wa, wb) * 1.9f; int b[4];
  if (A[3] < .01f && B[3] < .01f) return; if (!khung4(fminf(A[0], B[0]) - R, fminf(A[1], B[1]) - R, fmaxf(A[0], B[0]) + R, fmaxf(A[1], B[1]) + R, b)) return;
  danhdau(b); float dx = B[0] - A[0], dy = B[1] - A[1], L2 = dx * dx + dy * dy + 1e-6f, iL = 1 / sqrtf(L2), t0 = -ma * iL, t1 = 1 + mb * iL, tx = dx / L2, ty = dy / L2, lw = 1 / wa, dw = 1 / wb - 1 / wa;
  for (int y = b[1]; y <= b[3]; y++) { uint32_t *r = px + (size_t)y * W; float Y = y + .5f - A[1], lo = b[0], hi = b[2];
    if (fabsf(tx) > 1e-6f) { float p = (t0 - Y * ty) / tx + A[0], q = (t1 - Y * ty) / tx + A[0]; lo = fmaxf(lo, fminf(p, q) - 1); hi = fminf(hi, fmaxf(p, q) + 1); } else { float t = Y * ty; if (t < t0 || t > t1) continue; }
    if (fabsf(dy) * iL > 1e-3f) { float c = A[0] + Y * dx / dy, e = R / (fabsf(dy) * iL); lo = fmaxf(lo, c - e - 1); hi = fminf(hi, c + e + 1); }
    for (int x = (int)lo; x <= (int)hi; x++) { float X = x + .5f - A[0], t = kep(X * tx + Y * ty, 0, 1), ex = X - t * dx, ey = Y - t * dy, iw = lw + dw * t, u2 = (ex * ex + ey * ey) * iw * iw; if (u2 >= 3.6f) continue;
      float a = A[2] + (B[2] - A[2]) * t, al = A[3] + (B[3] - A[3]) * t, g = gLUT[(int)(u2 * 204.8f)], loi = u2 < .5f ? (1 - u2 * 2) * (1 - u2 * 2) * (1 - a) * .55f : 0; dat(r + x, al * g + al * loi * .35f, mLUT[(int)(a * 255)], loi); } } }
static void ve_sao(Sao *s, double n) { float k = (float)((n - s->t) / s->song); if (k < 0 || k >= 1) return; float d = (float)(n - s->t), x = s->x + s->vx * d, y = s->y + s->vy * d, z = s->r * (1 - k * .5f), R = z * 3.3f, f = (1 - k) * fminf(1, k * 8); int b[4];
  if (!khung4(x - R, y - R, x + R, y + R, b)) return; danhdau(b);
  for (int j = b[1]; j <= b[3]; j++) for (int i = b[0]; i <= b[2]; i++) { float X = fabsf(i + .5f - x) / z, Y = fabsf(j + .5f - y) / z, d2 = X * X + Y * Y; if (d2 > 10) continue;
    float tia = eLUT[min(1023, (int)((X * .8f + Y * 3.2f) * 64))] + eLUT[min(1023, (int)((Y * .8f + X * 3.2f) * 64))], q = eLUT[min(1023, (int)(d2 * 35.2f))] * .5f, a = kep(tia + q, 0, 1) * f; if (a > .02f) dat(px + (size_t)j * W + i, a * .95f, s->vang ? cVang : cBui, kep(tia - .35f, 0, 1)); } }
static void them(float x, float y, double n) { static float du;
  if (np) { Diem *q = &P[np - 1]; if (q->x == x && q->y == y) return; float dt = fmaxf(1, (float)(n - q->t)), dd = hypotf(x - q->x, y - q->y);
    if (dt > 60 || dd > 700 * TI) np = 0; else { float v = q->v * .55f + .45f * dd / dt / TI; if (np == NP) { memmove(P, P + 1, sizeof(Diem) * (NP - 1)); np--; } P[np++] = (Diem){x, y, v, n}; du += dd / TI;
      while (du > 46) { du -= 46; if (v < .7f) continue; for (int i = 0; i < NS; i++) if (n - S[i].t >= S[i].song) { float k = rnd(), nx = x - P[np - 2].x, ny = y - P[np - 2].y, l = hypotf(nx, ny) + 1e-3f, o = (rnd() * 2 - 1) * RONG;
          S[i] = (Sao){x - nx * k + OX - ny / l * o, y - ny * k + OY + nx / l * o, nx / dt * .05f + (rnd() - .5f) * .03f, ny / dt * .05f + (rnd() - .5f) * .03f, (1.5f + rnd() * 1.5f) * TI, n, 300 + rnd() * 320, rnd() < .28f}; break; } }
      return; } }
  P[np++] = (Diem){x, y, 0, n}; }
static int ve(double n) { // trả 1 nếu còn gì để vẽ
  int i0 = 0, con = 0; while (i0 < np && n - P[i0].t > DAI) i0++; if (i0 > 1) { memmove(P, P + i0 - 1, sizeof(Diem) * (np - i0 + 1)); np -= i0 - 1; }
  if (np >= 2 && n - P[np - 1].t < DAI) { con = 1; static float Q[2048][4]; int k = 0; float dai = 0;
#define PX(i) (P[(i) < 0 ? 0 : (i) >= np ? np - 1 : (i)])
    for (int i = np - 1; i > 0 && k < 2000; i--) { Diem a = PX(i + 1), b = PX(i), c = PX(i - 1), d = PX(i - 2); int N = (int)ceilf(hypotf(b.x - c.x, b.y - c.y) / 13) + 1;
      for (int j = 0; j < N && k < 2000; j++) { float t = (float)j / N, t2 = t * t, t3 = t2 * t;
#define CR(f) (.5f * (2 * b.f + (c.f - a.f) * t + (2 * a.f - 5 * b.f + 4 * c.f - d.f) * t2 + (3 * b.f - a.f - 3 * c.f + d.f) * t3))
        float x = CR(x), y = CR(y), tu = (float)((n - (b.t + (c.t - b.t) * t)) / DAI), v = b.v + (c.v - b.v) * t; if (k) dai += hypotf(x - (Q[k - 1][0] - OX), y - (Q[k - 1][1] - OY));
        tu = kep(fmaxf(tu, dai / (430 * TI)), 0, 1); Q[k][0] = x + OX; Q[k][1] = y + OY; Q[k][2] = tu; Q[k][3] = DAM * ss(.12f, 1.5f, v) * powf(1 - tu, 1.1f); k++; if (tu >= 1) goto xong; } }
  xong: { float mp = 40; for (int i = 1; i < k; i++) { float mk = 40; if (i < k - 1) { float ax = Q[i][0] - Q[i - 1][0], ay = Q[i][1] - Q[i - 1][1], bx = Q[i + 1][0] - Q[i][0], by = Q[i + 1][1] - Q[i][1], q = hypotf(ax, ay) * hypotf(bx, by) + 1e-4f; mk = ax * bx + ay * by <= 0 ? 40 : 1.5f + RONG * 2 * fabsf(ax * by - ay * bx) / q; } doan(Q[i - 1], Q[i], mp, mk); mp = mk; } } }
  for (int i = 0; i < NS; i++) if (S[i].song > 0 && n - S[i].t < S[i].song) { ve_sao(&S[i], n); con = 1; } return con; }
static void xoa(void) { for (int i = 0; i < TW * TH; i++) if (ban[i]) { int x = i % TW * TS, y = i / TW * TS, w = min(TS, W - x); for (int j = y; j < y + TS && j < H; j++) memset(px + (size_t)j * W + x, 0, w * 4); ban[i] = 0; } }
static int dung_nen(void) { // vùng vẽ rộng bằng mọi màn hình cộng lại; RAM chỉ tốn ở chỗ thật sự vẽ tới
  if (hbm) { SelectObject(mdc, cu); DeleteObject(hbm); hbm = 0; } free(ban); ban = 0; np = 0; memset(S, 0, sizeof S);
  VX = GetSystemMetrics(SM_XVIRTUALSCREEN); VY = GetSystemMetrics(SM_YVIRTUALSCREEN); W = GetSystemMetrics(SM_CXVIRTUALSCREEN); H = GetSystemMetrics(SM_CYVIRTUALSCREEN); TW = (W + TS - 1) / TS; TH = (H + TS - 1) / TS;
  BITMAPINFO b = {{sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB}}; if (!mdc) mdc = CreateCompatibleDC(0); hbm = CreateDIBSection(mdc, &b, DIB_RGB_COLORS, (void **)&px, 0, 0); if (!hbm) return 0; cu = SelectObject(mdc, hbm); ban = calloc(TW * TH, 1); doi_man = 0; return ban != 0; }
static int hien; static void an(void) { if (hien) { ShowWindow(cua_vet, SW_HIDE); hien = 0; } np = 0; if (ban) xoa(); memset(S, 0, sizeof S); }
static int khung(double n) {
  xoa(); int con = ve(n), a = TW, b = TH, c = -1, d = -1; for (int y = 0; y < TH; y++) for (int x = 0; x < TW; x++) if (ban[y * TW + x]) { if (x < a) a = x; if (x > c) c = x; if (y < b) b = y; if (y > d) d = y; }
  if (!con) { an(); return 0; } if (c < 0) { if (hien) { ShowWindow(cua_vet, SW_HIDE); hien = 0; } return 1; }
  POINT v = {VX + a * TS, VY + b * TS}, s = {a * TS, b * TS}; SIZE z = {min(W, (c + 1) * TS) - a * TS, min(H, (d + 1) * TS) - b * TS}; BLENDFUNCTION f = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  GdiFlush(); UpdateLayeredWindow(cua_vet, 0, &v, &z, mdc, &s, 0, &f, ULW_ALPHA);
  if (!hien) { SetWindowPos(cua_vet, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW); hien = 1; } return 1; }
static void nghe(int bat) { RAWINPUTDEVICE r = {1, 2, bat ? RIDEV_INPUTSINK : RIDEV_REMOVE, bat ? cua_vet : 0}; RegisterRawInputDevices(&r, 1, sizeof r); } // Windows tự gọi dậy khi chuột nhúc nhích, đứng yên thì không tốn CPU
static LRESULT CALLBACK pv(HWND h, UINT m, WPARAM w, LPARAM l) { if (m == WM_DISPLAYCHANGE || m == WM_DPICHANGED) doi_man = 1; if (m == WM_NCHITTEST) return HTTRANSPARENT; if (m == WM_CLOSE) { DestroyWindow(h); return 0; } if (m == WM_DESTROY) { PostQuitMessage(0); return 0; } return DefWindowProcW(h, m, w, l); }
static int toan_man(void) { QUERY_USER_NOTIFICATION_STATE q; return SUCCEEDED(SHQueryUserNotificationState(&q)) && (q == QUNS_BUSY || q == QUNS_RUNNING_D3D_FULL_SCREEN || q == QUNS_PRESENTATION_MODE); }
static int lx = INT_MIN, ly; static int doc(double n) { // -1: chuột đang bị giấu (game, phim), 1: vừa chạy
  CURSORINFO c = {sizeof c}; if (!GetCursorInfo(&c)) return 0; int x = c.ptScreenPos.x, y = c.ptScreenPos.y; if (lx == INT_MIN) { lx = x; ly = y; } int d = x != lx || y != ly;
  if (!(c.flags & CURSOR_SHOWING)) { lx = x; ly = y; return -1; } if (d && !np) them((float)(lx - VX), (float)(ly - VY), n - 8); lx = x; ly = y; if (d) them((float)(x - VX), (float)(y - VY), n); return d; }
DWORD WINAPI luong_vet(void *x) {
  WNDCLASSW k = {.lpfnWndProc = pv, .hInstance = GetModuleHandleW(0), .lpszClassName = L"SaoChoiVet"}; RegisterClassW(&k);
  cua_vet = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, k.lpszClassName, L"Sao Ch\u1ed5i", WS_POPUP, 0, 0, 1, 1, 0, 0, k.hInstance, 0); if (!cua_vet || !dung_nen()) return 1;
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL); nghe(1); int dangve = 0; MSG m; double xem = 0;
  for (;;) { while (PeekMessageW(&m, 0, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) { nghe(0); return 0; } DispatchMessageW(&m); }
    if (doi_man && !dung_nen()) return 1; if (mau_dang != cd.mau) taobang(cd.mau); double n = now();
    if (dangve) { int r = doc(n); if (!cd.vet || r < 0 || (cd.toanman && n - xem > 500 && (xem = n, toan_man()))) { an(); dangve = 0; } else dangve = khung(n); if (dangve) { if (FAILED(DwmFlush())) Sleep(7); } else nghe(1); continue; }
    MsgWaitForMultipleObjectsEx(0, 0, cd.vet ? 400 : 2000, QS_ALLINPUT, MWMO_INPUTAVAILABLE); while (PeekMessageW(&m, 0, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) { nghe(0); return 0; } DispatchMessageW(&m); }
    if (!cd.vet) { Sleep(50); continue; } n = now(); int r = doc(n);
    if (r > 0 && !(cd.toanman && (xem = n, toan_man()))) { HMONITOR mo = MonitorFromPoint((POINT){lx, ly}, MONITOR_DEFAULTTONEAREST); UINT dx = 96, dy; HMODULE sh = GetModuleHandleW(L"shcore.dll"); if (!sh) sh = LoadLibraryW(L"shcore.dll"); HRESULT(WINAPI * g)(HMONITOR, int, UINT *, UINT *) = sh ? (void *)GetProcAddress(sh, "GetDpiForMonitor") : 0; if (!g || FAILED(g(mo, 0, &dx, &dy))) dx = 96;
      theo_cai_dat((cd.contro ? cd.co : 32) / 48.f * dx / 96.f); nghe(0); dangve = 1; } else { np = 0; Sleep(r < 0 ? 100 : 12); } } }
int ve_thu(const wchar_t *file) { // <đường dẫn>: 900x420, đường cong giả, chuột chạy nhanh dần
  taobang(cd.mau); theo_cai_dat(1); W = 900; H = 420; TW = (W + TS - 1) / TS; TH = (H + TS - 1) / TS; px = calloc(W * H, 4); ban = calloc(TW * TH, 1); double t = 1000; for (int i = 0; i < 60; i++, t += 6.94) { float k = i / 59.f, e = k * k; them(roundf(60 + 700 * e), roundf(300 - 230 * sinf(e * 2.6f)), t); }
  t -= 6.94; double a = now(); for (int i = 0; i < 200; i++) { xoa(); ve(t); } a = (now() - a) / 200; FILE *f = _wfopen(file, L"wb"); if (!f) return 1; fwrite(px, 4, W * H, f); fwrite(&a, 8, 1, f); fclose(f); return 0; }
