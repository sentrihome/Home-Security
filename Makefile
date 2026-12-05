.PHONY: pi-test firmware-station firmware-ap flasher-dev mobile-start website-build

pi-test:
	cd src/pi && python3 -m unittest discover -s tests -v

firmware-station:
	cd src/centralconsole/station && idf.py build

firmware-ap:
	cd src/centralconsole/ap && idf.py build

flasher-dev:
	cd src/flasher && npm run dev

mobile-start:
	cd src/mobile && npm start

website-build:
	cd src/website && npm ci && npm run build
