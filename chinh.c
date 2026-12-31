// Sao Chổi cho Windows: cửa sổ cài đặt, biểu tượng ở khay, tự cài và tự gỡ
#include "sao-choi.h"
#include <shobjidl.h>
#define BAN L"1.0"
#define K_SC L"Software\\SaoChoi"
#define K_CHAY L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define K_GO L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\SaoChoi"
#define LOP L"SaoChoiBang"
#define WM_KHAY (WM_APP + 1)
#define WM_MO (WM_APP + 2)
#define WM_THOAT (WM_APP + 3)
const Mau MAU[SO_MAU] = {
  {L"xanh", L"Xanh sao ch\u1ed5i", {{64,205,255},{30,160,255},{37,99,255},{100,77,255},{160,107,255}}, {37,120,255}, {255,196,30}, RGB(42,99,255)},
  {L"hong", L"H\u1ed3ng anh \u0111\u00e0o", {{255,146,200},{255,98,172},{238,56,144},{199,99,255},{142,134,255}}, {255,90,165}, {255,196,30}, RGB(255,90,165)},
  {L"tim", L"T\u00edm ng\u00e2n h\u00e0", {{205,160,255},{160,104,255},{122,64,245},{232,84,215},{255,140,215}}, {138,80,255}, {255,196,30}, RGB(138,80,255)},
  {L"ngoc", L"Ng\u1ecdc c\u1ef1c quang", {{100,246,200},{36,215,166},{14,172,150},{47,169,255},{117,130,255}}, {18,190,151}, {255,210,60}, RGB(18,190,151)},
  {L"lua", L"L\u1eeda ho\u00e0ng h\u00f4n", {{255,196,84},{255,138,44},{255,92,34},{255,61,110},{185,60,255}}, {255,110,34}, {255,224,102}, RGB(255,110,34)},
  {L"dem", L"\u0110\u00eam tr\u0103ng", {{186,204,250},{150,172,234},{116,136,205},{108,127,208},{143,120,224}}, {150,172,230}, {255,206,70}, RGB(170,190,240)}};
CaiDat cd = {0, 2, 48, 0, 0};
static HWND bang; static int da_cai, tu_chay = 1, noi = -1, dang_lam; static wchar_t bao[200]; static HICON hinh_nho; static HANDLE luong; static UINT WM_TASKBAR;
static uint8_t *xem[SO_MAU]; static int khung_so;
// ─── cài đặt ───
static DWORD so(const wchar_t *t, DWORD md) { DWORD v, z = 4; return RegGetValueW(HKEY_CURRENT_USER, K_SC, t, RRF_RT_REG_DWORD, 0, &v, &z) ? md : v; }
static void ghi(const wchar_t *k, const wchar_t *t, DWORD v) { RegSetKeyValueW(HKEY_CURRENT_USER, k, t, REG_DWORD, &v, 4); }
static void ghi_c(const wchar_t *k, const wchar_t *t, const wchar_t *v) { RegSetKeyValueW(HKEY_CURRENT_USER, k, t, REG_SZ, v, (DWORD)(wcslen(v) + 1) * 2); }
static void luu(void) { ghi(K_SC, L"Mau", cd.mau); ghi(K_SC, L"Vet", cd.vet); ghi(K_SC, L"Co", cd.co); ghi(K_SC, L"ToanMan", cd.toanman); ghi(K_SC, L"TuChay", tu_chay); }
static void doc(void) { cd.mau = min(so(L"Mau", 0), SO_MAU - 1); cd.vet = min(so(L"Vet", 2), 3); DWORD c = so(L"Co", 48); cd.co = c == 32 || c == 64 ? c : 48; cd.toanman = so(L"ToanMan", 0) != 0; tu_chay = so(L"TuChay", 1) != 0; }
static void noi_cai(wchar_t *o) { thu_muc(o); wcscat(o, L"\\SaoChoi.exe"); }
static int o_nha(void) { wchar_t a[MAX_PATH * 2], b[MAX_PATH * 2]; GetModuleFileNameW(0, a, MAX_PATH * 2); noi_cai(b); return !_wcsicmp(a, b); }
static void dat_tu_chay(void) { wchar_t p[MAX_PATH + 40], q[MAX_PATH + 60]; if (tu_chay) { noi_cai(p); swprintf(q, MAX_PATH + 60, L"\"%ls\" --khay", p); ghi_c(K_CHAY, L"SaoChoi", q); } else RegDeleteKeyValueW(HKEY_CURRENT_USER, K_CHAY, L"SaoChoi"); }
static void loi_tat(wchar_t *o) { SHGetFolderPathW(0, CSIDL_PROGRAMS, 0, 0, o); wcscat(o, L"\\Sao Ch\u1ed5i.lnk"); }
static void dong_ban_dang_chay(void) { for (int i = 0; i < 40; i++) { HWND h = 0; int co = 0; while ((h = FindWindowExW(0, h, LOP, 0))) if (h != bang) { co = 1; PostMessageW(h, WM_THOAT, 0, 0); } if (!co) break; Sleep(100); } }
static int cai(void) {
  wchar_t d[MAX_PATH + 40], p[MAX_PATH + 40], q[MAX_PATH * 2]; thu_muc(d); CreateDirectoryW(d, 0); noi_cai(p); GetModuleFileNameW(0, q, MAX_PATH * 2);
  if (_wcsicmp(p, q)) { dong_ban_dang_chay(); int ok = 0; for (int i = 0; i < 20 && !(ok = CopyFileW(q, p, FALSE)); i++) Sleep(150); if (!ok) return 0; }
  if (!dat_con_tro(cd.mau, cd.co)) return 0; luu(); dat_tu_chay();
  IShellLinkW *l; if (SUCCEEDED(CoCreateInstance(&CLSID_ShellLink, 0, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&l))) { IPersistFile *f; l->lpVtbl->SetPath(l, p); l->lpVtbl->SetDescription(l, L"Con tr\u1ecf sao ch\u1ed5i v\u00e0 v\u1ec7t theo chu\u1ed9t"); if (SUCCEEDED(l->lpVtbl->QueryInterface(l, &IID_IPersistFile, (void **)&f))) { loi_tat(q); f->lpVtbl->Save(f, q, TRUE); f->lpVtbl->Release(f); } l->lpVtbl->Release(l); }
  ghi_c(K_GO, L"DisplayName", L"Sao Ch\u1ed5i"); ghi_c(K_GO, L"DisplayVersion", BAN); ghi_c(K_GO, L"DisplayIcon", p); ghi_c(K_GO, L"InstallLocation", d); swprintf(q, MAX_PATH * 2, L"\"%ls\" --go", p); ghi_c(K_GO, L"UninstallString", q); swprintf(q, MAX_PATH * 2, L"\"%ls\" --go --im", p); ghi_c(K_GO, L"QuietUninstallString", q); ghi(K_GO, L"NoModify", 1); ghi(K_GO, L"NoRepair", 1); ghi(K_GO, L"EstimatedSize", 50000); return 1; }
static void go(void) { // trả lại mọi thứ như trước khi cài
  dong_ban_dang_chay(); tra_con_tro(); RegDeleteKeyValueW(HKEY_CURRENT_USER, K_CHAY, L"SaoChoi"); RegDeleteTreeW(HKEY_CURRENT_USER, K_GO); RegDeleteTreeW(HKEY_CURRENT_USER, K_SC);
  wchar_t d[MAX_PATH + 40], p[MAX_PATH + 80], c[MAX_PATH * 4]; loi_tat(p); DeleteFileW(p); thu_muc(d);
  don_mau(-1);
  noi_cai(p); if (o_nha()) { wchar_t s[MAX_PATH]; GetSystemDirectoryW(s, MAX_PATH); swprintf(c, MAX_PATH * 4, L"\"%ls\\cmd.exe\" /d /c ping -n 3 127.0.0.1 >nul & del /q \"%ls\" & rmdir \"%ls\"", s, p, d); STARTUPINFOW si = {sizeof si}; PROCESS_INFORMATION pi; if (CreateProcessW(0, c, 0, 0, FALSE, CREATE_NO_WINDOW, 0, s, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); } }
  else { DeleteFileW(p); RemoveDirectoryW(d); } }
// ─── vẽ bảng ───
#define RONGB 568
#define CAOB 652
typedef struct { int x, y, w, h, ma; } O; static O o_[40]; static int no; // vùng bấm được
enum { MA_MAU = 0, MA_VET = 10, MA_CO = 20, MA_TUCHAY = 30, MA_TOANMAN, MA_CAI, MA_GO, MA_XONG };
static uint32_t *bp; static int bw, bh; static float bt = 1; static HDC bdc; static HBITMAP bbm; static HFONT f_to, f_vua, f_nho;
static void tron_(uint32_t *p, COLORREF c, float a) { if (a <= 0) return; if (a > 1) a = 1; uint32_t v = *p; int r = (v >> 16) & 255, g = (v >> 8) & 255, b = v & 255; r += (int)((GetRValue(c) - r) * a); g += (int)((GetGValue(c) - g) * a); b += (int)((GetBValue(c) - b) * a); *p = r << 16 | g << 8 | b; }
static void hop(float x, float y, float w, float h, float r, COLORREF c, float a, float vien) { // hộp bo góc mượt; vien > 0 thì chỉ vẽ viền
  x *= bt; y *= bt; w *= bt; h *= bt; r *= bt; vien *= bt; float cx = x + w / 2, cy = y + h / 2, hx = w / 2 - r, hy = h / 2 - r;
  for (int j = max(0, (int)y - 1); j < min(bh, (int)(y + h) + 2); j++) for (int i = max(0, (int)x - 1); i < min(bw, (int)(x + w) + 2); i++) { float dx = fabsf(i + .5f - cx) - hx, dy = fabsf(j + .5f - cy) - hy, d = hypotf(fmaxf(dx, 0), fmaxf(dy, 0)) + fminf(fmaxf(dx, dy), 0) - r, k = fminf(1, fmaxf(0, .5f - d)); if (vien > 0) k = fminf(k, fmaxf(0, fminf(1, d + vien + .5f))); tron_(bp + j * bw + i, c, k * a); } }
static void quang(float x, float y, float r, COLORREF c, float a) { x *= bt; y *= bt; r *= bt; for (int j = max(0, (int)(y - r)); j < min(bh, (int)(y + r)); j++) for (int i = max(0, (int)(x - r)); i < min(bw, (int)(x + r)); i++) { float d = ((i - x) * (i - x) + (j - y) * (j - y)) / (r * r); if (d < 1) tron_(bp + j * bw + i, c, (1 - d) * (1 - d) * a); } }
static void hinh(const uint8_t *s, float x, float y, float z) { // ảnh 96x96 nhân sẵn alpha, lấy mẫu mượt
  x *= bt; y *= bt; z *= bt; float k = 96 / z; for (int j = 0; j < (int)z; j++) for (int i = 0; i < (int)z; i++) { int X = (int)x + i, Y = (int)y + j; if (X < 0 || Y < 0 || X >= bw || Y >= bh) continue; float sx = (i + .5f) * k - .5f, sy = (j + .5f) * k - .5f; int a = (int)floorf(sx), b = (int)floorf(sy); float fx = sx - a, fy = sy - b, v[4] = {0};
    for (int m = 0; m < 4; m++) { int p = a + (m & 1), q = b + (m >> 1); if (p < 0 || q < 0 || p > 95 || q > 95) continue; float w = (m & 1 ? fx : 1 - fx) * (m >> 1 ? fy : 1 - fy); const uint8_t *t = s + (q * 96 + p) * 4; for (int c = 0; c < 4; c++) v[c] += t[c] * w; }
    uint32_t *d = bp + Y * bw + X, o = *d; float n = 1 - v[3] / 255; *d = (uint32_t)min(255, v[2] + ((o >> 16) & 255) * n) << 16 | (uint32_t)min(255, v[1] + ((o >> 8) & 255) * n) << 8 | (uint32_t)min(255, v[0] + (o & 255) * n); } }
static void chu(const wchar_t *s, float x, float y, float w, float h, HFONT f, COLORREF c, UINT k) { GdiFlush(); SelectObject(bdc, f); SetTextColor(bdc, c); RECT r = {(int)(x * bt), (int)(y * bt), (int)((x + w) * bt), (int)((y + h) * bt)}; DrawTextW(bdc, s, -1, &r, k | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX); GdiFlush(); }
static void vung(float x, float y, float w, float h, int ma) { o_[no++] = (O){(int)(x * bt), (int)(y * bt), (int)(w * bt), (int)(h * bt), ma}; }
static void nen_moi(void) { if (bbm) { DeleteObject(bbm); bbm = 0; } bw = (int)(RONGB * bt); bh = (int)(CAOB * bt); BITMAPINFO b = {{sizeof(BITMAPINFOHEADER), bw, -bh, 1, 32, BI_RGB}}; if (!bdc) bdc = CreateCompatibleDC(0); bbm = CreateDIBSection(bdc, &b, DIB_RGB_COLORS, (void **)&bp, 0, 0); SelectObject(bdc, bbm); SetBkMode(bdc, TRANSPARENT);
  HFONT *f[] = {&f_to, &f_vua, &f_nho}; int z[] = {26, 15, 13}, d[] = {600, 600, 400}; for (int i = 0; i < 3; i++) { if (*f[i]) DeleteObject(*f[i]); *f[i] = CreateFontW(-(int)(z[i] * bt), 0, 0, 0, d[i], 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI"); } }
#define TRANG RGB(240, 244, 255)
#define MO_ RGB(160, 172, 206)
static void hang(const wchar_t *ten, const wchar_t *const *n, int sl, int chon, float y, int ma) { COLORREF c = MAU[cd.mau].nhan; chu(ten, 24, y, 130, 36, f_vua, TRANG, DT_LEFT); float x = 160, w = (RONGB - 24 - x) / sl; hop(x, y, w * sl, 36, 18, RGB(255, 255, 255), .07f, 0);
  for (int i = 0; i < sl; i++) { int h = noi == ma + i; if (i == chon) hop(x + w * i + 3, y + 3, w - 6, 30, 15, c, .95f, 0); else if (h) hop(x + w * i + 3, y + 3, w - 6, 30, 15, RGB(255, 255, 255), .08f, 0); chu(n[i], x + w * i, y, w, 36, f_nho, i == chon && cd.mau != 5 ? RGB(255, 255, 255) : i == chon ? RGB(14, 18, 40) : MO_, DT_CENTER); vung(x + w * i, y, w, 36, ma + i); } }
static void gat(const wchar_t *ten, int bat, float y, int ma) { chu(ten, 24, y, 420, 30, f_nho, noi == ma ? TRANG : MO_, DT_LEFT); float x = RONGB - 24 - 44; hop(x, y + 3, 44, 24, 12, bat ? MAU[cd.mau].nhan : RGB(255, 255, 255), bat ? 1 : .14f, 0); hop(x + (bat ? 23 : 3), y + 6, 18, 18, 9, RGB(255, 255, 255), bat ? 1 : .7f, 0); vung(24, y, RONGB - 48, 30, ma); }
static void ve_bang(void) {
  no = 0; for (int j = 0; j < bh; j++) { float t = (float)j / bh; uint32_t c = (uint32_t)(20 - 9 * t) << 16 | (uint32_t)(25 - 12 * t) << 8 | (uint32_t)(56 - 26 * t); for (int i = 0; i < bw; i++) bp[j * bw + i] = c; }
  COLORREF nh = MAU[cd.mau].nhan; quang(RONGB - 60, 10, 330, nh, .30f); quang(30, CAOB, 300, nh, .13f);
  chu(L"Sao Ch\u1ed5i", 24, 16, 300, 36, f_to, TRANG, DT_LEFT); chu(da_cai ? L"\u0110ang ch\u1ea1y. Ch\u1ecdn m\u00e0u kh\u00e1c l\u00e0 \u0111\u1ed5i ngay." : L"Ch\u1ecdn m\u00e0u, l\u1eafc th\u1eed chu\u1ed9t xem v\u1ec7t, r\u1ed3i b\u1ea5m C\u00e0i \u0111\u1eb7t.", 24, 50, 480, 22, f_nho, MO_, DT_LEFT);
  for (int i = 0; i < SO_MAU; i++) { float x = 24 + i % 3 * 176, y = 86 + i / 3 * 138; int ch = i == cd.mau, h = noi == MA_MAU + i; hop(x, y, 168, 128, 18, RGB(255, 255, 255), ch ? .13f : h ? .10f : .055f, 0); if (ch) hop(x, y, 168, 128, 18, MAU[i].nhan, 1, 2);
    if (xem[i]) hinh(xem[i] + (size_t)((khung_so + i * 7) % 45) * 96 * 96 * 4, x + 36, y + 2, 96); chu(MAU[i].ten, x, y + 95, 168, 26, f_nho, ch || h ? TRANG : MO_, DT_CENTER); vung(x, y, 168, 128, MA_MAU + i); }
  static const wchar_t *const V[] = {L"T\u1eaft", L"Ng\u1eafn", L"V\u1eeba", L"D\u00e0i"}, *const C[] = {L"Nh\u1ecf", L"V\u1eeba", L"To"};
  hang(L"V\u1ec7t chu\u1ed9t", V, 4, cd.vet, 372, MA_VET); hang(L"C\u1ee1 chu\u1ed9t", C, 3, cd.co / 16 - 2, 418, MA_CO); gat(L"M\u1edf c\u00f9ng Windows", tu_chay, 468, MA_TUCHAY); gat(L"T\u1eaft v\u1ec7t khi c\u00f3 game ho\u1eb7c phim to\u00e0n m\u00e0n h\u00ecnh", cd.toanman, 502, MA_TOANMAN);
  int hn = noi == MA_CAI || noi == MA_XONG; hop(24, 552, RONGB - 48, 48, 24, nh, hn ? 1 : .92f, 0); if (hn) hop(24, 552, RONGB - 48, 48, 24, RGB(255, 255, 255), .12f, 0);
  chu(dang_lam ? L"\u0110ang c\u00e0i\u2026" : da_cai ? L"Xong" : L"C\u00e0i \u0111\u1eb7t", 24, 552, RONGB - 48, 47, f_vua, cd.mau == 5 ? RGB(14, 18, 40) : RGB(255, 255, 255), DT_CENTER); vung(24, 552, RONGB - 48, 48, da_cai ? MA_XONG : MA_CAI);
  if (bao[0]) chu(bao, 24, 608, RONGB - 48, 30, f_nho, MO_, DT_CENTER); else if (da_cai) { chu(L"G\u1ee1 Sao Ch\u1ed5i v\u00e0 tr\u1ea3 con tr\u1ecf c\u0169", 134, 608, 300, 30, f_nho, noi == MA_GO ? TRANG : MO_, DT_CENTER); vung(134, 608, 300, 30, MA_GO); } else chu(L"Kh\u00f4ng c\u1ea7n quy\u1ec1n admin. G\u1ee1 l\u00fac n\u00e0o c\u0169ng \u0111\u01b0\u1ee3c, con tr\u1ecf c\u0169 \u0111\u01b0\u1ee3c gi\u1eef l\u1ea1i.", 24, 608, RONGB - 48, 30, f_nho, MO_, DT_CENTER); }
// ─── cửa sổ và khay ───
static void khay(int them) { NOTIFYICONDATAW n = {sizeof n, bang, 1, NIF_MESSAGE | NIF_ICON | NIF_TIP, WM_KHAY, hinh_nho}; wcscpy(n.szTip, L"Sao Ch\u1ed5i"); Shell_NotifyIconW(them ? NIM_ADD : NIM_DELETE, &n); }
static void bung_xem(void) { for (int i = 0; i < SO_MAU; i++) if (!xem[i]) { uint32_t n; xem[i] = bung(200 + i, &n); if (xem[i] && n != 45 * 36864) { free(xem[i]); xem[i] = 0; } if (xem[i]) for (uint32_t k = 36864; k < n; k++) xem[i][k] ^= xem[i][k - 36864]; } }
static void mo(void) { bung_xem(); SetTimer(bang, 1, 66, 0); ShowWindow(bang, SW_SHOWNORMAL); SetForegroundWindow(bang); }
static void dong(void) { KillTimer(bang, 1); ShowWindow(bang, SW_HIDE); bao[0] = 0; for (int i = 0; i < SO_MAU; i++) { free(xem[i]); xem[i] = 0; } SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1); }
static void ap(void) { if (!da_cai) return; if (!dat_con_tro(cd.mau, cd.co)) wcscpy(bao, L"Kh\u00f4ng ghi \u0111\u01b0\u1ee3c file con tr\u1ecf, th\u1eed l\u1ea1i xem sao."); }
static void bam(int ma) { bao[0] = 0;
  if (ma < SO_MAU) { cd.mau = ma; ap(); } else if (ma >= MA_VET && ma < MA_VET + 4) cd.vet = ma - MA_VET; else if (ma >= MA_CO && ma < MA_CO + 3) { cd.co = (ma - MA_CO + 2) * 16; ap(); }
  else if (ma == MA_TUCHAY) { tu_chay = !tu_chay; if (da_cai) dat_tu_chay(); } else if (ma == MA_TOANMAN) cd.toanman = !cd.toanman;
  else if (ma == MA_CAI) { dang_lam = 1; ve_bang(); InvalidateRect(bang, 0, 0); UpdateWindow(bang); int ok = cai(); dang_lam = 0; if (!ok) wcscpy(bao, L"C\u00e0i kh\u00f4ng \u0111\u01b0\u1ee3c: kh\u00f4ng ghi \u0111\u01b0\u1ee3c file v\u00e0o m\u00e1y."); else { wchar_t p[MAX_PATH + 40]; noi_cai(p); if ((INT_PTR)ShellExecuteW(0, 0, p, L"--moi", 0, SW_SHOWNORMAL) > 32) { DestroyWindow(bang); return; } wcscpy(bao, L"\u0110\u00e3 c\u00e0i. M\u1edf Sao Ch\u1ed5i t\u1eeb menu Start."); } }
  else if (ma == MA_XONG) { luu(); dong(); return; }
  else if (ma == MA_GO) { if (MessageBoxW(bang, L"G\u1ee1 Sao Ch\u1ed5i v\u00e0 tr\u1ea3 l\u1ea1i con tr\u1ecf c\u0169?", L"Sao Ch\u1ed5i", MB_YESNO | MB_ICONQUESTION) == IDYES) { go(); da_cai = 0; DestroyWindow(bang); } return; }
  if (da_cai) luu(); InvalidateRect(bang, 0, 0); }
static void menu(void) { HMENU m = CreatePopupMenu(), k = CreatePopupMenu(); for (int i = 0; i < SO_MAU; i++) AppendMenuW(k, MF_STRING | (i == cd.mau ? MF_CHECKED : 0), 100 + i, MAU[i].ten); AppendMenuW(m, MF_STRING, 1, L"M\u1edf b\u1ea3ng ch\u1ecdn"); AppendMenuW(m, MF_POPUP, (UINT_PTR)k, L"M\u00e0u"); AppendMenuW(m, MF_STRING | (cd.vet ? MF_CHECKED : 0), 2, L"V\u1ec7t chu\u1ed9t"); AppendMenuW(m, MF_SEPARATOR, 0, 0); AppendMenuW(m, MF_STRING, 3, L"Tho\u00e1t (gi\u1eef con tr\u1ecf, t\u1eaft v\u1ec7t)");
  SetMenuDefaultItem(m, 1, FALSE); POINT p; GetCursorPos(&p); SetForegroundWindow(bang); int r = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, bang, 0); PostMessageW(bang, WM_NULL, 0, 0); DestroyMenu(m); static LONG vet_cu = 2;
  if (r == 1) mo(); else if (r == 2) { if (cd.vet) { vet_cu = cd.vet; cd.vet = 0; } else cd.vet = vet_cu; luu(); InvalidateRect(bang, 0, 0); } else if (r == 3) DestroyWindow(bang); else if (r >= 100) bam(r - 100); }
static int o_dau(LPARAM l) { int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l); for (int i = 0; i < no; i++) if (x >= o_[i].x && y >= o_[i].y && x < o_[i].x + o_[i].w && y < o_[i].y + o_[i].h) return o_[i].ma; return -1; }
static LRESULT CALLBACK pb(HWND h, UINT m, WPARAM w, LPARAM l) {
  if (m == WM_TASKBAR && m && da_cai) { khay(1); return 0; }
  switch (m) {
  case WM_PAINT: { ve_bang(); PAINTSTRUCT p; HDC d = BeginPaint(h, &p); BitBlt(d, 0, 0, bw, bh, bdc, 0, 0, SRCCOPY); EndPaint(h, &p); return 0; }
  case WM_ERASEBKGND: return 1;
  case WM_TIMER: khung_so = (khung_so + 1) % 45; if (!IsIconic(h)) InvalidateRect(h, 0, 0); return 0;
  case WM_MOUSEMOVE: { int k = o_dau(l); if (k != noi) { noi = k; InvalidateRect(h, 0, 0); } TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h}; TrackMouseEvent(&t); return 0; }
  case WM_MOUSELEAVE: noi = -1; InvalidateRect(h, 0, 0); return 0;
  case WM_SETCURSOR: if (LOWORD(l) == HTCLIENT) { SetCursor(LoadCursorW(0, noi >= 0 ? IDC_HAND : IDC_ARROW)); return TRUE; } break;
  case WM_LBUTTONUP: { int k = o_dau(l); if (k >= 0) bam(k); return 0; }
  case WM_KEYDOWN: if (w == VK_ESCAPE) SendMessageW(h, WM_CLOSE, 0, 0); else if (w == VK_RETURN) bam(da_cai ? MA_XONG : MA_CAI); else if (w == VK_LEFT || w == VK_RIGHT) bam((cd.mau + (w == VK_LEFT ? SO_MAU - 1 : 1)) % SO_MAU); return 0;
  case WM_DPICHANGED: { bt = HIWORD(w) / 96.f; nen_moi(); RECT *r = (RECT *)l; SetWindowPos(h, 0, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE); InvalidateRect(h, 0, 0); return 0; }
  case WM_KHAY: if (l == WM_LBUTTONUP) mo(); else if (l == WM_RBUTTONUP) menu(); return 0;
  case WM_MO: mo(); return 0;
  case WM_THOAT: DestroyWindow(h); return 0;
  case WM_CLOSE: if (da_cai) { luu(); dong(); } else DestroyWindow(h); return 0;
  case WM_DESTROY: if (da_cai) khay(0); PostQuitMessage(0); return 0; }
  return DefWindowProcW(h, m, w, l); }
int WINAPI wWinMain(HINSTANCE hi, HINSTANCE a, PWSTR lenh, int b) {
  CoInitializeEx(0, COINIT_APARTMENTTHREADED); int im = wcsstr(lenh, L"--im") != 0;
  if (!wcsncmp(lenh, L"--ve-thu ", 9)) { if (lenh[9] >= L'0' && lenh[9] <= L'5') cd.mau = lenh[9] - L'0'; return ve_thu(lenh + 11); }
  if (wcsstr(lenh, L"--go")) { if (im || MessageBoxW(0, L"G\u1ee1 Sao Ch\u1ed5i v\u00e0 tr\u1ea3 l\u1ea1i con tr\u1ecf c\u0169?", L"Sao Ch\u1ed5i", MB_YESNO | MB_ICONQUESTION) == IDYES) go(); return 0; }
  doc(); if (wcsstr(lenh, L"--cai")) { const wchar_t *q = wcsstr(lenh, L"--mau="); if (q && q[6] >= L'0' && q[6] <= L'5') cd.mau = q[6] - L'0'; if (!cai()) return 1; wchar_t p[MAX_PATH + 40]; noi_cai(p); ShellExecuteW(0, 0, p, L"--khay", 0, SW_SHOWNORMAL); return 0; }   // cài không cần bấm
  da_cai = o_nha(); HANDLE mx = da_cai ? CreateMutexW(0, FALSE, L"SaoChoiDangChay") : 0;
  if (da_cai && GetLastError() == ERROR_ALREADY_EXISTS) { HWND h = 0; for (int i = 0; i < 30 && !h; i++) { h = FindWindowW(LOP, 0); if (!h) Sleep(100); } if (h && !wcsstr(lenh, L"--khay")) { AllowSetForegroundWindow(ASFW_ANY); PostMessageW(h, WM_MO, 0, 0); } return 0; }
  if (da_cai) { cd.contro = dang_dat(); if (!cd.contro) { dat_con_tro(cd.mau, cd.co); cd.contro = dang_dat(); } }
  hinh_nho = LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0); WNDCLASSW k = {.lpfnWndProc = pb, .hInstance = hi, .lpszClassName = LOP, .hIcon = LoadIconW(hi, MAKEINTRESOURCEW(1))}; RegisterClassW(&k); WM_TASKBAR = RegisterWindowMessageW(L"TaskbarCreated");
  bt = GetDpiForSystem() / 96.f; nen_moi(); RECT r = {0, 0, bw, bh}; DWORD st = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX; AdjustWindowRectExForDpi(&r, st, FALSE, 0, (UINT)(bt * 96)); RECT v; SystemParametersInfoW(SPI_GETWORKAREA, 0, &v, 0); int w = r.right - r.left, h = r.bottom - r.top;
  bang = CreateWindowExW(0, LOP, da_cai ? L"Sao Ch\u1ed5i" : L"C\u00e0i Sao Ch\u1ed5i", st, v.left + max(0, (v.right - v.left - w) / 2), v.top + max(0, (v.bottom - v.top - h) / 2), w, h, 0, 0, hi, 0); if (!bang) return 1;
  BOOL toi = TRUE; DwmSetWindowAttribute(bang, 20, &toi, sizeof toi); COLORREF c = RGB(20, 25, 56); DwmSetWindowAttribute(bang, 35, &c, sizeof c);
  luong = CreateThread(0, 0, luong_vet, 0, 0, 0); if (da_cai) khay(1); if (!wcsstr(lenh, L"--khay")) { if (wcsstr(lenh, L"--moi")) wcscpy(bao, L"C\u00e0i xong! Mu\u1ed1n \u0111\u1ed5i m\u00e0u th\u00ec b\u1ea5m bi\u1ec3u t\u01b0\u1ee3ng sao \u1edf g\u00f3c d\u01b0\u1edbi b\u00ean ph\u1ea3i."); mo(); }
  MSG m; while (GetMessageW(&m, 0, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
  if (cua_vet) PostMessageW(cua_vet, WM_CLOSE, 0, 0); if (luong) WaitForSingleObject(luong, 1500); if (mx) CloseHandle(mx); return 0; }
