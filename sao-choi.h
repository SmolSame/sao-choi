#pragma once
#ifndef UNICODE
#define UNICODE
#define _UNICODE
#endif
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <dwmapi.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SO_MAU 6
typedef struct { const wchar_t *ma, *ten; float vet[5][3], bui[3], vang[3]; COLORREF nhan; } Mau;
extern const Mau MAU[SO_MAU];
// cài đặt, đọc từ nhiều luồng
typedef struct { volatile LONG mau, vet, co, contro, toanman; } CaiDat;   // vet: 0 tắt 1 ngắn 2 vừa 3 dài; co: 32/48/64; toanman: 1 = tắt vệt khi có app toàn màn hình
extern CaiDat cd;
uint8_t *bung(int id, uint32_t *n);                 // giải nén một gói trong file .exe
int  dat_con_tro(int mau, int co);                  // 1 nếu được
void tra_con_tro(void);                             // về con trỏ có trước khi dùng Sao Chổi
void don_mau(int tru);                              // xoá file của các màu khác
int  dang_dat(void);
void thu_muc(wchar_t *o);
DWORD WINAPI luong_vet(void *);
extern HWND cua_vet;
int  ve_thu(const wchar_t *file);                   // vẽ một vệt giả ra file, để kiểm tra
