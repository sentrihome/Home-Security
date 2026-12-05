# AGENTS.md — guidance for AI coding assistants working in this repo

Home-security system: ESP32-S3 central console + sensors, Raspberry Pi hub (camera,
motion/detection, clips), Expo mobile app, browser flasher, marketing website.
Read [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) (§1–§23) before cross-component
decisions; [docs/TODO.md](docs/TODO.md) orders implementation phases.

## Repository layout

```
src/
├── centralconsole/
│   ├── station/     ESP32-S3 console firmware (main target)
│   └── ap/          ESP32 AP-mode provisioning variant ("esp2", HTTP→UART)
├── flasher/         Next.js browser-based ESP flashing web app
├── pi/              Raspberry Pi hub (pi_hub package + SoftAP setup API)
├── mobile/          Expo (React Native) app
└── website/         Vite marketing site
docs/                Architecture spec, TODO, setup, SoftAP/WebRTC guides
scripts/             Repo-wide automation (model fetch, CI pull-deploy, webrtc-lab)
infrastructure/      Pi bootstrap/deploy scripts, systemd units, mediamtx config
assets/              3D models, prints, circuit exports
tests/               Empty skeleton — real tests come with future CI (Pi tests
                     currently live in src/pi/tests/)
```

Note: Pi auto-deploy CI was deprecated 2026-12-05 and will be redesigned.
Maintained workflows: website Pages deploy (`website-pages.yml`) and build-only
firmware CI (`firmware-build.yml`, runs on every push). Do not add other
workflows without asking.

## Branch naming

Format: `<type>-<firstname>-<task>`

| Type | Scope |
|------|-------|
| `esp` | ESP32 firmware (src/centralconsole/*) |
| `pi` / `raspberry-pi` | Raspberry Pi work |
| `mob` | Mobile app |
| `web` | Website + flasher |
| `repo` | Cross-cutting / infrastructure |

## 1. Station console firmware (`src/centralconsole/station/`)

ESP-IDF v5.5.2 + Arduino-ESP32 v3.3.6. Minimal build. 8MB flash. Target esp32s3.

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/tty.usbmodem101 flash monitor
```

Files in `main/`: `main.cpp` (entry), `core.*` (log helper), `display.*` (TFT UI
state machine), `uielements.c` (1.9 MB RGB565 sprite blob — regenerate from the
mockup app in `plan/` + `UI Mockups/`, never hand-edit), `connectivity*` (WiFi
station), `app_uart.*` (UART1 RX), `jsonhandler.*`, `mdns.*` (WIP), `pair.*`,
`storage.*`, `keypad.*`, `httpendpoints.*`.

Wiring: TFT+touch share SPI (GPIO11/12/13); TFT CS=10, touch CS=8, DC=9, RST=14,
BL=15, touch PEN IRQ=7. UART1: TX=17, RX=18, RTS=4, CTS=5.

Known issues (deferred — do not fix as drive-by):
- **Parity bug**: `app_uart.cpp` sets `UART_PARITY_ODD`; protocol expects `UART_PARITY_DISABLE`.
- No UART TX path; no UART event queue (synchronous poll only).
- SETTINGS page defined in enum but unimplemented.

## 2. AP variant firmware (`src/centralconsole/ap/`)

Near-copy of station's `main/` (uart, connectivity, jsonhandler, httpendpoints) that
diverged. ESP32-as-AP, HTTP `/pair` → UART passthrough. **Hardcoded creds
`espwifi`/`23012003` in main.cpp + README — flagged, do not propagate.** Dedup with
station is a planned follow-up; when touching protocol code in one, check the other.

## 3. Raspberry Pi (`src/pi/` + `infrastructure/`)

Flask hub on :4000 (`src/pi/pi_hub/`: app, portal, live, clips, detect, drive, fcm,
events, camera, config). SoftAP provisioning API: `src/pi/pi-setup-api.py`.
Bootstrap/deploy scripts + systemd units + mediamtx config: `infrastructure/`.

```bash
# tests (run from src/pi/)
python3 -m unittest discover -s tests -v
# deploy from a LAN machine
cd infrastructure && ./deploy-to-pi.sh
# on the Pi, after git pull
bash scripts/ci-pull-deploy.sh
```

Object detection: `pi_hub/detect.py` (MobileNet-SSD via OpenCV DNN) against the
MediaMTX RTSP feed — never `/dev/video0` (camera.py owns that). Weights fetched by
`scripts/fetch-detection-model.sh` (sha256-verified), never committed.

Pi runtime paths are `/home/koushik/...` (hardcoded in `pi_hub/config.py` — known
limit, deferred). Static IP `192.168.0.236` after provisioning; first-boot SoftAP
`HomeSecurity-Setup` at `10.42.0.1`.

**Security follow-ups (deferred, do not "fix" silently):** Pi HTTP API has no
authentication; `/auth/drive` accepts refresh tokens from the LAN.

## 4. Mobile app (`src/mobile/`)

Expo SDK 57 + Expo Router + TypeScript + SecureStore. Read `src/mobile/AGENTS.md`
(Expo version-specific docs) before writing app code.

```bash
cd src/mobile && npm start        # dev server
npm run ios / npm run android    # dev builds (Google Sign-In needs run:android)
```

Routes: `(tabs)/index` live stream · `(tabs)/clips` · `(tabs)/setup` (SoftAP
provisioning) · `(tabs)/settings` · `/login`. Key modules in `lib/`: `api.ts`
(cloudApi :3001 legacy + piApi :4000), `config.ts`, `storage.ts`, `esp.ts`,
`pairing.ts`, `googleAuth.ts`/`googleClient.ts` (Drive OAuth handoff), `webrtc.ts`,
`notifications.ts`, `driveClips.ts`. Env overrides in `src/mobile/.env`
(see `.env.example`).

## 5. Flasher web app (`src/flasher/`)

Next.js 16 + shadcn/ui + esptool-js. `cd src/flasher && npm install && npm run dev`.
Firmware artifacts via `scripts/` + `data/firmware-manifest.json`.

## 6. Website (`src/website/`)

Vite + Three.js marketing site (SentriHome). `cd src/website && npm ci && npm run build`.
No auto-deploy (Pages workflow removed 2026-12-05).

## Architecture overview (docs/ARCHITECTURE.md)

```
Sensor Network → Central Console → Pi → Mobile/Drive/FCM
(WROOM AP)      (S3 + WROOM)      (Raspberry Pi)
```

Design decisions D1–D20 live in docs/ARCHITECTURE.md §3. Biggest open item: §16 —
Pi↔S3 link transport (mdns WIP in station firmware). UART framing:
`SYNC(2B) | CMD(1B) | LEN(2B) | PAYLOAD | CRC(1-2B)`. Arm/disarm: Pi is state
authority; S3 validates PIN locally in NVS.

## Implementation order

Follow [docs/TODO.md](docs/TODO.md). Current priority: Phase 0 (Pi↔S3 transport
decision) → Phase 1 (UART framing/provisioning) → Phase 2 (sensor pairing) → …
