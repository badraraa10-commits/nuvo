#!/bin/sh
# Compatibilidade: os icones de ajustes agora usam os SF Symbols empacotados.
set -eu
cd "$(dirname "$0")/.."
python3 tools/icones-sf.py --family aj
