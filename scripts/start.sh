#!/usr/bin/env bash
# start.sh - bring up the SIS PostgreSQL container (safe to run repeatedly).
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_DIR"

NETWORK="sis-net"
VOLUME="sis-pgdata"
DB_CONTAINER="sis-db"
DB_IMAGE="postgres:17"

log() { printf '[start] %s\n' "$*"; }
trap 'echo "[start] ERROR: failed at line $LINENO" >&2' ERR

if [[ ! -f .env ]]; then
  echo "[start] ERROR: .env not found. Run: cp .env.example .env" >&2
  exit 1
fi
set -a
# shellcheck source=/dev/null
source .env
set +a
: "${POSTGRES_USER:?POSTGRES_USER is not set in .env}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is not set in .env}"
: "${POSTGRES_DB:?POSTGRES_DB is not set in .env}"

container_exists()  { docker container inspect "$1" >/dev/null 2>&1; }
container_running() { [[ "$(docker container inspect -f '{{.State.Running}}' "$1" 2>/dev/null)" == "true" ]]; }

ensure_network() {
  if docker network inspect "$NETWORK" >/dev/null 2>&1; then
    log "network '$NETWORK' already exists"
  else
    docker network create "$NETWORK" >/dev/null
    log "network '$NETWORK' created"
  fi
}

ensure_volume() {
  if docker volume inspect "$VOLUME" >/dev/null 2>&1; then
    log "volume '$VOLUME' already exists"
  else
    docker volume create "$VOLUME" >/dev/null
    log "volume '$VOLUME' created"
  fi
}

start_db() {
  if container_running "$DB_CONTAINER"; then
    log "container '$DB_CONTAINER' is already running"
  elif container_exists "$DB_CONTAINER"; then
    docker start "$DB_CONTAINER" >/dev/null
    log "container '$DB_CONTAINER' restarted"
  else
    docker run -d \
      --name "$DB_CONTAINER" \
      --network "$NETWORK" \
      -v "$VOLUME:/var/lib/postgresql/data" \
      -v "$PROJECT_DIR/db/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
      --env-file .env \
      "$DB_IMAGE" >/dev/null
    log "container '$DB_CONTAINER' created"
  fi
}

wait_for_db() {
  local tries=30 i
  for ((i = 1; i <= tries; i++)); do
    if docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
      log "database is ready"
      return 0
    fi
    log "waiting for database ($i/$tries)..."
    sleep 2
  done
  echo "[start] ERROR: database did not become ready in time" >&2
  return 1
}

ensure_network
ensure_volume
start_db
wait_for_db
log "done: '$POSTGRES_DB' is ready on network '$NETWORK'"
