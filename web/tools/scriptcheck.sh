#!/usr/bin/env bash
# Usage: web/tools/scriptcheck.sh <game folder>   -> unique script errors, one per line
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
GAME="$(cd "$1" && pwd)"
command -v emcc >/dev/null 2>&1 || source "${EMSDK_ENV:-$HOME/emsdk/emsdk_env.sh}" >/dev/null 2>&1
cd "$ROOT"
emmake make -j"$(nproc)" >/dev/null   # engine objects (web flags)
OUT=obj/Emscripten/scriptcheck.js
OBJS=$(find obj/Emscripten -name "*.o" ! -name main.o | sort)
em++ -std=c++17 -fsigned-char -O1 -fwasm-exceptions -sUSE_SDL=2 -sUSE_OGG=1 -sUSE_VORBIS=1 \
    -DBASE_PATH='"/s1f/"' -DFORCE_CASE_INSENSITIVE -IRSDKv4 -IRSDKv4/NativeObjects \
    -Idependencies/all/tinyxml2 -Idependencies/all/theoraplay -Idependencies/all/stb-image \
    web/tools/scriptcheck.cpp $OBJS -o "$OUT" \
    -sENVIRONMENT=node -sNODERAWFS=1 -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=192MB -sSTACK_SIZE=1MB -sEXIT_RUNTIME=1
NODE="$(ls -d "$HOME"/emsdk/node/*/bin/node | head -1)"
"$NODE" "$OUT" "$GAME" > obj/Emscripten/scriptcheck.log 2>&1 || true
grep -E '^(SCRIPTCHECK|FATAL)' obj/Emscripten/scriptcheck.log | sort -u || echo "no script errors"
grep -c '^STAGE' obj/Emscripten/scriptcheck.log | sed 's/^/stages checked: /'
grep -q '^DONE' obj/Emscripten/scriptcheck.log || { echo "scriptcheck did not finish:"; tail -20 obj/Emscripten/scriptcheck.log; }
