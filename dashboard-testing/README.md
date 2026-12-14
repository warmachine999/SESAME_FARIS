# SESAME FARIS — Dashboard Testing Archive

This folder preserves the dashboard test firmware versions recovered from the repository. These are **website/dashboard test builds**, not verified physical robot firmware.

## Version history

- V5–V9: earlier dashboard iterations.
- V10–V12: later dashboard UI and Face Studio iterations.
- V13: servo joint-map layout and editable angle controls.
- V14: expansion planning and RGB animation preview work.
- V15: Play Animation entry and Sesame movement preset integration attempt.
- V16: original Sesame movement-sequence integration attempt and D0WDQ6 test label.

**Archive boundary:** V1–V4 source files were not present when this archive was assembled, so they are not recreated or represented as originals. V5–V16 are copies of the corresponding existing firmware files. Original `firmware/` paths remain intact.

## Board transition record

1. Initial website testing used a generic classic ESP32 development module (described as ESP32-WROOM-32U / ESP32 Dev Module).
2. A later test was labelled ESP32-D0WDQ6. This is a chip marking, not an Arduino board selection.
3. The next proposed target is being called “ESP32D”, but that name is ambiguous. Do not publish a GPIO/servo pin map until the exact board/module is confirmed.

For a typical classic ESP32 development board, Arduino IDE's **ESP32 Dev Module** is a common target. That does not establish the physical board's pinout.

## Test status

- Dashboard source is preserved; no claim is made that every archived version compiled or ran on hardware.
- Servo outputs, OLED hardware, physical RGB output, and peripherals require board-specific implementation and testing.
- Do not infer which physical servo is S0–S7 from mixed wires. Identify each servo mechanically and trace its signal wire before applying power.
- Keep servo power disconnected while identifying wiring. Use a separate suitable servo supply and common ground when testing.

## Archived sketches

V5–V16 are stored in `archive/`. The archive files are exact copies of the corresponding firmware versions in the main `firmware/` folder at the time of archival.
