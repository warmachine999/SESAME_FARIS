# SESAME FARIS — classic ESP32 hardware notes

## Board naming

- **ESP32-D0WDQ6**: ESP32 silicon/chip designation.
- **ESP32-WROOM-32U**: classic ESP32 module variant with an external antenna connector.
- **ESP32 Dev Module**: generic Arduino IDE board target commonly used for classic ESP32 development boards.

These names are related, not mutually exclusive. Do not rename the silicon to "ESP32U". Verify the module marking and carrier board before wiring.

## OLED I2C configuration for the future hardware firmware

The physical OLED driver should expose these settings near the top of the sketch:

```cpp
#define OLED_SDA_PIN 21
#define OLED_SCL_PIN 22
#define OLED_I2C_ADDRESS 0x3C
```

Change the SDA/SCL GPIO values to the pins actually wired on the user's board. If the display does not respond at 0x3C, check its documentation or scan the I2C bus; some displays use 0x3D.

**These are example defaults only.** The V16 dashboard test sketch does not currently initialize an OLED, so adding these defines to that sketch alone would not make the OLED work.

## Bring-up and safety

1. Select **ESP32 Dev Module** in Arduino IDE for a typical classic ESP32 board.
2. Test USB serial and Wi-Fi first.
3. Verify the OLED I2C address and wiring before enabling its driver.
4. Verify every servo signal GPIO against the actual board and circuit.
5. Power servos from a suitable external supply; connect grounds together.
6. Keep servo power disconnected until pin mapping, power, and firmware have been checked.

## Current code boundary

The V16 sketch is a browser dashboard and animation-preview test. It does not yet implement physical servo PWM, addressable LED output, speaker/microphone drivers, or OLED frame playback. Those require a separate hardware integration pass and a verified pin map.
