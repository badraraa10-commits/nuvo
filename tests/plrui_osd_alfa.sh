#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
B=$(mktemp -d); trap 'rm -rf "$B"' EXIT
cc tests/plrui_osd_alfa.c src/plrui.c -Isrc -lm -o "$B/t"
"$B/t"
