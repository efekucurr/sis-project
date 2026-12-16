#!/usr/bin/env bash
set -Eeuo pipefail

if [[ "$(docker container inspect -f '{{.State.Running}}' sis-app 2>/dev/null)" != "true" ]]; then
  echo "[test] ERROR: sis-app is not running. Run ./scripts/start.sh first." >&2
  exit 1
fi

docker exec sis-app ctest --test-dir /app/build --output-on-failure
