#!/usr/bin/env bash
# Collect a BOLT profile using BOLT's own instrumentation. This does not need
# perf/LBR, which is often unavailable inside containers and VMs.
#   usage: collect_profile.sh <binary> <output.fdata> [workload-args]
set -euo pipefail

BIN="$1"
OUT="$2"
shift 2
OUT="$(realpath -m "$OUT")"
TMP="$(mktemp -d "$(dirname "$OUT")/instrument.XXXXXX")"
INST="$TMP/bench.inst"
trap 'rm -f "$INST" "$TMP/profile.fdata"; rmdir "$TMP"' EXIT

if ! llvm-bolt "$BIN" -instrument -instrumentation-file="$TMP/profile.fdata" \
    -o "$INST" > "$OUT.instrument.log" 2>&1; then
  cat "$OUT.instrument.log" >&2
  exit 1
fi
chmod +x "$INST"

"$INST" "$@" > /dev/null

if [ ! -s "$TMP/profile.fdata" ]; then
  echo "ERROR: instrumented binary did not produce its isolated profile" >&2
  exit 1
fi
cp "$TMP/profile.fdata" "$OUT"
echo "profile written: $OUT ($(wc -c < "$OUT") bytes)"
