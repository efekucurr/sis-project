# Installation

This guide sets up the Student Information System on Ubuntu (a virtual machine is fine).

## Requirements

- Ubuntu 22.04 or newer (tested on an Ubuntu 26.04 arm64 VM; the app image is based on Ubuntu 24.04)
- Docker Engine (`sudo apt install -y docker.io`)
- Git
- Your user must be in the `docker` group: `sudo usermod -aG docker $USER`, then log out and in again

Optional, for development: `shellcheck` (`sudo apt install -y shellcheck`).

## Steps

1. Clone the repository:

   ```bash
   git clone https://github.com/efekucurr/sis-project.git
   cd sis-project
   ```

2. Create the environment file and set your own password:

   ```bash
   cp .env.example .env
   nano .env
   ```

   `.env` holds `POSTGRES_USER`, `POSTGRES_PASSWORD` and `POSTGRES_DB`. It is never committed to Git.

3. Start everything:

   ```bash
   ./scripts/start.sh
   ```

   The script creates the Docker network `sis-net` and the volume `sis-pgdata`, starts the PostgreSQL container `sis-db`, waits until the database is ready (`pg_isready`), builds the application image and starts the application container `sis-app`. It is safe to run more than once.

4. Check the result:

   ```bash
   ./scripts/status.sh
   ./sis list
   ```

5. Run the tests inside the application container:

   ```bash
   ./scripts/test.sh
   ```

## Using the published image

The application image is public on Docker Hub: https://hub.docker.com/r/fbu230304007/sis-project-app

```bash
docker pull fbu230304007/sis-project-app:v1.0
```

## Stopping and cleaning up

| Command | Effect |
| --- | --- |
| `./scripts/stop.sh` | Removes the containers and the network. The data volume is kept. |
| `./scripts/reset.sh` | Removes the containers, the network and the volume. All data is deleted. |
| `./scripts/push.sh [tag]` | Builds the image and pushes it to Docker Hub (run `docker login` first). |

## Troubleshooting

- `permission denied` from Docker: add your user to the `docker` group and log in again.
- `.env not found`: run `cp .env.example .env`.
- Database not ready: `docker logs sis-db` shows the PostgreSQL log.
- Application log: `docker exec sis-app cat /app/logs/sis.log`.
