# XIAO ESP32-C3 BLE IP Window Demo

BLE GATT server for **Seeed Studio XIAO ESP32-C3** using **PlatformIO** and **Arduino**.
It advertises an IP address for **25 seconds** so a phone (e.g., *nRF Connect*) can read it over BLE, then stops advertising cleanly.

## Setup

- **Board:** `seeed_xiao_esp32c3` (`platform = espressif32`, `framework = arduino`)
- **Serial:** USB CDC at `115200` baud (`-DARDUINO_USB_MODE=1 -DARDUINO_USB_CDC_ON_BOOT=1`)
- **Device Name:** `XIAO-C3-IP`
- **Service UUID:** `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
- **Characteristic UUID:** `beb5483e-36e1-4688-b7f5-ea07361b26a8` (Read)
- **Window:** `25000 ms` (stopped via `gAdvertising->stop()` to avoid heap corruption)

## Usage

1. Build and upload with PlatformIO (`115200` serial monitor).
2. Scan in *nRF Connect*, connect to `XIAO-C3-IP`, and read `beb5483e...` within 25 seconds.
3. Replace the demo IP string with `WiFi.localIP().toString().c_str()` when integrating with Wi-Fi.
