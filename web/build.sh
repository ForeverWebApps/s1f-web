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
cp bin/Emscripten/s1fs2a.js bin/Emscripten/s1fs2a.wasm web/launcher.js "$DIST/"
BUILD_ID="$(date +%Y%m%d%H%M%S)"
# One page/manifest/service worker per game in web/games.json (Sonic 1 at the root, others in subfolders)
python3 -I web/tools/make_pages.py "$ROOT" "$BUILD_ID"
echo "Built $DIST (build $BUILD_ID)"
