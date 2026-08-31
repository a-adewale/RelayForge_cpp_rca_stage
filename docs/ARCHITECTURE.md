# Architecture

The request path is deliberately split into ownership domains:

1. **Ingress** owns socket/frame bytes only while assembling a frame.
2. **Protocol** parses a frame into a lightweight `EventEnvelope`.
3. **Runtime** transfers envelopes across a bounded queue to workers.
4. **Routing** chooses a logical destination without mutating payload bytes.
5. **Storage** materializes the accepted event into a stable WAL record.

The ingress path uses reusable fixed-capacity blocks. The design intent is to avoid a second payload copy between frame assembly and worker execution. Any object that refers to pooled storage therefore has to obey the lifetime contract of that storage.

The codebase has both synchronous and asynchronous ingestion because synchronous mode is useful for deterministic maintenance tools while the server uses async mode.
