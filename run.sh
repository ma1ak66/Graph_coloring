#!/bin/sh
set -e
python3 mariam/instances.py
g++ -std=c++17 -O3 -Imariam -Isara_mohamed -Imalak reem/main.cpp -o color
python3 reem/bench.py
python3 malak/ablation.py
