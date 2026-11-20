"""Reset a display with its reset line pulled up to the AXP2101's ALDO3."""
import esphome.codegen as cg
from esphome.components import i2c
import esphome.config_validation as cv
from esphome.const import CONF_ID

DEPENDENCIES = ["i2c"]

Axp2101PanelPower = cg.esphome_ns.namespace("axp2101_panel_power").class_(
    "Axp2101PanelPower", cg.Component, i2c.I2CDevice
)

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(Axp2101PanelPower),
}).extend(cv.COMPONENT_SCHEMA).extend(i2c.i2c_device_schema(0x34))


async def to_code(config):
    power = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(power, config)
    await i2c.register_i2c_device(power, config)
