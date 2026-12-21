#!/usr/bin/env python3
"""Verify MAP's pi output against mpmath. Usage: verify_pi.py <file|->"""
import sys, re
from mpmath import mp

raw = (open(sys.argv[1], 'rb').read() if len(sys.argv) > 1 and sys.argv[1] != '-'
       else sys.stdin.buffer.read())
emitted = re.sub(rb'[^0-9]', b'', raw).decode()
if not emitted:
    sys.exit("no digits found")

mp.dps = len(emitted) + 20
reference = mp.nstr(mp.pi, len(emitted) + 10, strip_zeros=False).replace('.', '')

correct = 0
for a, b in zip(reference, emitted):
    if a != b:
        break
    correct += 1

print(f"emitted : {len(emitted)} digits")
print(f"correct : {correct} digits")
if correct < len(emitted):
    print(f"diverges at digit {correct+1}: "
          f"expected {reference[correct]}, got {emitted[correct]}")
    print(f"  reference ...{reference[max(0,correct-12):correct+8]}")
    print(f"  MAP       ...{emitted[max(0,correct-12):correct+8]}")
