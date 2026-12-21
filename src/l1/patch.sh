#!/usr/bin/env bash
# Corre sobre la COPIA temporal de las fuentes (build_conf.sh, variable PATCH).
# Los desvios estan en src/l1/patch.py.
set -euo pipefail
python3 "$(dirname "${BASH_SOURCE[0]}")/patch.py"
