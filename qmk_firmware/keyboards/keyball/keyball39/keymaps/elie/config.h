#pragma once

// 10 layers: the keyboard default only allows 8
#undef LAYER_STATE_8BIT
#define LAYER_STATE_16BIT

// Tap-hold timings from the Corne (custom-miryoku)
#define TAPPING_TERM 200
#ifndef TAPPING_TERM_PER_KEY     // Vial already sets it
#    define TAPPING_TERM_PER_KEY // 280 ms on home row mods
#endif
#define QUICK_TAP_TERM 175
#define PERMISSIVE_HOLD_PER_KEY  // home row mods only
#define ACHORDION_STREAK         // no mods in the middle of fast typing

#define COMBO_TERM 50
#define COMBO_TERM_PER_COMBO
#define COMBO_SHOULD_TRIGGER

#define UNICODE_SELECTED_MODES UNICODE_MODE_LINUX

#define TAP_CODE_DELAY 5

#define KEYBALL_CPI_DEFAULT 1000

// Smooth scrolling: 1/120ths of a wheel click, which need 16 bits
#define POINTING_DEVICE_HIRES_SCROLL_ENABLE
#define WHEEL_EXTENDED_REPORT

// Restart the secondary half if the primary never contacts it after power-up
#define SPLIT_WATCHDOG_ENABLE

#ifdef RGBLIGHT_ENABLE
#    undef RGBLED_NUM // its name before QMK 0.23
#    define RGBLIGHT_LED_COUNT 48
#    define RGBLIGHT_LAYERS            // layer colors
#    define RGBLIGHT_MAX_LAYERS 32         // 10 layers + 22 speed colors
#    define RGBLIGHT_LAYERS_RETAIN_VAL // at the current brightness
#    define RGBLIGHT_EFFECT_BREATHING
#    define RGBLIGHT_EFFECT_RAINBOW_MOOD
#    define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#    define RGBLIGHT_EFFECT_STATIC_GRADIENT
#endif

#ifdef VIAL_ENABLE
#    define VIAL_KEYBOARD_UID {0x7E, 0xAD, 0x81, 0x58, 0x81, 0x21, 0xBB, 0x3E}
// Hold Q and P to unlock
#    define VIAL_UNLOCK_COMBO_ROWS {0, 4}
#    define VIAL_UNLOCK_COMBO_COLS {0, 0}
#    define DYNAMIC_KEYMAP_LAYER_COUNT 10
#endif
