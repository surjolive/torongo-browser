FROM rust:1.82 AS builder
WORKDIR /app
COPY Cargo.toml Cargo.lock ./
COPY services/api/Cargo.toml services/api/Cargo.toml
COPY services/api/src services/api/src
RUN cargo build --release -p torongo-api

FROM debian:bookworm-slim
WORKDIR /app
COPY --from=builder /app/target/release/torongo-api /usr/local/bin/torongo-api
COPY search/index.jsonl /app/search/index.jsonl
ENV TORONGO_INDEX_PATH=/app/search/index.jsonl
EXPOSE 8080
CMD ["torongo-api"]
