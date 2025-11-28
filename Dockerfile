FROM debian:bookworm-slim

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        build-essential \
        pkg-config \
        libncurses-dev \
        check \
        libsubunit-dev \
        git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY src/ ./src/
COPY tests/ ./tests/
COPY Makefile .

RUN make all

RUN make test

CMD ["./build/file_manager"]
