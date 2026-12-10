#!/bin/sh
# Serve: gcc, python3 con numpy, scipy, soundfile.
set -e
mkdir -p build
[ -d build/fm1_open ] || git clone -q --depth 1 https://github.com/m-vave/fm1_open build/fm1_open
gcc -O2 -w -Ibuild/fm1_open/web/synth -Ibuild/fm1_open/sdk/include tools/sea.c build/fm1_open/web/synth/sea_decode.c -o build/sea
python3 tools/demo.py
