# RelayForge trace corpus

Each `.rft` file begins with `RFT1` and a little-endian 32-bit record count. Records contain:

- `uint64_t timestamp_ns`
- `uint32_t connection_id`
- `uint16_t topic_len`
- `uint32_t payload_len`
- topic bytes
- payload bytes

The corpus is deterministic and high entropy on purpose: it represents captured-like traffic with mixed payload sizes rather than repetitive padding. Tools should stream the files and bound memory use.
