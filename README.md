# SESAME FARIS

A personal Sesame robot firmware and dashboard project.

> **Current milestone: V3 dashboard-only prototype.** Servo outputs are deliberately disabled so the dashboard can be tested on an ESP32 Dev Module before attaching robot servos.

## Current firmware

- [V3 dashboard firmware](firmware/SESAME_FARIS_V3_Dashboard.ino)

### V3 dashboard features

- ESP32 Wi-Fi access point: `SESAME-FARIS`
- Default test password: `12345678`
- Dashboard: `http://192.168.4.1`
- Sesame reference diagram embedded in flash and served separately
- Eight logical channels: S0–S7, labelled R1, R2, L1, L2, R4, R3, L3, L4
- Simulated independent joint selection and 0° / 90° / 180° positions
- Movement frame editor, timing, preview, reorder, load, delete, import and export
- GPIO planning and expansion list
- Separate 128×64 monochrome face pixel editor
- Dark/light theme preference
- ESP32 heartbeat endpoint for online/offline status

## Safety and limitations

- **Keep physical servos disconnected during this stage.** This firmware does not generate servo PWM.
- GPIO numbers shown in the UI are planning defaults, not a verified pinout for the user's board or robot harness.
- Calibration buttons record simulated reference points only; they do not calibrate physical servos.
- Face media selection currently previews files in the browser. Arbitrary MP4/GIF/MP3 conversion, persistent ESP32 media storage and OLED playback are not implemented.
- The pixel editor exports JSON frames; it is not yet the Milo firmware's native animation-storage pipeline.
- OTA, persistent media library, OLED playback, addressable LED output, speaker/microphone drivers and real servo motion remain future work.
- This sketch has not yet been verified by a complete Arduino compile or hardware test.

## Staged development plan

1. Dashboard-only validation on an ESP32 Dev Module, with no servos attached.
2. Integrate the validated dashboard into the complete robot firmware and test without physical servos.
3. Adapt to the exact ESP32-WROOM-32U / ESP32-D0WDQ6 board variant and verified wiring before enabling outputs.

## Servo channel labels

| Channel | Joint |
|---|---|
| S0 | R1 |
| S1 | R2 |
| S2 | L1 |
| S3 | L2 |
| S4 | R4 |
| S5 | R3 |
| S6 | L3 |
| S7 | L4 |

## Planned work

- Non-blocking paired servo target scheduler (target defaults: pair size 2, 20 ms interval)
- Real per-joint calibration, safe limits and startup behaviour
- Separate Face Studio based on the Milo_faris project, converting media into 128×64 OLED frames
- Persistent media storage that survives firmware updates
- OTA updates with validation and recovery
- Addressable RGB LED configuration and effects
- Speaker, microphone and sensor expansion support
- Verified free-GPIO report for the exact board
- Robot-specific visuals and complete project documentation

## Related projects

- Original Sesame robot: https://github.com/dorianborian/sesame-robot
- Sesame Studio: https://github.com/dorianborian/sesame-studio
- Milo face / desk-pet project: https://github.com/warmachine999/Milo_faris

These are references, not source files copied into this repository.
