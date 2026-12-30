#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o verify2 verify2.c
echo "== control: box [-17,17], target 26 (prior evidence) =="
./verify2 -17 17 26
echo "== main: box [-20,20], target 26 =="
./verify2 -20 20 26
echo "== python clause/witness checks =="
python3 verify.py
echo "ALL TESTS PASS"
