# Changelog

All notable changes to this project will be documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Changed
- **Repository restructured to a standardized layout (2026-12-05).** Subsystems now
  live under `src/` (`centralconsole/{station,ap}`, `flasher`, `pi`, `mobile`,
  `website`); documentation moved to `docs/` (old root README spec →
  `docs/ARCHITECTURE.md`); repo-wide automation to `scripts/`; Pi bootstrap/deploy
  scripts, systemd units and mediamtx config to `infrastructure/`; design assets
  (3D models, prints, circuit exports) to `assets/`; empty `tests/` skeleton added.
- **Deprecated the Pi auto-deploy and broken `web.yml` workflows** (`pi-deploy.yml`,
  `web.yml`); Pi CI will be redesigned later — until then the Pi deploys manually
  (`infrastructure/deploy-to-pi.sh`) or via `scripts/ci-pull-deploy.sh` on the Pi.
  The website Pages workflow (`website-pages.yml`) is restored and repathed to
  `src/website/`, and a build-only firmware CI (`firmware-build.yml`) runs
  `idf.py build` for both console projects on every push — no artifacts, no
  release, green/red only.
- **Untracked from git** (kept on disk): `archive/` (legacy code, 482 MB), clangd
  `.cache/` indices, `pytest_hello_world.py` templates, empty `.gitmodules`.
- Root `CLAUDE.md` renamed to `AGENTS.md` and rewritten for the new layout.
- Root `.gitignore` re-anchored to the new paths; dead entries removed.

### Known issues carried over (deferred to follow-up work)
- ~~Pi tests fail on config drift~~ → FIXED: `pi_hub/config.py` was missing 14
  constants the production code and tests reference (`DRIVE_KEY_PATH`,
  `DRIVE_FOLDER_NAME`, `DETECT_*`, `CLIP_DURATION_SEC`, `LOG_DIR`,
  `MEDIAMTX_RTSP_URL`, `DRIVE_OAUTH_CLIENT_PATH`). Added with values matching
  the model source repo (PASCAL VOC 21 classes) and docs; 35/35 tests pass.
  Note: this also means a fresh hub install would have crashed on first
  Drive/detect call — the Pi's deployed copy may carry the same bug.

- Pi HTTP API (`src/pi/pi_hub`) has no authentication — LAN-only by assumption.
- UART parity mismatch in station firmware (`UART_PARITY_ODD` vs protocol `DISABLE`).
- Hardcoded AP credentials in `src/centralconsole/ap` (`espwifi` / `23012003`).
- `centralconsole/ap` duplicates and diverges from `centralconsole/station` firmware.
