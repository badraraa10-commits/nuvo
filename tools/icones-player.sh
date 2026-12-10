#!/bin/sh
# Rasteriza os SF Symbols usados pelo player.
set -eu
cd "$(dirname "$0")/.."
python3 tools/icones-sf.py --family pl
