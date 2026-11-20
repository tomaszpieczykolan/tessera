#pragma once

#include "esphome/components/i2c/i2c.h"
#include "esphome/core/component.h"
#include "esphome/core/hal.h"

namespace esphome::axp2101_panel_power {

// ALDO3 is wired to the panel's reset pull-up. Cycle it before display setup,
// as in Waveshare's examples, while preserving the other regulator enables.
class Axp2101PanelPower final : public Component, public i2c::I2CDevice {
 public:
  float get_setup_priority() const override { return setup_priority::IO; }

  void setup() override {
    static constexpr uint8_t ALDO_ENABLE = 0x90;
    static constexpr uint8_t ALDO3_VOLTAGE = 0x94;
    static constexpr uint8_t ALDO3_MASK = 0x04;
    static constexpr uint8_t ALDO3_3V3 = (3300 - 500) / 100;

    auto enables = this->read_byte(ALDO_ENABLE);
    if (!enables.has_value() || !this->write_byte(ALDO3_VOLTAGE, ALDO3_3V3) ||
        !this->write_byte(ALDO_ENABLE, *enables | ALDO3_MASK)) {
      this->mark_failed(LOG_STR("Could not enable AMOLED power"));
      return;
    }
    delay(100);
    if (!this->write_byte(ALDO_ENABLE, *enables & ~ALDO3_MASK)) {
      this->mark_failed(LOG_STR("Could not reset AMOLED power"));
      return;
    }
    delay(100);
    if (!this->write_byte(ALDO_ENABLE, *enables | ALDO3_MASK)) {
      this->mark_failed(LOG_STR("Could not restore AMOLED power"));
      return;
    }
    delay(100);
  }
};

}  // namespace esphome::axp2101_panel_power
