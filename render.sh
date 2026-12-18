#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p frames
for f in art/*.png; do
  if command -v magick >/dev/null; then magick "$f" -depth 8 "rgb:${f%.png}.bin"
  else convert "$f" -depth 8 "rgb:${f%.png}.bin"; fi
done
g++ -std=c++17 -Ofast -march=native fluid.cpp -o fluid
bash build
./fluid
if [ "$#" -gt 0 ]; then
  ./movie 1280 0 "$@"
  exit
fi
bash part 0 269
bash part 269 497
bash part 497 828
bash part 828 1200
bash mux.sh
