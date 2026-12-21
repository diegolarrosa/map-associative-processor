#!/usr/bin/env bash
# tools/demanda/patch.sh — PATCH_MAS de tools/fastsim/patch.sh (ver tools/demanda/patch.py)
set -euo pipefail
python3 "$(dirname "${BASH_SOURCE[0]}")/patch.py"
