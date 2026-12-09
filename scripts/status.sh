#!/usr/bin/env bash
# status.sh - show the state of the SIS containers, network, volume and database.
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$(dirname "$SCRIPT_DIR")"

NETWORK="sis-net"
VOLUME="sis-pgdata"
DB_CONTAINER="sis-db"
APP_CONTAINER="sis-app"

trap 'echo "[status] ERROR: failed at line $LINENO" >&2' ERR

POSTGRES_USER="sis_user"
POSTGRES_DB="sis_db"
if [[ -f .env ]]; then
  set -a
  # shellcheck source=/dev/null
  source .env
  set +a
fi

container_state() {
  if ! docker container inspect "$1" >/dev/null 2>&1; then
    echo "missing"
  elif [[ "$(docker container inspect -f '{{.State.Running}}' "$1")" == "true" ]]; then
    echo "running"
  else
    echo "stopped"
  fi
}

resource_state() {
  if docker "$1" inspect "$2" >/dev/null 2>&1; then echo "present"; else echo "missing"; fi
}

db_state="$(container_state "$DB_CONTAINER")"

printf '%-12s %s\n' "network:"   "$NETWORK ($(resource_state network "$NETWORK"))"
printf '%-12s %s\n' "volume:"    "$VOLUME ($(resource_state volume "$VOLUME"))"
printf '%-12s %s\n' "database:"  "$DB_CONTAINER ($db_state)"
printf '%-12s %s\n' "app:"       "$APP_CONTAINER ($(container_state "$APP_CONTAINER"))"

if [[ "$db_state" == "running" ]]; then
  if docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
    count="$(docker exec "$DB_CONTAINER" psql -U "$POSTGRES_USER" -d "$POSTGRES_DB" -tAc 'SELECT COUNT(*) FROM students;' 2>/dev/null || echo '?')"
    printf '%-12s %s\n' "db ready:" "yes (students: $count)"
  else
    printf '%-12s %s\n' "db ready:" "no (still starting?)"
  fi
fi
