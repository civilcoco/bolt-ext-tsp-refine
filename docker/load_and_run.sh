#!/usr/bin/env bash
# Offline reproduction using the exact submitted image; no GPUs are requested.
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
cd "$HERE"
sha256sum -c image.sha256
docker load -i bolt-ext-tsp-refine.tar.gz
mkdir -p "$ROOT/results/reproduction"
docker run --rm --cpus=2 --memory=8g --user "$(id -u):$(id -g)" \
  -e REPEAT="${REPEAT:-15}" -e ITERS="${ITERS:-40000000}" \
  -v "$ROOT/results/reproduction:/work/results" bolt-ext-tsp-refine:20261109
