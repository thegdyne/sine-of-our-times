#!/usr/bin/env bash
# How much of one processor core the built Standalone takes while it runs: the panel, and the
# rest (the sound). Fails when either is over its limit. Linux, on the machine's own screen.
#
#   scripts/weight.sh                      the release build
#   BUILD=build-linux scripts/weight.sh    the dev build, when it has a Standalone
#   PANEL_LIMIT=60 SOUND_LIMIT=30 are the limits, in percent
#
# Over the limit is a fault to fix, not a limit to raise: a panel that takes a core takes it from the music.
# Leave its window in view and don't touch it: covered up, the panel isn't drawn.
set -euo pipefail
cd "$(dirname "$0")/.."
source scripts/identity.sh
APP="${APP:-${BUILD:-build-linux-release}/Pamplejuce_artefacts/Release/Standalone/$PRODUCT_NAME}"
[ -x "$APP" ] || { echo "error: no Standalone at $APP: run scripts/release.sh" >&2; exit 1; }

"$APP" >/dev/null 2>&1 &
APP_PID=$!
trap 'kill "$APP_PID" 2>/dev/null || true' EXIT

# Processor time so far, in clock ticks, of the app and everything it started: "panel sound".
ticks() {
    ps -eo pid=,ppid= | awk -v root="$APP_PID" '
        { parent[$1] = $2 }
        END { for (p in parent) { q = p; while (q in parent && q != root) q = parent[q]; if (q == root) print p } }' |
    while read -r pid; do
        [ -r "/proc/$pid/stat" ] && sed -E 's/^[0-9]+ \((.*)\) /\1\t/' "/proc/$pid/stat" 2>/dev/null || true
    done | awk -F'\t' '{ split($2, f, " "); if ($1 ~ /^WebKit/) panel += f[12] + f[13]; else sound += f[12] + f[13] } END { print panel + 0, sound + 0 }'
}

SECONDS_MEASURED=8
sleep 8
kill -0 "$APP_PID" 2>/dev/null || { echo "error: it closed by itself" >&2; exit 1; }
read -r PANEL_0 SOUND_0 < <(ticks)
sleep "$SECONDS_MEASURED"
read -r PANEL_1 SOUND_1 < <(ticks)
[ "$PANEL_1" -gt 0 ] || { echo "error: no panel was running" >&2; exit 1; }
PER=$(( $(getconf CLK_TCK) * SECONDS_MEASURED ))
PANEL=$(( (PANEL_1 - PANEL_0) * 100 / PER ))
SOUND=$(( (SOUND_1 - SOUND_0) * 100 / PER ))
PANEL_LIMIT="${PANEL_LIMIT:-60}" SOUND_LIMIT="${SOUND_LIMIT:-30}"
echo "$PRODUCT_NAME: panel ${PANEL}% of a core (limit ${PANEL_LIMIT}), sound ${SOUND}% (limit ${SOUND_LIMIT})"
if [ "$PANEL" -gt "$PANEL_LIMIT" ] || [ "$SOUND" -gt "$SOUND_LIMIT" ]; then echo "TOO HEAVY"; exit 1; fi
echo "light enough"
