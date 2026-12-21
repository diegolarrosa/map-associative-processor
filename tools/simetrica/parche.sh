#!/usr/bin/env bash
# tools/simetrica/parche.sh — PATCH para build_conf.sh: cascadas simetricas (ver parche.py)
set -euo pipefail
python3 -I "$(dirname "${BASH_SOURCE[0]}")/parche.py"
