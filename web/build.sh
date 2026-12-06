#!/usr/bin/env bash
# Builds the WebAssembly engine and assembles a deployable folder in web/dist/.
# Usage: web/build.sh            (release)
#        DEBUG=1 web/build.sh    (debug symbols, no optimisation)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EMSDK_ENV="${EMSDK_ENV:-$HOME/emsdk/emsdk_env.sh}"

if ! command -v emcc >/dev/null 2>&1; then
  # shellcheck disable=SC1090
  source "$EMSDK_ENV" >/dev/null 2>&1
fi

cd "$ROOT"
emmake make -j"$(nproc)" DEBUG="${DEBUG:-0}"

DIST="$ROOT/web/dist"
rm -rf "$DIST"
mkdir -p "$DIST"
cp bin/Emscripten/s1fs2a.js bin/Emscripten/s1fs2a.wasm "$DIST/"
cp web/index.html web/launcher.js web/manifest.json web/icon-*.png "$DIST/"
BUILD_ID="$(date +%Y%m%d%H%M%S)"
sed "s/__BUILD_ID__/$BUILD_ID/" web/sw.js > "$DIST/sw.js"
echo "Built $DIST (build $BUILD_ID)"
