// cài và gỡ bộ con trỏ của Windows, chỉ đụng tới phần của người đang đăng nhập (HKCU)
#include "sao-choi.h"
#define K_CT L"Control Panel\\Cursors"
#define K_SC L"Software\\SaoChoi"
#define K_CU L"Software\\SaoChoi\\ConTroCu"
#ifndef SPI_SETCURSORS
#define SPI_SETCURSORS 0x57
#endif
static const wchar_t *VAI[] = {L"Arrow",L"Help",L"AppStarting",L"Wait",L"Crosshair",L"IBeam",L"NWPen",L"No",L"SizeNS",L"SizeWE",L"SizeNWSE",L"SizeNESW",L"SizeAll",L"UpArrow",L"Hand",L"Pin",L"Person"};
#define NV 17
static int doc_chu(const wchar_t *k, const wchar_t *t, wchar_t *o, DWORD n, DWORD *loai) { HKEY h; o[0] = 0; if (RegOpenKeyExW(HKEY_CURRENT_USER, k, 0, KEY_READ, &h)) return 0; DWORD z = (n - 1) * 2, l = 0; LONG e = RegQueryValueExW(h, t, 0, &l, (BYTE *)o, &z); RegCloseKey(h); if (e || (l != REG_SZ && l != REG_EXPAND_SZ)) { o[0] = 0; return 0; } o[z / 2] = 0; if (loai) *loai = l; return 1; }
static int doc_so(const wchar_t *k, const wchar_t *t, DWORD *o) { DWORD z = 4; return !RegGetValueW(HKEY_CURRENT_USER, k, t, RRF_RT_REG_DWORD, 0, o, &z); }
static void ghi_chu(const wchar_t *k, const wchar_t *t, const wchar_t *v, DWORD loai) { HKEY h; if (RegCreateKeyExW(HKEY_CURRENT_USER, k, 0, 0, 0, KEY_WRITE, 0, &h, 0)) return; RegSetValueExW(h, t, 0, loai, (const BYTE *)v, (DWORD)(wcslen(v) + 1) * 2); RegCloseKey(h); }
static void ghi_so(const wchar_t *k, const wchar_t *t, DWORD v) { RegSetKeyValueW(HKEY_CURRENT_USER, k, t, REG_DWORD, &v, 4); }
void thu_muc(wchar_t *o) { if (SHGetFolderPathW(0, CSIDL_LOCAL_APPDATA, 0, 0, o)) GetTempPathW(MAX_PATH, o); wcscat(o, L"\\SaoChoi"); }
static int ghi_file(const wchar_t *p, const uint8_t *d, uint32_t n) { HANDLE f = CreateFileW(p, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0); if (f == INVALID_HANDLE_VALUE) return 0; DWORD w = 0; int ok = WriteFile(f, d, n, &w, 0) && w == n; CloseHandle(f); return ok; }
// gói: số vai, rồi mỗi vai {tên[12], số khung, nhịp, cỡ một khung}, rồi các khung (khung sau chỉ là phần khác khung trước)
static int xuat(int mau, const wchar_t *dir) {
  uint32_t n; uint8_t *g = bung(100 + mau, &n); if (!g) return 0; uint32_t nv; memcpy(&nv, g, 4); uint8_t *p = g + 4 + nv * 24; int ok = 1;
  for (uint32_t v = 0; v < nv && ok; v++) { uint8_t *d = g + 4 + v * 24; char ten[13] = {0}; memcpy(ten, d, 12); uint32_t k, j, z; memcpy(&k, d + 12, 4); memcpy(&j, d + 16, 4); memcpy(&z, d + 20, 4); wchar_t f[MAX_PATH + 32];
    if (k == 1) { swprintf(f, MAX_PATH + 32, L"%ls\\%hs.cur", dir, ten); ok = ghi_file(f, p, z); p += z; continue; }
    uint32_t tong = 12 + 8 + 36 + 12 + k * (8 + z); uint8_t *o = malloc(tong), *q = o, *tr = 0; uint32_t t;
#define U(x) (t = (x), memcpy(q, &t, 4), q += 4)
#define T4(x) (memcpy(q, x, 4), q += 4)
    T4("RIFF"); U(tong - 8); T4("ACON"); T4("anih"); U(36); U(36); U(k); U(k); U(0); U(0); U(0); U(0); U(j); U(1); T4("LIST"); U(4 + k * (8 + z)); T4("fram");
    for (uint32_t i = 0; i < k; i++) { if (tr) for (uint32_t b = 0; b < z; b++) p[b] ^= tr[b]; tr = p; T4("icon"); U(z); memcpy(q, p, z); q += z; p += z; }
    swprintf(f, MAX_PATH + 32, L"%ls\\%hs.ani", dir, ten); ok = ghi_file(f, o, tong); free(o); }
  free(g); return ok; }
int dang_dat(void) { wchar_t a[1024]; doc_chu(K_CT, L"Arrow", a, 1024, 0); return wcsstr(a, L"\\SaoChoi\\") != 0; }
static void doi_co(int co) { SystemParametersInfoW(0x2029, 0, (PVOID)(INT_PTR)co, SPIF_UPDATEINIFILE); }   // cỡ con trỏ, giống thanh kéo trong Cài đặt của Windows
static void giu_cu(void) { // nhớ con trỏ đang dùng, chỉ một lần
  DWORD co; if (doc_so(K_CU, L"DaLuu", &co) || dang_dat()) return; wchar_t v[1024]; DWORD l;
  for (int i = 0; i < NV; i++) if (doc_chu(K_CT, VAI[i], v, 1024, &l)) ghi_chu(K_CU, VAI[i], v, l);
  if (doc_chu(K_CT, L"", v, 1024, &l)) ghi_chu(K_CU, L"TenBo", v, l);
  if (doc_so(K_CT, L"Scheme Source", &co)) ghi_so(K_CU, L"Nguon", co); if (doc_so(K_CT, L"CursorBaseSize", &co)) ghi_so(K_CU, L"Co", co);
  if (doc_so(L"Software\\Microsoft\\Accessibility", L"CursorSize", &co)) ghi_so(K_CU, L"CoTroNang", co); ghi_so(K_CU, L"DaLuu", 1); }
void don_mau(int tru) { wchar_t d[MAX_PATH + 32], p[MAX_PATH + 80]; thu_muc(d); for (int i = 0; i < SO_MAU; i++) if (i != tru) { for (int j = 0; j < 15; j++) for (int k = 0; k < 2; k++) { swprintf(p, MAX_PATH + 80, L"%ls\\%ls\\%ls.%ls", d, MAU[i].ma, VAI[j], k ? L"ani" : L"cur"); DeleteFileW(p); } swprintf(p, MAX_PATH + 80, L"%ls\\%ls", d, MAU[i].ma); RemoveDirectoryW(p); } }
int dat_con_tro(int mau, int co) {
  wchar_t d[MAX_PATH + 32], p[MAX_PATH + 64]; thu_muc(d); CreateDirectoryW(d, 0); wcscat(d, L"\\"); wcscat(d, MAU[mau].ma); CreateDirectoryW(d, 0); if (!xuat(mau, d)) return 0; giu_cu();
  for (int i = 0; i < NV; i++) { const wchar_t *t = i >= 15 ? L"Hand" : VAI[i]; swprintf(p, MAX_PATH + 64, L"%ls\\%ls.ani", d, t); if (GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES) swprintf(p, MAX_PATH + 64, L"%ls\\%ls.cur", d, t); ghi_chu(K_CT, VAI[i], p, REG_SZ); }
  ghi_chu(K_CT, L"", L"Sao Ch\u1ed5i", REG_SZ); ghi_so(K_CT, L"Scheme Source", 0); ghi_so(K_CT, L"CursorBaseSize", co); ghi_so(L"Software\\Microsoft\\Accessibility", L"CursorSize", (co - 32) / 16 + 1);
  SystemParametersInfoW(SPI_SETCURSORS, 0, 0, SPIF_SENDCHANGE); doi_co(co); don_mau(mau); return 1; }
void tra_con_tro(void) {
  if (!dang_dat()) return; wchar_t v[1024]; DWORD l, co = 32, x;
  for (int i = 0; i < NV; i++) { l = REG_EXPAND_SZ; if (!doc_chu(K_CU, VAI[i], v, 1024, &l)) v[0] = 0; ghi_chu(K_CT, VAI[i], v, l); }   // trống = con trỏ mặc định của Windows
  l = REG_SZ; doc_chu(K_CU, L"TenBo", v, 1024, &l); ghi_chu(K_CT, L"", v, l); ghi_so(K_CT, L"Scheme Source", doc_so(K_CU, L"Nguon", &x) ? x : 0); if (doc_so(K_CU, L"Co", &x)) co = x;
  ghi_so(K_CT, L"CursorBaseSize", co); ghi_so(L"Software\\Microsoft\\Accessibility", L"CursorSize", doc_so(K_CU, L"CoTroNang", &x) ? x : 1);
  SystemParametersInfoW(SPI_SETCURSORS, 0, 0, SPIF_SENDCHANGE); doi_co(co); RegDeleteTreeW(HKEY_CURRENT_USER, K_CU); }
