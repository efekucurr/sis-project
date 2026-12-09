# Database

PostgreSQL 17 runs in its own container (`sis-db`) on a private Docker network (`sis-net`).
Data is stored in a named volume (`sis-pgdata`), so it survives container removal.

- `init.sql` creates the `students` table on the first start only.
- Credentials come from `.env` (copy `.env.example` and edit it). `.env` is never committed.

Manual commands:

    docker network create sis-net
    docker volume create sis-pgdata
    docker run -d --name sis-db --network sis-net \
      -v sis-pgdata:/var/lib/postgresql/data \
      -v "$PWD/db/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
      --env-file .env postgres:17

These commands will be automated by `scripts/start.sh`.
