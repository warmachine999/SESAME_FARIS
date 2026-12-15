# SESAME FARIS V17 — Original Sesame Engine + Faris Dashboard

This integration is separate from the dashboard-only V5–V16 test sketches.

## Included

- Dorian Todd's original Sesame hardware firmware: actual eight-servo PWM, original movement/pose code, SSD1306 OLED face engine, Wi-Fi and captive portal.
- The SESAME_FARIS V16 dashboard interface.
- Manual servo controls connected to the original `/cmd?motor=N&value=...` endpoint.
- All 19 Sesame built-in animation presets connected to the original firmware functions.
- OLED expression selector connected to the original face engine.
- Wi-Fi scan/connect adapted to the original firmware's async endpoints.

Movement Studio custom timelines can be saved to ESP32 flash (NVS), but custom-frame playback on physical servos is not enabled yet. Face Studio free-draw remains a browser-side editor; only the built-in OLED expressions are sent to the physical OLED.

## Arduino IDE

Open `SESAME_FARIS_V17_Integrated.ino`. Keep these four files in the same sketch folder:

- `SESAME_FARIS_V17_Integrated.ino`
- `captive-portal.h`
- `face-bitmaps.h`
- `movement-sequences.h`

Install ESP32 by Espressif, ESP32Servo **3.0.9**, Adafruit SSD1306 and Adafruit GFX. Select **ESP32 Dev Module** for a generic classic ESP32 board.

## Configured reported wiring

OLED: SDA GPIO22, SCL GPIO21, address 0x3C, VCC 3.3V, GND common.

Servos:
- S0/R1 GPIO13
- S1/R2 GPIO14
- S2/L1 GPIO19
- S3/L2 GPIO16
- S4/R4 GPIO26
- S5/R3 GPIO25
- S6/L3 GPIO17
- S7/L4 GPIO18

**Hardware verification is still required:** the map follows the builder's reported wiring, but the exact carrier/module has not been visually identified. GPIO16 and GPIO17 may be reserved on some ESP32 variants with PSRAM.

## Safe first test

Use an external regulated servo supply, not the ESP32 3.3V pin. Connect the servo-supply ground to ESP32 GND. Keep servo power disconnected while wiring or uploading. Support the robot and test individual servos with small movements before running a complete animation.

## Wi-Fi

SSID `SESAME-FARIS`, password `12345678`, dashboard `http://192.168.4.1`.

## License

Original hardware firmware and face/movement assets are derived from Dorian Todd's Sesame Robot project under Apache License 2.0; see `UPSTREAM-LICENSE-APACHE-2.0.txt`. The dashboard is based on the user's SESAME_FARIS V16 prototype.
