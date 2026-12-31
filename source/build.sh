#!/bin/bash
# 필요한 것: i686-w64-mingw32-gcc (mingw-w64). 결과: 저장소 맨 위의 winmm.dll, version.txt, SAM5Pad.zip
# 새 판을 낼 때는 src/pad.h 의 VERSION 과 BUILD, src/res.rc 의 버전을 같이 올릴 것 (BUILD 가 커져야 자동 업데이트됨)
set -e
cd "$(dirname "$0")"; mkdir -p out
F="-O2 -Wall -Wextra -Wno-cast-function-type -Wno-int-to-pointer-cast -Wno-unused-parameter -Wno-misleading-indentation -Wno-missing-field-initializers -fno-strict-aliasing -mstackrealign -mno-sse2 -march=i686"
i686-w64-mingw32-windres src/res.rc -O coff -o out/res.o
i686-w64-mingw32-gcc $F -shared -static-libgcc -o ../winmm.dll src/main.c src/core.c src/hud.c src/input.c src/update.c src/fwd.S out/res.o src/winmm.def -luser32 -lgdi32 -ladvapi32 -lwininet -Wl,--enable-stdcall-fixup -s
V=$(sed -n 's/#define VERSION "\(.*\)"/\1/p' src/pad.h); B=$(sed -n 's/#define BUILD \([0-9]*\).*/\1/p' src/pad.h)
cd ..; printf 'build=%s\nversion=%s\nsha256=%s\n' "$B" "$V" "$(sha256sum winmm.dll | cut -d' ' -f1)" > version.txt
python3 source/manual/manual.py SAM5Pad-manual.pdf # reportlab, pillow 필요
rm -f SAM5Pad.zip; zip -q SAM5Pad.zip winmm.dll SAM5Pad-readme.txt SAM5Pad-manual.pdf; cat version.txt
