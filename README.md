# SIS Project - Student Information System

A command-line Student Information System written in **C++**, backed by a **PostgreSQL** database. Both the database and the application run in separate **Docker** containers, orchestrated with Bash scripts (no Docker Compose).

## Features

- Add a student (ID, name, surname, department, email)
- List students
- Update a student
- Delete a student
- Input validation, transactions, error handling and logging

## Tech Stack

- C++ with libpqxx
- PostgreSQL (official Docker image)
- Docker (private network, named volume)
- Bash scripts: start.sh, stop.sh, reset.sh, status.sh, push.sh
- GitHub Actions for CI

## Docker Hub

Image: `fbu230304007/sis-project-app` (link will be added after the first push)

## Project Status

Work in progress. See the Issues and the project board for the current tasks.

## Author

Efe Kucur - 230304007
