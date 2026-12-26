#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o dense287 dense287.c -lm
gcc -O3 -o alt_dense287 alt_dense287.c -lm
nice -n 10 python3 verify.py
for a in 2 3 4 5 6 7 8 9 10 11 12; do nice -n 10 ./dense287 $a; done
if [ "$FULL" = "1" ]; then
  for a in 13 14 15; do nice -n 10 ./dense287 $a; done
  nice -n 10 ./alt_dense287 12
fi
