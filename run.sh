#!/bin/sh
set -e
gcc -O2 -o compute compute.c
nice -n 10 ./compute table b390246.txt 300 table300.txt
head -301 table10000.txt > table300.expected
diff table300.txt table300.expected
nice -n 10 ./compute single 20000
python3 verify.py
echo "RUN PASS"
