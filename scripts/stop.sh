#!/usr/bin/env bash
# stop.sh - stop and remove the SIS containers and the private network.
# The named volume is kept, so the database data survives.
set -Eeuo pipefail

NETWORK="sis-net"
VOLUME="sis-pgdata"
CONTAINERS=("sis-app" "sis-db")

log() { printf '[stop] %s\n' "$*"; }
trap 'echo "[stop] ERROR: failed at line $LINENO" >&2' ERR

for c in "${CONTAINERS[@]}"; do
  if docker container inspect "$c" >/dev/null 2>&1; then
    docker rm -f "$c" >/dev/null
    log "container '$c' removed"
  else
    log "container '$c' not found, skipping"
  fi
done

if docker network inspect "$NETWORK" >/dev/null 2>&1; then
  docker network rm "$NETWORK" >/dev/null
  log "network '$NETWORK' removed"
else
  log "network '$NETWORK' not found, skipping"
fi

log "done (volume '$VOLUME' kept, data is safe)"
