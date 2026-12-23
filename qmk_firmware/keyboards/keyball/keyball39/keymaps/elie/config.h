#pragma once

// 10 layers: the keyboard default only allows 8
#undef LAYER_STATE_8BIT
#define LAYER_STATE_16BIT

// Tap-hold timings from the Corne (custom-miryoku)
#define TAPPING_TERM 200
#define TAPPING_TERM_PER_KEY     // 280 ms on home row mods
#define QUICK_TAP_TERM 175
#define PERMISSIVE_HOLD_PER_KEY  // home row mods only
#define ACHORDION_STREAK         // no mods in the middle of fast typing

#define COMBO_TERM 50
#define COMBO_TERM_PER_COMBO
#define COMBO_SHOULD_TRIGGER

#define UNICODE_SELECTED_MODES UNICODE_MODE_LINUX

#define TAP_CODE_DELAY 5

#define KEYBALL_CPI_DEFAULT 1000

// Restart the secondary half if the primary never contacts it after power-up
#define SPLIT_WATCHDOG_ENABLE

#ifdef RGBLIGHT_ENABLE
#    define RGBLIGHT_EFFECT_BREATHING
#    define RGBLIGHT_EFFECT_RAINBOW_MOOD
#    define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#    define RGBLIGHT_EFFECT_STATIC_GRADIENT
#endif
