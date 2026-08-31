# Handoff

The repository is buildable with GCC/Clang and has no third-party runtime dependency. Start with the regular unit/integration suite, then inspect the dedicated stress case separately. The trace corpus is deliberately large enough to exercise replay tools without requiring network access.

The server's public frame format and WAL record representation should be treated as compatibility surfaces unless an investigation proves they are part of the defect.
