ARG BASE_IMAGE=ubuntu:24.04
FROM ${BASE_IMAGE}

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential cmake pkg-config libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY tests ./tests

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build -j"$(nproc)" \
    && cmake --install build --prefix /usr/local

RUN useradd --create-home appuser \
    && mkdir -p /app/logs \
    && chown -R appuser /app/logs /app/build
ENV LOG_FILE=/app/logs/sis.log
USER appuser

CMD ["sleep", "infinity"]
