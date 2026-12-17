# SIS Project - Student Information System

[![CI](https://github.com/efekucurr/sis-project/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/efekucurr/sis-project/actions/workflows/ci.yml)

A command-line Student Information System written in **C++**, backed by a **PostgreSQL** database. The database and the application run in separate **Docker** containers on a private network and are managed with Bash scripts (no Docker Compose).

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- Input validation with clear error messages
- Every change runs in a transaction (commit or rollback)
- Operations and errors are logged to a file
- Unit and integration tests, run by GitHub Actions on every push

## Architecture

```
 sis-app (C++ / libpqxx)  --- private network "sis-net" --->  sis-db (postgres:17)
                                                                  |
                                                         named volume "sis-pgdata"
```

## Quick start

```bash
git clone https://github.com/efekucurr/sis-project.git
cd sis-project
cp .env.example .env
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./scripts/stop.sh
```

See [INSTALL.md](INSTALL.md) for the full installation guide and [MANUAL.md](MANUAL.md) for all commands.

## Project layout

| Path | Content |
| --- | --- |
| `src/`, `include/` | C++ source code |
| `tests/` | Unit and integration tests |
| `db/init.sql` | Database schema |
| `scripts/` | start.sh, stop.sh, reset.sh, status.sh, push.sh, test.sh |
| `Dockerfile` | Application image |
| `.github/workflows/ci.yml` | CI pipeline |

## Docker Hub

Public image: https://hub.docker.com/r/fbu230304007/sis-project-app

```bash
docker pull fbu230304007/sis-project-app:v1.0
```

## Tests

```bash
./scripts/test.sh
```

## Author

Efe Kucur - 230304007
