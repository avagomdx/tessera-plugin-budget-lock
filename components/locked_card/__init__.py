"""Locked card: the ESPHome side. smart_display.register_plugin() reads the id, version, tile memory and the screen's
texts from the manifest and translations/ beside this folder (docs/FIRMWARE_API.md of tessera-plugins). `pin` is the
text entity of plugin.yaml that holds the screen's PIN (the setting "Locked card PIN")."""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import smart_display, text
from esphome.const import CONF_ID

# The core component every Tessera screen has; the plugin API lives in it.
DEPENDENCIES = ["smart_display"]

CONF_PIN = "pin"

locked_card_ns = cg.esphome_ns.namespace("locked_card")
LockedCard = locked_card_ns.class_("LockedCard", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(LockedCard),
        cv.Optional(CONF_PIN): cv.use_id(text.Text),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    if CONF_PIN in config:
        cg.add(var.set_screen_pin(await cg.get_variable(config[CONF_PIN])))
