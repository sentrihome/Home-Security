# Security policy

Private repository — no public support channel.

Report security issues to the repository owner directly (not via public issues).

## Known deferred security items

These are tracked, deliberate deferrals — see CHANGELOG.md "Known issues":

- The Pi hub API (`src/pi/pi_hub/app.py`, port 4000) has **no authentication**.
  It is only safe on a trusted LAN / Tailscale. Do not expose port 4000.
- `src/centralconsole/ap` contains hardcoded AP credentials.
- Google OAuth web client values are embedded in the mobile bundle
  (`EXPO_PUBLIC_*`); treat them as low-sensitivity but not secret.

Never commit: `.env`, `credentials.json`, `google-oauth.json`, `token.json`,
FCM service-account JSON, detection model weights.
