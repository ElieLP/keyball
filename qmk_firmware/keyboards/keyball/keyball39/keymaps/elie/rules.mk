# RP2040 controller with the SparkFun Pro Micro footprint
CONVERT_TO = promicro_rp2040

EXTRAKEY_ENABLE  = yes  # media keys
COMBO_ENABLE     = yes
CAPS_WORD_ENABLE = yes
UNICODE_ENABLE   = yes  # French characters via the leader combo
RGBLIGHT_ENABLE  = yes
OLED_ENABLE      = yes

SRC += achordion.c

# Vial, when built from the vial-qmk tree
ifneq ($(wildcard $(QUANTUM_DIR)/vial.c),)
    VIA_ENABLE   = yes
    VIAL_ENABLE  = yes
    QMK_SETTINGS = no  # would replace the per-key home row mod timings
endif
