# Contributing

Private project — contributions happen on branches, reviewed before merge.

## Branches

`<type>-<firstname>-<task>` — types: `esp`, `pi`, `mob`, `web`, `repo`
(see [AGENTS.md](AGENTS.md) for the full table).

## Before you commit

1. Run the tests for whatever you touched:
   - Pi: `make pi-test`
   - Firmware: `make firmware-station` / `make firmware-ap`
   - Website: `make website-build`
2. Add a line to [CHANGELOG.md](CHANGELOG.md) under `[Unreleased]` if the change
   is user-visible or structural (Keep a Changelog format).
3. Keep docs in sync: `docs/ARCHITECTURE.md` is the spec, `AGENTS.md` is the
   assistant-facing map. If you move a directory, update both plus the Makefile.

## Layout rules

- New subsystem → `src/<name>/`, self-contained (its own config, its own deps).
- New automation → `scripts/` (repo-wide) or `infrastructure/` (Pi/deploy).
- Nothing that can be regenerated (build output, caches, model weights, dumps)
  gets committed.
