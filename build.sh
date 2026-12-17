#!/usr/bin/env bash
set -eu
case "$1" in
  x86) target=i686 ;;
  x64) target=x86_64 ;;
  ARM64) target=aarch64 ;;
  *) exit 2 ;;
esac
prefix=$target-w64-mingw32
out=build/$1
mkdir -p "$out"
"$prefix-windres" -I res -i res/ScriptMatrix.rc -O coff -o "$out/res.o"
"$prefix-clang" -Os -c scrnsave/scrnsave.c -o "$out/saver.o"
"$prefix-clang++" -Os -static -s -mwindows matrix.cpp "$out/saver.o" "$out/res.o" -o "$out/MatrixSS.scr"
"$prefix-clang++" -Os -static -s tests/windows.cpp "$out/saver.o" "$out/res.o" -lgdi32 -o "$out/test.exe"
