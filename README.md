# RelayForge

RelayForge is a C++20 event-ingestion service used as a compact systems playground for a production-style gateway. It accepts framed events, decodes them from pooled ingress buffers, routes them by topic, applies bounded deduplication, and appends accepted events to a WAL-like sink. The repository intentionally keeps external dependencies out of the core so concurrency and lifetime behavior can be tested deterministically.

## Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
ctest --test-dir build --output-on-failure
```

The small unit/integration suite should be run before changing the service. The `tests/fixtures/traces` corpus contains deterministic binary traces for stress and replay tooling; do not load the whole corpus into memory at once.

## Runtime shape

`Gateway::ingest_async` receives a wire frame, borrows storage from `BufferPool`, decodes an `EventEnvelope`, and queues that envelope for worker-side routing and WAL append. `Gateway::ingest_sync` follows the same decoder but handles the event before the ingress call returns. The service is intentionally built around bounded queues and pooled buffers because the production target is high sustained throughput with predictable allocation behavior.

Public event framing and the WAL text format are compatibility surfaces for this stage.
