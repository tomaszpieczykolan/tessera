# Waveshare ESP32-C6-Touch-AMOLED-2.16

Experimental board profile `waveshareamoled216`. The 2.16-inch square panel
has 480 × 480 pixels. The compact look starts with one column and two rows.
The ESP32-C6 has 16 MB of flash and no PSRAM.

The CO5300 panel uses quad SPI at 40 MHz. The profile follows the init
sequence in Waveshare's SH8601-compatible example. The AXP2101 at I²C
address `0x34` cycles ALDO3, which is wired to the panel's reset pull-up.
The profile preserves the other regulator enables and charger settings.
Brightness uses the panel's DCS command. The CST9220 listed in the manual
and the CST9217 used in the example both respond at I²C address `0x5A`.
The touch driver backports the upstream fix for repeated taps during a hold
to Tessera's ESPHome 2026.9.0 toolchain.

This profile covers the display, touch, brightness, and Tessera dashboard.
The audio codecs, battery reporting, RTC, IMU, SD card, and camera pictures
are outside this initial profile.

Before promoting the profile, test a cold boot and OTA reboot, the display's
colours and all touch corners, a drag and page change in each orientation,
brightness and wake from standby, and the free heap with a populated layout.
Check the light colour controls and alarm keypad on the physical panel.
The host render found the third colour slider below the display and the Dock
clipped at the top. The colour rows now fit the available height, and the
Dock uses the short-display layout from the 2.41-inch AMOLED pull request.
Alarm keypad rows share the available height so the bottom keys remain visible.

- [Waveshare hardware manual and schematic](https://docs.waveshare.com/ESP32-C6-Touch-AMOLED-2.16/Resources-And-Documents)
- [Waveshare firmware examples](https://github.com/waveshareteam/ESP32-C6-Touch-AMOLED-2.16)
- [Tessera's Waveshare 2.41-inch AMOLED port](https://github.com/MaxGramser/homeassistant_espscreen/pull/295)
- [ESPHome long-press fix](https://github.com/esphome/esphome/pull/21034)
