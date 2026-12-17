#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_DIR"

DOCKERHUB_USER="${DOCKERHUB_USER:-fbu230304007}"
IMAGE="$DOCKERHUB_USER/sis-project-app"
VERSION="${1:-v1.0}"
PLATFORMS="${PLATFORMS:-linux/amd64,linux/arm64}"
BUILDER="sis-builder"

log() { printf '[push] %s\n' "$*"; }
trap 'echo "[push] ERROR: failed at line $LINENO (are you logged in? run: docker login -u $DOCKERHUB_USER)" >&2' ERR

if docker buildx inspect "$BUILDER" >/dev/null 2>&1; then
  log "builder '$BUILDER' already exists"
else
  docker buildx create --name "$BUILDER" --driver docker-container >/dev/null
  log "builder '$BUILDER' created"
fi

log "building and pushing $IMAGE:$VERSION and $IMAGE:latest for $PLATFORMS"
docker buildx build \
  --builder "$BUILDER" \
  --platform "$PLATFORMS" \
  -t "$IMAGE:$VERSION" \
  -t "$IMAGE:latest" \
  --push \
  .

log "done: https://hub.docker.com/r/$IMAGE"
