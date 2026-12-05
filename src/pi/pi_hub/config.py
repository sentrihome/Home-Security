"""Shared paths and constants for the Pi hub."""

from __future__ import annotations

import json
import os
from pathlib import Path

# Listen address — same port as SoftAP setup API; only one mode binds at a time.
HOST = "0.0.0.0"
PORT = 4000

STATIC_IP = "192.168.0.236"

# On-device paths (match SoftAP / install scripts)
HOME = Path("/home/koushik")
DATA_DIR = HOME / "homesecurity"
HLS_DIR = DATA_DIR / "hls"
CLIP_CACHE_DIR = DATA_DIR / "clips"
DRIVE_TOKEN_PATH = DATA_DIR / "drive_token.json.enc"
DRIVE_KEY_PATH = DATA_DIR / ".drive_key"
DRIVE_FOLDER_NAME = "SentriHome"
DRIVE_OAUTH_CLIENT_PATH = DATA_DIR / "drive_oauth_client.json"
WIFI_CREDENTIALS_FILE = HOME / "wifi-credentials.json"

# Logging
LOG_DIR = DATA_DIR / "logs"

# Camera fan-out (MediaMTX, shared with detect + clips)
MEDIAMTX_RTSP_URL = "rtsp://127.0.0.1:8554/cam"

# FCM (Android push)
FCM_TOKEN_PATH = DATA_DIR / "fcm_token.json"
FCM_SERVICE_ACCOUNT_PATH = Path(
    os.environ.get(
        "FCM_SERVICE_ACCOUNT",
        str(DATA_DIR / "firebase-service-account.json"),
    )
)


def fcm_project_id() -> str:
    """Prefer env FCM_PROJECT_ID; else read project_id from the service-account JSON."""
    env_id = os.environ.get("FCM_PROJECT_ID", "").strip()
    if env_id:
        return env_id
    try:
        data = json.loads(FCM_SERVICE_ACCOUNT_PATH.read_text())
        return str(data.get("project_id") or "").strip()
    except (OSError, json.JSONDecodeError, TypeError):
        return ""


# Camera / ffmpeg (fill in on the Pi)
VIDEO_DEVICE = "/dev/video0"
FFMPEG_BIN = "ffmpeg"

# Object detection (MobileNet-SSD via OpenCV DNN)
# Classes follow the model's source repo (djmv/MobilNet_SSD_opencv):
# PASCAL VOC 21 labels, index == class_id.
DETECT_CLASSES = [
    "background", "aeroplane", "bicycle", "bird", "boat", "bottle", "bus",
    "car", "cat", "chair", "cow", "diningtable", "dog", "horse", "motorbike",
    "person", "pottedplant", "sheep", "sofa", "train", "tvmonitor",
]
DETECT_TARGET_LABELS = ["person"]
DETECT_MIN_CONFIDENCE = 0.6
DETECT_PROTOTXT = DATA_DIR / "models/MobileNetSSD_deploy.prototxt"
DETECT_MODEL = DATA_DIR / "models/MobileNetSSD_deploy.caffemodel"
DETECT_INPUT_SIZE = 300
DETECT_INTERVAL_SEC = 0.5
DETECT_COOLDOWN_SEC = 30
DETECT_MAX_READ_FAILURES = 5
DETECT_RECONNECT_BACKOFF_SEC = 2
DETECT_RECONNECT_BACKOFF_MAX_SEC = 30

# Clips
CLIP_DURATION_SEC = 10

# HLS playlist the app plays over LAN / Tailscale
HLS_PLAYLIST_NAME = "index.m3u8"
