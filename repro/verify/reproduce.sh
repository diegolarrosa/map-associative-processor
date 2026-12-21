#!/usr/bin/env bash
# Full reproduction of the published measurements. Runs by default in the
# Docker image; also usable directly on a Linux host after ./repro/build.sh.
set -uo pipefail

# Locate the repository root. Inside the Docker image this script is installed
# at /usr/local/bin/reproduce, so a path relative to the script does NOT point
# at the repo; prefer /work, fall back to the script's parent for host use.
if [ -f /work/repro/build.sh ]; then
   cd /work
else
   cd "$(dirname "${BASH_SOURCE[0]}")/../.."
fi

for b in ./add_scaling ./pi; do
   [ -x "$b" ] || { echo "missing binary: $b"; echo "run ./repro/build.sh first"; exit 1; }
done

line(){ printf '%s\n' "------------------------------------------------------------"; }

line
echo "MAP associative processor — reproduction"
echo "source: archive/ (2004-2008, unmodified)   compiler: $(gcc --version | head -1)"
line

echo
echo "[1/3] Addition: cycles vs operand width  (objective A4)"
echo "      expected law: cycles = 2.5*L^2 + 4.5*L + 53,  L = log2(bits)"
echo
./add_scaling 2>/dev/null | grep -v -i pause || true

echo
line
echo "[2/3] Pi by nested radicals  (objective A6, acceptance test)"
echo "      expected: 78 digits emitted, 75 correct, diverging at digit 76"
echo
./pi 40 > /tmp/pi_digits.txt
echo -n "digits: "; cat /tmp/pi_digits.txt; echo
python3 repro/verify/verify_pi.py /tmp/pi_digits.txt

echo
line
echo "[3/3] Compiler independence"
echo "      the same sources built with clang must give identical cycle counts"
echo
# generated inside tools/ so that the script resolves the repo root correctly
sed 's/^gcc /clang /; s/^g++ /clang++ /' repro/build.sh > repro/.build_clang.sh
bash repro/.build_clang.sh repro/bench/pi.cpp pi_clang > /dev/null
rm -f repro/.build_clang.sh
./pi_clang 40 > /tmp/pi_clang.txt 2>/tmp/pi_clang_cycles.txt
if cmp -s /tmp/pi_digits.txt /tmp/pi_clang.txt; then
   echo "  gcc and clang: IDENTICAL output"
else
   echo "  gcc and clang: OUTPUT DIFFERS  <-- unexpected, please report"
fi
grep -o 'clock_1=[0-9]*' /tmp/pi_clang_cycles.txt | sed 's/^/  clang: /'

echo
line
echo "Done. See docs/history/PI-VERIFICATION.md and docs/history/A4-SCALING.md for the"
echo "interpretation, and archive/ for the untouched 2004-2008 sources."
line
