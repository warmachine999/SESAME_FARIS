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

## Latest dashboard prototype: V5

- [V5 dashboard firmware](firmware/SESAME_FARIS_V5_Dashboard.ino)
- V5 adds 16 selectable channels: S0–S7 map to the eight original Sesame joints; S8–S15 are auxiliary expansion channels.
- The selected channel and live simulated angle are displayed above the joint diagram.
- The diagram is constrained to a responsive frame using contain-fit sizing so the reference is not distorted or clipped.
- Servo sliders remain continuous from 0° to 180° with no snapping.
- Movement Studio controls all 16 channels independently; preloaded Sesame movement sequences fill the original eight joint values and leave auxiliary channels at 90°.
- GPIO planning supports 16 channels; the first eight suggested GPIOs remain GPIO 13, 14, 16, 17, 18, 19, 25 and 26, with S8–S15 unassigned by default.

### V5 safety and hardware status

- Dashboard remains simulation-only. No servo PWM is generated.
- S8–S15 are logical expansion channels, not confirmation that the original Sesame mechanics contain 16 servos.
- GPIO suggestions are not verified for the user's final ESP32 module or attached peripherals.
- Image sizing is responsive; the source image is embedded in the sketch and served by the ESP32 image endpoint.
- This sketch still requires a full Arduino compile and dashboard test before hardware integration.


## Latest dashboard prototype: V6

- [V6 dashboard firmware](firmware/SESAME_FARIS_V6_Dashboard.ino)
- Corrected the project to exactly eight physical servo channels: S0–S7. No S8–S15 expansion servos.
- Removed the extra channel-picker row; servo selection is through the eight map hotspots.
- Added exact numeric angle entry alongside the continuous 0–180° slider.
- Added responsive layout and light-theme contrast overrides.
- Added a Scratch-inspired Movement Studio block workspace with single-motor, two-motor, wait, speed and repeat blocks; editable Sit & Wave starter; preview and JSON import/export.
- Added home Wi-Fi scan/connect UI and ESP32 AP+STA mode. The fallback AP remains available; mDNS hostname is `sesame-faris.local`.

### V6 verification notes

- This is still dashboard/preview firmware. It does not generate servo PWM.
- The existing embedded joint-map image has not yet been replaced with a newly cropped asset from the latest screenshot. The CSS frames the image, but the final clean crop and exact hotspot alignment still need visual verification.
- Face Studio still needs the requested larger media preview, full animation-to-OLED conversion, and shape tools. The current editor remains a basic pixel-frame preview.
- Home Wi-Fi connection and `sesame-faris.local` need a real ESP32 test; mDNS support can vary by client network.
- No full Arduino compile or hardware test has been completed.


## Latest dashboard prototype: V7

- [V7 dashboard firmware](firmware/SESAME_FARIS_V7_Dashboard.ino)
- Home Wi-Fi password visibility toggle.
- Clarified that the ESP32 emergency access point is a separate Wi-Fi network, not the home router.
- Home-network local address shown as `http://sesame-faris.local`; it requires the phone/laptop to be on the same home network and mDNS support.
- Servo GPIO planner now identifies duplicate GPIO assignments and names the other servo using that pin.
- Expansion planner explains that a planned GPIO connection is a wiring note, not an activated device.
- Face editor adds freehand, rectangle and circle drawing controls, larger pixelated canvas and responsive media preview.
- Movement Studio adds a motor-group block. Add as many motor entries as needed, with individual target angles, speed and delay settings.
- Still simulation-only: no physical servo PWM or OLED media playback is enabled.

### V7 items still requiring work or verification

- The newly supplied clean joint-map image still needs to be embedded in place of the previous image. The current V7 file still uses the previous embedded image; do not treat the image replacement as complete.
- Face media files are previewed in the browser only. MP4/GIF/MP3-to-OLED conversion, ESP32 file upload/storage and a media-playback block are not implemented yet.
- Home Wi-Fi, mDNS, drawing on touch devices and the new motor-group preview need real-device testing.
- No full Arduino compile or hardware test has been completed.


## Dashboard V8

- [V8 dashboard firmware](firmware/SESAME_FARIS_V8_Dashboard.ino)
- GPIO expansion dropdown now lists selectable GPIOs and marks each as free or already assigned to a servo/expansion.
- Servo GPIO changes immediately refresh the availability labels.
- Addressable RGB expansion creates a configuration card with LED count, per-LED color pickers, static/rainbow/breathing/chase preview, brightness and speed.
- Expansion cards persist in the browser's local storage.
- Face Studio drawing now uses a thicker visible brush, pointer capture, and continuous strokes for mouse and touch input.
- The RGB card is a dashboard planner/visual preview only. V8 does not drive a physical LED strip.
- Addressable LED count cannot be read from a WS2812-style strip automatically; the user must enter the number of LEDs.
- The clean 480 × 420 resized reference image supplied in the conversation has not yet been embedded into the firmware. V8 currently retains the previous embedded image.
- No full Arduino compile or physical hardware test has been completed.


## Dashboard V9

- [V9 dashboard firmware](firmware/SESAME_FARIS_V9_Dashboard.ino)
- Reworked Face Studio canvas input with pointer, mouse and explicit touch handlers.
- Removed pointer-capture dependency, added visible 3×3 brush dabs, and fixed canvas redraw sizing.
- The embedded robot joint-map image is still the previous asset in this version; the newly supplied clean image has not been embedded yet.
- No full Arduino compile or hardware test has been completed.


## Dashboard V10

- [V10 dashboard firmware](firmware/SESAME_FARIS_V10_Dashboard.ino)
- Replaced the old screenshot image (including the Windows blue title bar) with the clean front/back Sesame joint map supplied by the user.
- Diagram keeps the map's 891:779 aspect ratio and scales as a complete image on smaller screens.
- Servo selection hotspots repositioned to the clean map's joint locations.
- Face Studio drawing input restored to the simpler V4 pointer-capture implementation, the last version the user confirmed worked.
- Responsive navigation switches to compact layout at 1024px.
- Simulation only; no physical servo outputs. Compile and device testing remain required.


## Dashboard V11

- [V11 dashboard firmware](firmware/SESAME_FARIS_V11_Dashboard.ino)
- Robot Studio loads the official high-resolution `sesame-topdown.png` and `sesame-angle-guide.png` assets from the original Sesame Studio repository. If the browser cannot reach those assets, it falls back to the ESP32's embedded reference image.
- Face Studio drawing uses continuous pointer strokes, window-level release handling, coordinate scaling, pointer-capture fallback, and explicit Draw/Erase controls.
- Drawing remains a 128×64 monochrome canvas; visual enlargement does not change the stored OLED pixel resolution.
- Simulation only; physical servo outputs remain disabled. Compile and browser testing are still required.


## Hardware target clarification (December 2026)

The project targets the **classic ESP32 family**. The silicon marking **ESP32-D0WDQ6** identifies the ESP32 chip; it is not a separate Arduino board selection. An **ESP32-WROOM-32U** is a module variant in the same classic ESP32 family, typically using an external antenna connector. If the user's module is a classic ESP32-WROOM-32U, select **ESP32 Dev Module** in Arduino IDE unless the exact carrier board has its own board definition.

Do not rename the chip marking to "ESP32U" in source code. Keep the silicon/module identity in hardware notes and use the generic classic ESP32 Arduino target.

### Current firmware status

- firmware/SESAME_FARIS_V16_D0WDQ6_OriginalAnimations.ino is the **web-dashboard test sketch**. It hosts the browser UI and animation editor/previews.
- It is **not yet the physical robot firmware**: it does not generate servo PWM, drive an addressable LED strip, or play OLED frames.
- The D0WDQ6 and WROOM-32U labels do not by themselves determine GPIO wiring. Confirm the exact dev board/module breakout and its connected peripherals before assigning servo, LED, speaker, microphone, or sensor pins.
- The OLED I2C pins and address must be configurable in the eventual hardware firmware. Common SSD1306 addresses are 0x3C and 0x3D, but the actual display must be checked. SDA and SCL are GPIO selections, not a universal fixed pair.
- Do not connect servos directly to the ESP32 3.3 V rail. Use a suitable separate servo supply and a shared ground. Keep motor power disconnected during first firmware bring-up.

### Arduino IDE target

For a typical classic ESP32 dev board/module, install Espressif's **esp32** board package and select **ESP32 Dev Module**. This is a generic target choice, not proof that every GPIO mapping or peripheral configuration is correct for the user's particular board.


## Dashboard testing archive

The dashboard-only development history (recovered versions V5–V16) is preserved in [`dashboard-testing/`](dashboard-testing/README.md). These sketches are for website/dashboard testing and are not certified physical-robot firmware.

**Current hardware target is pending confirmation.** ESP32-D0WDQ6 is a chip marking; ESP32-WROOM-32U is a classic ESP32 module variant; `ESP32 Dev Module` is a common Arduino IDE target for generic classic ESP32 boards. The phrase “ESP32D” is not precise enough to determine the board pinout. Confirm the exact development board before wiring servos.
