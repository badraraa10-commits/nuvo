#!/bin/sh
# Rasteriza os SF Symbols usados pelo menu lateral.
set -eu
cd "$(dirname "$0")/.."
python3 tools/icones-sf.py --family mt
