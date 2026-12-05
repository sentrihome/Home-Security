# SentriHome — Home Security

A home security system built from ESP32-S3 consoles and sensors, a Raspberry Pi hub
(camera, motion detection, clip upload), and a mobile app. This repo holds all five
subsystems plus their automation and docs.

Private repository — all rights reserved.

## Layout

```
├── src/
│   ├── centralconsole/
│   │   ├── station/     ESP32-S3 console firmware (main target)
│   │   └── ap/          ESP32 AP-mode provisioning variant
│   ├── flasher/         Next.js browser ESP flasher
│   ├── pi/              Raspberry Pi hub (Flask, detection, clips, Drive, FCM)
│   ├── mobile/          Expo React Native app
│   └── website/         Vite marketing site
├── docs/                Architecture spec, TODO, setup & feature guides
├── scripts/             Repo-wide automation
├── infrastructure/      Pi bootstrap/deploy, systemd units, mediamtx
├── assets/              3D models, prints, circuit exports
├── tests/               Test skeleton (grows with future CI)
└── AGENTS.md            Guidance for AI coding assistants
```

## Quickstart

| Task | Command |
|---|---|
| Build station firmware | `make firmware-station` (or `cd src/centralconsole/station && idf.py build`) |
| Build AP firmware | `make firmware-ap` |
| Run Pi tests | `make pi-test` (or `cd src/pi && python3 -m unittest discover -s tests -v`) |
| Deploy to Pi | `cd infrastructure && ./deploy-to-pi.sh` |
| Mobile dev | `cd src/mobile && npm start` |
| Flasher dev | `make flasher-dev` |
| Website build | `make website-build` |

ESP32 flashing from a browser: `src/flasher/`. Pi first-boot provisioning and
SoftAP details: [docs/PI-SOFTAP-README.md](docs/PI-SOFTAP-README.md).

## Docs

| Doc | Contents |
|---|---|
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Full system spec (§1–§23), design decisions D1–D20 |
| [docs/DOCUMENTATION.md](docs/DOCUMENTATION.md) | Implementation guides (phone Drive OAuth handoff etc.) |
| [docs/TODO.md](docs/TODO.md) | Phased implementation order |
| [docs/SETUP.md](docs/SETUP.md) | Backend setup instructions |
| [docs/PI-SOFTAP-README.md](docs/PI-SOFTAP-README.md) | Pi SoftAP provisioning + deploy runbook |
| [CHANGELOG.md](CHANGELOG.md) | Notable changes |
