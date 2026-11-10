#!/usr/bin/env bash
# Rebuild from the pinned source. For the submitted prebuilt image use load_and_run.sh.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
IMAGE="${IMAGE:-bolt-ext-tsp-refine:20261109}"
docker build --build-arg BUILD_JOBS="${BUILD_JOBS:-4}" -f "$ROOT/docker/Dockerfile" -t "$IMAGE" "$ROOT"
mkdir -p "$ROOT/results/reproduction"
docker run --rm --cpus=2 --memory=8g --user "$(id -u):$(id -g)" \
  -e REPEAT="${REPEAT:-15}" -e ITERS="${ITERS:-40000000}" \
  -v "$ROOT/results/reproduction:/work/results" "$IMAGE"
