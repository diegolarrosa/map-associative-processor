#!/usr/bin/env bash
# tools/simetrica/parche_l1.sh — PATCH: los desvios de src/l1/ y despues las cascadas simetricas
set -euo pipefail
AQUI="$(dirname "${BASH_SOURCE[0]}")"
bash "$AQUI/../../src/l1/patch.sh"
python3 -I "$AQUI/parche.py"
