#!/usr/bin/env bash
# Run every native_sim test in a Linux container (works on macOS and Linux).
# Extra arguments go to twister, e.g. tools/host-tests.sh -s rfc.log_format
set -euo pipefail

repo=$(cd "$(dirname "$0")/.." && pwd)
workspace=$(dirname "$repo")
image=rfc-host-tests

if [ ! -d "$workspace/zephyr/scripts" ]; then
  echo "No Zephyr in $workspace: run 'west update' first (see README.md)." >&2
  exit 1
fi

# The build context is Zephyr's scripts folder, for its requirements files.
docker build -q -t "$image" -f "$repo/tools/docker/Dockerfile" "$workspace/zephyr/scripts" >/dev/null

docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -v "$workspace:/workspace" "$image" \
  west twister -T "$(basename "$repo")" -p native_sim/native/64 \
  --outdir build/twister-host --clobber-output --inline-logs "$@"
