#!/bin/bash
# dung.sh: dựng SaoChoi-Setup.exe bằng llvm-mingw (đặt LLVM_MINGW nếu để chỗ khác)
set -e; cd "$(dirname "$0")"; B=${LLVM_MINGW:-$(ls -d ~/.cache/llvm-mingw/*/ | tail -1)}/bin; T=$B/x86_64-w64-mingw32
"$T-windres" -c 65001 sao-choi.rc -O coff -o sao-choi.res
"$T-clang" -municode -mwindows -O2 -ffast-math -Wall -Wno-misleading-indentation -static -s -o ../SaoChoi-Setup.exe chinh.c vet.c con-tro.c nen.c sao-choi.res -lgdi32 -luser32 -lshell32 -lole32 -luuid -ldwmapi -ladvapi32
rm -f sao-choi.res; ls -la ../SaoChoi-Setup.exe
