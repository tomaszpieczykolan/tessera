# CST9220 and CST9217 touchscreen

ESPHome 2026.9.0's CST9220 driver with the [upstream long-press fix](https://github.com/esphome/esphome/pull/21034)
backported. The Waveshare 2.16-inch profile loads this copy in place of
ESPHome's bundled driver. The fix preserves a held touch when an invalid
report arrives and stops acknowledging reports in a way that can split a
hold into several taps on the Waveshare ESP32-C6-Touch-AMOLED-2.16.

See LICENSE for the upstream component's license.
