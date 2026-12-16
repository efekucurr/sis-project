#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_DIR"

DOCKERHUB_USER="${DOCKERHUB_USER:-fbu230304007}"
IMAGE="$DOCKERHUB_USER/sis-project-app"
VERSION="${1:-v1.0}"

log() { printf '[push] %s\n' "$*"; }
trap 'echo "[push] ERROR: failed at line $LINENO (are you logged in? run: docker login -u $DOCKERHUB_USER)" >&2' ERR

log "building $IMAGE:$VERSION"
docker build -t "$IMAGE:$VERSION" -t "$IMAGE:latest" .

log "pushing $IMAGE:$VERSION"
docker push "$IMAGE:$VERSION"
log "pushing $IMAGE:latest"
docker push "$IMAGE:latest"

log "done: https://hub.docker.com/r/$IMAGE"
