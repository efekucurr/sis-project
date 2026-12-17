#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_DIR"

NETWORK="sis-net"
VOLUME="sis-pgdata"
DB_CONTAINER="sis-db"
DB_IMAGE="postgres:17"
APP_CONTAINER="sis-app"
APP_IMAGE="fbu230304007/sis-project-app:latest"

log() { printf '[start] %s\n' "$*"; }
on_error() {
  echo "[start] ERROR: failed at line $1" >&2
  if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1 \
    && [[ "$(docker container inspect -f '{{.State.Running}}' "$APP_CONTAINER" 2>/dev/null)" != "true" ]]; then
    docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
    echo "[start] cleanup: removed the stopped '$APP_CONTAINER' container" >&2
  fi
}
trap 'on_error $LINENO' ERR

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

build_app() {
  log "building image '$APP_IMAGE'"
  docker build -q -t "$APP_IMAGE" "$PROJECT_DIR" >/dev/null
  log "image '$APP_IMAGE' is up to date"
}

start_app() {
  if container_exists "$APP_CONTAINER"; then
    docker rm -f "$APP_CONTAINER" >/dev/null
  fi
  docker run -d \
    --name "$APP_CONTAINER" \
    --network "$NETWORK" \
    --env-file .env \
    -e DB_HOST="$DB_CONTAINER" \
    "$APP_IMAGE" >/dev/null
  log "container '$APP_CONTAINER' started"
}

ensure_network
ensure_volume
start_db
wait_for_db
build_app
start_app
log "done: use ./sis add|list|update|delete (see ./sis help)"
