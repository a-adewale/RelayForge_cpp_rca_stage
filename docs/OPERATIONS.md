# Operations notes

The server exposes periodic counters on stdout in the demo build. For incident reproduction prefer `stress-replay` with a single trace shard before using the full fixture set. The service should be tested in both Debug and RelWithDebInfo builds; sanitizer builds are supported through `RELAYFORGE_ENABLE_SANITIZERS`.
