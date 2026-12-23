# RP2040 controller with the SparkFun Pro Micro footprint
CONVERT_TO = promicro_rp2040

EXTRAKEY_ENABLE  = yes  # media keys
COMBO_ENABLE     = yes
CAPS_WORD_ENABLE = yes
UNICODE_ENABLE   = yes  # French characters via the leader combo
RGBLIGHT_ENABLE  = yes
OLED_ENABLE      = yes

SRC += achordion.c
