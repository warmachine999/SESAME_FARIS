# Project status — 2026-12-13

## Current milestone: V3 dashboard-only prototype

The V3 sketch is committed at `firmware/SESAME_FARIS_V3_Dashboard.ino`.

### Prototype features

- Local ESP32 access point and web server
- Embedded Sesame diagram delivered through a separate endpoint
- Eight logical servo selectors and simulated three-position angle control
- Movement frame editor and browser playback
- GPIO assignment planner
- Separate 128×64 face pixel canvas and JSON frame import/export
- Dark/light theme and heartbeat display

### Not implemented or not verified

- Physical servo PWM, physical calibration and real robot movement
- Persistent upload/storage of arbitrary media files
- GIF/MP4 conversion into OLED animation frames
- Hardware OLED rendering and brightness control
- OTA firmware update
- Addressable RGB LED output and effects
- Speaker, microphone and sensor drivers
- Exact GPIO validation for the user's board and wiring
- Arduino compilation and on-device validation

### Next engineering steps

1. Compile V3 with the intended Arduino-ESP32 core and record any errors.
2. Test AP connection, image delivery, navigation, heartbeat and frame editor on an ESP32 Dev Module.
3. Fix compile/runtime issues before adding peripherals.
4. Implement LittleFS-based media storage and upload limits; keep media separate from firmware so it survives OTA.
5. Integrate the Milo_faris OLED media pipeline as a separate Face Studio workflow.
6. Implement OTA with image validation and a recovery path.
7. Verify the final board pinout and power system before enabling servo outputs.
8. Add the non-blocking paired servo scheduler only after the dashboard and pin mapping are validated.

## Important

The displayed GPIO plan is not an approved wiring map. Do not connect servos based only on the suggested numbers. Verify the exact ESP32 board and robot harness first.
