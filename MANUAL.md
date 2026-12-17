# User Manual

All commands are run from the project folder after `./scripts/start.sh` has finished.

## Commands

### Add a student

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

All five options are required.

### List students

```bash
./sis list
```

Prints all students ordered by ID.

### Update a student

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```

`--id` is required. Give at least one of `--name`, `--surname`, `--dept`, `--email`. Fields that are not given stay unchanged.

### Delete a student

```bash
./sis delete --id 1001
```

### Help

```bash
./sis help
```

## Input rules

| Field | Rule |
| --- | --- |
| id | positive whole number, at most 9 digits, unique |
| name, surname | letters, spaces, hyphens and apostrophes only, at most 50 characters |
| dept | not empty, at most 100 characters |
| email | must look like `name@domain.tld`, at most 100 characters, unique |

## Messages and exit codes

On success the program prints a confirmation and exits with 0. On a problem it prints `Error: <reason>` and exits with 1. Examples:

- `Error: a student with id 1001 already exists`
- `Error: this email address is already used by another student`
- `Error: email is not a valid address (expected name@domain.tld)`
- `Error: no student with id 7777`

Every database change runs inside a transaction. If anything fails, the transaction is rolled back and nothing is saved.

## Log file

Operations and errors are written to `/app/logs/sis.log` inside the `sis-app` container:

```bash
docker exec sis-app cat /app/logs/sis.log
```

## Management scripts

| Script | Purpose |
| --- | --- |
| `./scripts/start.sh` | Create network and volume, start the database, build and start the application |
| `./scripts/status.sh` | Show the state of the network, volume, containers and database |
| `./scripts/test.sh` | Run the unit and integration tests |
| `./scripts/stop.sh` | Remove containers and network, keep the data |
| `./scripts/reset.sh` | Remove containers, network and data volume |
| `./scripts/push.sh` | Push the image to Docker Hub |
