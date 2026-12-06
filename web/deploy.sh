#!/usr/bin/env bash
# Builds the sites and publishes the one for this repo to its gh-pages branch (GitHub Pages).
# Usage: web/deploy.sh [remote]     (default: the remote the current branch tracks)
# The site folder is picked by the remote's repo name: s1f-web -> web/dist/s1f-web/, s2a-web -> web/dist/s2a-web/.
# Only the files in that folder are published: engine, launcher, manifest, service worker, icons.
# Game data is never part of web/dist/.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
REMOTE="${1:-$(git -C "$ROOT" rev-parse --abbrev-ref --symbolic-full-name '@{u}' | cut -d/ -f1)}"
URL="$(git -C "$ROOT" remote get-url "$REMOTE")"
SITE="$(basename "$URL" .git)"

"$ROOT/web/build.sh"

DIST="$ROOT/web/dist/$SITE"
if [ ! -f "$DIST/index.html" ]; then
    echo "No site '$SITE' in web/games.json (remote $REMOTE -> $URL)" >&2
    exit 1
fi
# Refuse to publish anything that looks like game data
if find "$DIST" -iname '*.rsdk*' -o -iname '*.zip' -o -iname 'SData.bin' -o -iname 'settings.ini' | grep -q .; then
    echo "Refusing to deploy: game data found in $DIST" >&2
    exit 1
fi

STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
cp -R "$DIST"/. "$STAGE"/
touch "$STAGE/.nojekyll" # serve files as-is

SRC_COMMIT="$(git -C "$ROOT" rev-parse --short HEAD)"
git -C "$STAGE" init -q -b gh-pages
git -C "$STAGE" add -A
git -C "$STAGE" -c user.name="$(git -C "$ROOT" log -1 --format=%an)" -c user.email="$(git -C "$ROOT" log -1 --format=%ae)" \
    commit -q -m "Deploy web build from $SRC_COMMIT"
git -C "$STAGE" push -q --force "$URL" gh-pages
echo "Published $SITE ($SRC_COMMIT) to gh-pages on $REMOTE"
