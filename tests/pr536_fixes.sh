#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
work=$(mktemp -d /tmp/nuvio-pr536.XXXXXX)
trap 'rm -rf "$work"' EXIT
linker=-Wl,--gc-sections
if [ "$(uname -s)" = Darwin ]; then linker=-Wl,-dead_strip; fi
flags=(-Isrc -I/opt/homebrew/include -I/opt/homebrew/include/SDL2
  -ffunction-sections -fdata-sections "$linker" -Wno-deprecated-declarations)
cc "${flags[@]}" -DTEST_SHEET tests/pr536_fixes.c -lm -o "$work/sheet"
cc "${flags[@]}" -DNV_ASS_LIBASS tests/pr536_fixes.c \
  $(pkg-config --cflags --libs libass) -lm -o "$work/shadow"
rc=0
"$work/sheet" || rc=1
"$work/shadow" || rc=1
exit "$rc"
