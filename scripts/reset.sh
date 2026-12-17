#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VOLUME="sis-pgdata"

log() { printf '[reset] %s\n' "$*"; }
trap 'echo "[reset] ERROR: failed at line $LINENO" >&2' ERR

"$SCRIPT_DIR/stop.sh"

if docker volume inspect "$VOLUME" >/dev/null 2>&1; then
  docker volume rm "$VOLUME" >/dev/null
  log "volume '$VOLUME' removed"
else
  log "volume '$VOLUME' not found, skipping"
fi

log "done: containers, network and volume are gone (all data deleted)"
