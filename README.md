# SESAME FARIS

A personal Sesame robot firmware and dashboard project.

## Latest dashboard prototype: V4

- [V4 dashboard firmware](firmware/SESAME_FARIS_V4_Dashboard.ino)
- [Previous V3 dashboard firmware](firmware/SESAME_FARIS_V3_Dashboard.ino)

### V4 changes

- Continuous integer-degree servo sliders from 0° to 180°; no snapping.
- Robot Studio preloaded movement library based on Sesame Studio's built-in sequences: Rest, Stand, Wave, Dance, Swim, Point, Bow, Shake and Crab.
- Load a preloaded sequence into Movement Studio and edit it.
- Eight independent servo sliders inside Movement Studio.
- Per-frame delay, face-expression selection and accent/LED-preview color.
- Movement frame timeline with frame editing, preview, import and export.
- Matcha-green visual theme.
- Servo calibration reference buttons remain simulation-only until physical servo firmware is integrated.

### Movement file types

- Movement Studio import: .json files exported by this dashboard.
- Movement Studio export: .json.

### Face Studio file types

- Browser preview: .png, .jpg, .jpeg, .gif, .mp4, .webm, .mp3.
- Face pixel-frame import/export: .json files from the Face Studio editor.
- Arbitrary video/audio files are not yet converted into OLED animation frames or saved permanently on the ESP32.

## Dashboard test connection

- Wi-Fi AP: SESAME-FARIS
- Test password: 12345678
- Dashboard: http://192.168.4.1
- Board for dashboard-only testing: ESP32 Dev Module
- Keep physical servos disconnected. This firmware is still a dashboard simulation and does not generate servo PWM.

## Important limitations

- GPIO values in the dashboard are planning values, not a verified pinout for the final ESP32-WROOM-32U / ESP32-D0WDQ6 hardware.
- Calibration buttons store demo reference values only; they do not calibrate a connected servo yet.
- The face preview and pixel editor are not yet connected to OLED hardware playback.
- Permanent media storage across firmware updates, OTA, addressable LED output, speaker/microphone drivers and real servo motion are not yet implemented.
- This V4 sketch has not been confirmed by a complete Arduino compile or a hardware test.

## Source references

- Original Sesame robot firmware: https://github.com/dorianborian/sesame-robot
- Sesame Studio: https://github.com/dorianborian/sesame-studio
- Milo project reference: https://github.com/warmachine999/Milo_faris

Preloaded movement sequences are adapted from the public Sesame Studio built-in sequence definitions. The reference project remains separate from this repository.