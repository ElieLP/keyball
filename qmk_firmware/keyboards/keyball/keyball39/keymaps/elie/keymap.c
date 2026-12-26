// Keyball39 (ball on the right) keymap.
// Layers: custom-miryoku (Corne, ZMK).
// Trackball, clipboard combos, opposite-hand mods: charybdis-keymap (QMK).
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "achordion.h"
#ifdef VIAL_ENABLE
#    include "dynamic_keymap.h"
#    include "via.h"
#    include "vial.h"
#endif
#ifdef OLED_ENABLE
#    include "lib/oledkit/oledkit.h"
#endif

bool process_record_achordion(uint16_t keycode, keyrecord_t *record);
void housekeeping_task_achordion(void);

#define SNIPE_CPI 4 // x100 CPI while sniping

// Same numbering as the Corne
enum layers { BASE, EXTRA, GAMING, BUTTON, NAV, ROWNUM, MEDIA, NUM, SYM, FUN };

enum custom_keycodes {
    // Keep in sync with customKeycodes in vial.json, which lists QK_KB_0 onwards.
    // Keyball uses the first 16.
    // Double-tap to switch to a layer. Same order as enum layers.
    TO_BASE = QK_KB_16,
    TO_EXTRA,
    TO_GAME,
    TO_BUTTON,
    TO_NAV,
    TO_ROWN,
    TO_MEDIA,
    TO_NUM,
    TO_SYM,
    TO_FUN,
    SNIPE,   // slow pointer while held
    U_CAPS,  // Caps Word, Caps Lock with Shift
    LDR,     // next key types a French character
    LDR_SFT, // same, uppercase
};

// Home row mods, in Corne/Charybdis order: Alt, Gui, Ctrl, Shift
#define HM_A LALT_T(KC_A)
#define HM_S LGUI_T(KC_S)
#define HM_D LCTL_T(KC_D)
#define HM_F LSFT_T(KC_F)
#define HM_J RSFT_T(KC_J)
#define HM_K RCTL_T(KC_K)
#define HM_L RGUI_T(KC_L)
#define HM_SCLN LALT_T(KC_SCLN)
// Extra layer
#define HM_R LSFT_T(KC_R)
#define HM_N RSFT_T(KC_N)
#define HM_I RCTL_T(KC_I)
#define HM_O RGUI_T(KC_O)
#define HM_P LALT_T(KC_P)

#define BT_Z LT(BUTTON, KC_Z)
#define BT_SLSH LT(BUTTON, KC_SLSH)
#define GR_X RALT_T(KC_X)
#define GR_DOT RALT_T(KC_DOT)

#define MED_ESC LT(MEDIA, KC_ESC)
#define NAV_SPC LT(NAV, KC_SPC)
#define ROW_TAB LT(ROWNUM, KC_TAB)
#define SYM_ENT LT(SYM, KC_ENT)
#define NUM_BSP LT(NUM, KC_BSPC)
#define NUM_E LT(NUM, KC_E)

#define U_CUT S(KC_DEL)
#define U_COPY C(KC_INS)
#define U_PSTE S(KC_INS)

#define ___ KC_TRNS
#define XXX KC_NO

// The right thumb moves the ball, so Left Click is on the inner left thumb key.
// Bottom row: 3 left corner keys, 3 left thumbs | 2 right thumbs, 1 right corner key
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BASE] = LAYOUT_right_ball(
    KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   ,                     KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   ,
    HM_A   , HM_S   , HM_D   , HM_F   , KC_G   ,                     KC_H   , HM_J   , HM_K   , HM_L   , HM_SCLN,
    BT_Z   , GR_X   , KC_C   , KC_V   , KC_B   ,                     KC_N   , KC_M   , KC_COMM, GR_DOT , BT_SLSH,
    SNIPE  , SCRL_MO, MED_ESC, KC_BTN1, NAV_SPC, ROW_TAB,   SYM_ENT, NUM_BSP,                            KC_QUOT
  ),
  [EXTRA] = LAYOUT_right_ball(
    KC_Q   , KC_W   , KC_B   , KC_F   , KC_G   ,                     KC_Y   , KC_U   , KC_K   , KC_L   , KC_SCLN,
    HM_A   , HM_S   , HM_D   , HM_R   , KC_T   ,                     KC_H   , HM_N   , HM_I   , HM_O   , HM_P   ,
    BT_Z   , GR_X   , KC_C   , KC_V   , KC_MINS,                     KC_J   , KC_M   , KC_COMM, GR_DOT , BT_SLSH,
    SNIPE  , SCRL_MO, MED_ESC, KC_BTN1, NAV_SPC, ROW_TAB,   SYM_ENT, NUM_E  ,                            KC_QUOT
  ),
  [GAMING] = LAYOUT_right_ball(
    KC_Q   , KC_W   , KC_E   , KC_R   , KC_T   ,                     KC_Y   , KC_U   , KC_I   , KC_O   , KC_P   ,
    KC_A   , KC_S   , KC_D   , KC_F   , KC_G   ,                     KC_H   , KC_J   , KC_K   , KC_L   , KC_SCLN,
    KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   ,                     KC_N   , KC_M   , KC_COMM, KC_DOT , KC_SLSH,
    KC_LSFT, KC_LCTL,MO(ROWNUM),KC_ESC, KC_SPC , KC_TAB ,   KC_ENT , KC_BSPC,                            KC_DEL
  ),
  // Held with Z or /. Mouse buttons are under the right hand next to the ball.
  [BUTTON] = LAYOUT_right_ball(
    KC_UNDO, U_CUT  , U_COPY , U_PSTE , KC_AGIN,                     KC_AGIN, U_PSTE , U_COPY , U_CUT  , KC_UNDO,
    KC_LALT, KC_LGUI, KC_LCTL, KC_LSFT, XXX    ,                     SCRL_DVI,CPI_D100,CPI_I100,SCRL_DVD,XXX    ,
    ___    , U_CUT  , U_COPY , U_PSTE , KC_AGIN,                     KC_BTN4, KC_BTN1, KC_BTN3, KC_BTN2, ___    ,
    SNIPE  , SCRL_MO, KC_BTN3, KC_BTN1, KC_BTN1, KC_BTN2,   KC_BTN2, KC_BTN1,                            KC_BTN3
  ),
  [NAV] = LAYOUT_right_ball(
    QK_BOOT, TO_GAME, TO_EXTRA,TO_BASE, XXX    ,                     KC_AGIN, U_PSTE , U_COPY , U_CUT  , KC_UNDO,
    KC_LALT, KC_LGUI, KC_LCTL, KC_LSFT, XXX    ,                     KC_LEFT, KC_DOWN, KC_UP  , KC_RGHT, U_CAPS ,
    XXX    , KC_RALT, TO_NUM , TO_NAV , XXX    ,                     KC_HOME, KC_PGDN, KC_PGUP, KC_END , KC_INS ,
    SNIPE  , SCRL_MO, KC_BTN1, KC_BTN1, ___    , XXX    ,   KC_ENT , KC_BSPC,                            KC_DEL
  ),
  [ROWNUM] = LAYOUT_right_ball(
    KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,                     KC_6   , KC_7   , KC_8   , KC_9   , KC_0   ,
    KC_LALT, KC_LGUI, KC_LCTL, KC_LSFT, XXX    ,                     XXX    , KC_4   , KC_5   , KC_6   , KC_P6  ,
    XXX    , KC_RALT, TO_SYM , TO_ROWN, XXX    ,                     XXX    , KC_1   , KC_2   , KC_3   , XXX    ,
    TO_BASE, SCRL_MO, KC_BTN1, XXX    , XXX    , ___    ,   KC_MINS, KC_0   ,                            KC_DOT
  ),
  [MEDIA] = LAYOUT_right_ball(
    QK_BOOT, TO_GAME, TO_EXTRA,TO_BASE, XXX    ,                     RGB_TOG, RGB_MOD, RGB_HUI, RGB_SAI, RGB_VAI,
    KC_LALT, KC_LGUI, KC_LCTL, KC_LSFT, XXX    ,                     XXX    , KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT,
    XXX    , KC_RALT, TO_FUN , TO_MEDIA,XXX    ,                     SSNP_FRE,SSNP_VRT,SSNP_HOR,KBC_SAVE,KBC_RST,
    SNIPE  , SCRL_MO, ___    , KC_BTN1, XXX    , XXX    ,   KC_MSTP, KC_MPLY,                            KC_MUTE
  ),
  [NUM] = LAYOUT_right_ball(
    KC_LBRC, KC_7   , KC_8   , KC_9   , KC_RBRC,                     XXX    , TO_BASE, TO_EXTRA,TO_GAME, QK_BOOT,
    KC_PLUS, KC_4   , KC_5   , KC_6   , KC_EQL ,                     XXX    , KC_RSFT, KC_RCTL, KC_RGUI, KC_LALT,
    KC_GRV , KC_1   , KC_2   , KC_3   , KC_BSLS,                     XXX    , TO_NUM , TO_NAV , KC_RALT, XXX    ,
    SNIPE  , SCRL_MO, KC_BTN1, KC_DOT , KC_0   , KC_MINS,   XXX    , ___    ,                            XXX
  ),
  [SYM] = LAYOUT_right_ball(
    KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,                     XXX    , TO_BASE, TO_EXTRA,TO_GAME, QK_BOOT,
    KC_LT  , KC_DLR , KC_PERC, KC_CIRC, KC_GT  ,                     XXX    , KC_RSFT, KC_RCTL, KC_RGUI, KC_LALT,
    KC_TILD, KC_EXLM, KC_AT  , KC_HASH, KC_PIPE,                     XXX    , TO_SYM , TO_ROWN, KC_RALT, XXX    ,
    SNIPE  , SCRL_MO, KC_BTN1, KC_LPRN, KC_RPRN, KC_UNDS,   ___    , XXX    ,                            XXX
  ),
  // Held with both right thumbs
  [FUN] = LAYOUT_right_ball(
    KC_F12 , KC_F7  , KC_F8  , KC_F9  , KC_PSCR,                     XXX    , TO_BASE, TO_EXTRA,TO_GAME, QK_BOOT,
    KC_F11 , KC_F4  , KC_F5  , KC_F6  , KC_SCRL,                     XXX    , KC_RSFT, KC_RCTL, KC_RGUI, KC_LALT,
    KC_F10 , KC_F1  , KC_F2  , KC_F3  , KC_PAUS,                     XXX    , TO_FUN , TO_MEDIA,KC_RALT, XXX    ,
    SNIPE  , SCRL_MO, KC_BTN1, KC_APP , KC_SPC , KC_TAB ,   ___    , ___    ,                            XXX
  ),
};
// clang-format on

//////////////////////////////////////////////////////////////////////////////
// Combos (Base and Extra only; with Vial, everywhere but Gaming)

// Combo outputs are listed once and used by both the plain and the Vial build.
#define COMBO_LIST(X)                                                          \
    X(cb_esc, KC_ESC, KC_Q, KC_W)                                              \
    X(cb_copy, U_COPY, GR_X, KC_C)                                             \
    X(cb_paste, U_PSTE, KC_C, KC_V)                                            \
    X(cb_cut, U_CUT, GR_X, KC_V)                                               \
    /* The Corne's third right thumb key: tap Delete, hold Fun */              \
    X(cb_fun, LT(FUN, KC_DEL), SYM_ENT, NUM_BSP)                               \
    X(cb_fun_x, LT(FUN, KC_BSPC), SYM_ENT, NUM_E)                              \
    X(cb_ldr, LDR, HM_K, HM_L)                                                 \
    X(cb_ldr_x, LDR, HM_I, HM_O)                                               \
    X(cb_ldrs, LDR_SFT, HM_J, HM_K, HM_L)                                      \
    X(cb_ldrs_x, LDR_SFT, HM_N, HM_I, HM_O)

#ifdef VIAL_ENABLE
// Vial keeps combos in EEPROM. Write ours whenever it resets to defaults.
#    define COMBO_ENTRY(name, out, ...) {.input = {__VA_ARGS__}, .output = out},
static const vial_combo_entry_t default_combos[] = {COMBO_LIST(COMBO_ENTRY)};
_Static_assert(ARRAY_SIZE(default_combos) <= VIAL_COMBO_ENTRIES, "Too many default combos");

static bool vial_was_reset = false;

static void write_default_combos(void) {
    for (uint8_t i = 0; i < ARRAY_SIZE(default_combos); i++) {
        dynamic_keymap_set_combo(i, &default_combos[i]);
    }
    vial_init(); // reload
}

// Runs just before VIA checks its EEPROM, which a new build invalidates
void via_init_kb(void) {
    vial_was_reset = !via_eeprom_is_valid();
}

#else
#    define COMBO_KEYS(name, out, ...) const uint16_t PROGMEM name[] = {__VA_ARGS__, COMBO_END};
#    define COMBO_ENTRY(name, out, ...) COMBO(name, out),
COMBO_LIST(COMBO_KEYS)
combo_t key_combos[] = {COMBO_LIST(COMBO_ENTRY)};
#endif

bool combo_should_trigger(uint16_t index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
#ifdef VIAL_ENABLE
    return layer != GAMING; // combos added in Vial may use any other layer
#else
    return layer <= EXTRA;
#endif
}

uint16_t get_combo_term(uint16_t index, combo_t *combo) {
    // short for the leader: it sits on home row mods
    return combo->keycode == LDR || combo->keycode == LDR_SFT ? 25 : COMBO_TERM;
}

//////////////////////////////////////////////////////////////////////////////
// Home row mods

// Every mod-tap except AltGr (X and .), so keys changed in Vial are covered too
static bool is_hrm(uint16_t keycode) {
    return IS_QK_MOD_TAP(keycode) && QK_MOD_TAP_GET_MODS(keycode) != MOD_RALT;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
#ifdef VIAL_TAP_DANCE_ENABLE
    vial_tap_dance_entry_t td;
    if (IS_QK_TAP_DANCE(keycode) && dynamic_keymap_get_tap_dance(keycode - QK_TAP_DANCE, &td) == 0) {
        return td.custom_tapping_term;
    }
#endif
    return is_hrm(keycode) ? 280 : TAPPING_TERM;
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return is_hrm(keycode);
}

// Past the tapping term, a home row mod is a mod even for same-hand keys, as on
// the Corne and Charybdis. 0 leaves all other tap-hold keys to QMK.
uint16_t achordion_timeout(uint16_t tap_hold_keycode) {
    return is_hrm(tap_hold_keycode) ? 280 : 0;
}

bool achordion_chord(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode, keyrecord_t *other_record) {
    // Thumb and corner keys (last row of each half) work with either hand
    if (other_record->event.key.row % (MATRIX_ROWS / 2) == MATRIX_ROWS / 2 - 1) return true;
    return achordion_opposite_hands(tap_hold_record, other_record);
}

bool achordion_eager_mod(uint8_t mod) {
    return false;
}

uint16_t achordion_streak_chord_timeout(uint16_t tap_hold_keycode, uint16_t next_keycode) {
    return 150; // require-prior-idle-ms on the Corne
}

#ifdef RGBLIGHT_ENABLE
static void update_speed_color(void);
#endif

void housekeeping_task_user(void) {
    housekeeping_task_achordion();
#ifdef RGBLIGHT_ENABLE
    update_speed_color();
#endif
}

//////////////////////////////////////////////////////////////////////////////
// French characters: K+L (J+K+L for uppercase), then a letter

static enum { LDR_OFF, LDR_LOWER, LDR_UPPER } leader = LDR_OFF;

static uint16_t french_char(uint8_t kc) {
    switch (kc) {
        case KC_Q: return 0x00E6; // æ
        case KC_W: return 0x00E9; // é
        case KC_E: return 0x00E8; // è
        case KC_U: return 0x00F9; // ù
        case KC_I: return 0x00EF; // ï
        case KC_O: return 0x0153; // œ
        case KC_A: return 0x00E0; // à
        case KC_D: return 0x00EA; // ê
        case KC_J: return 0x00FB; // û
        case KC_K: return 0x00EE; // î
        case KC_L: return 0x00F4; // ô
        case KC_Z: return 0x00E2; // â
        case KC_C: return 0x00E7; // ç
    }
    return 0;
}

static void leader_key(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_MOD_TAP(keycode)) {
        // Holding a Shift home row mod asks for uppercase
        if (record->tap.count == 0 && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT)) {
            leader = LDR_UPPER;
            return;
        }
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }
    bool upper = leader == LDR_UPPER || (get_mods() & MOD_MASK_SHIFT);
    leader     = LDR_OFF;

    uint16_t c = keycode <= 0xFF ? french_char(keycode) : 0;
    if (c) {
        if (upper) c -= c == 0x0153 ? 1 : 0x20;
        register_unicode(c);
    }
}

//////////////////////////////////////////////////////////////////////////////
// LEDs: one color per layer, at the current brightness. Base has no entry: it
// shows the normal color or effect, set with the RGB keys or Vial.

#ifdef RGBLIGHT_ENABLE
#    define LAYER_HUE(hue) RGBLIGHT_LAYER_SEGMENTS({0, RGBLIGHT_LED_COUNT, hue, 255, 100})

static const rgblight_segment_t PROGMEM no_color[] = {RGBLIGHT_END_SEGMENTS};
static const rgblight_segment_t PROGMEM orange[]   = LAYER_HUE(23);
static const rgblight_segment_t PROGMEM yellow[]   = LAYER_HUE(46);
static const rgblight_segment_t PROGMEM lime[]     = LAYER_HUE(70);
static const rgblight_segment_t PROGMEM green[]    = LAYER_HUE(93);
static const rgblight_segment_t PROGMEM teal[]     = LAYER_HUE(113);
static const rgblight_segment_t PROGMEM cyan[]     = LAYER_HUE(140);
static const rgblight_segment_t PROGMEM purple[]   = LAYER_HUE(186);
static const rgblight_segment_t PROGMEM magenta[]  = LAYER_HUE(209);
static const rgblight_segment_t PROGMEM pink[]     = LAYER_HUE(232);
// Red is left for the bootloader

// Same order as enum layers
static const rgblight_segment_t *const layer_colors[] = {
    no_color, // Base
    purple,   // Extra
    pink,     // Gaming
    yellow,   // Button
    cyan,     // Nav
    lime,     // Rownum
    magenta,  // Media
    green,    // Num
    orange,   // Sym
    teal      // Fun
};

// Speed colors, shown on the right half while Button is held. They use the
// rgblight layers after the ones above, which QMK syncs between the halves.
#    define SPEED_LEVELS (RGBLIGHT_MAX_LAYERS - ARRAY_SIZE(layer_colors))
#    define SPEED_DEFAULT 10 // 1000 CPI
_Static_assert(SPEED_LEVELS == 22, "speed_level() expects 22 levels");

static rgblight_segment_t        speed_colors[SPEED_LEVELS][2];
static const rgblight_segment_t *all_colors[RGBLIGHT_MAX_LAYERS];
static bool                      show_scroll_speed = false;

// Each half draws its own LEDs, so only the right one gets the speed colors
static void init_colors(void) {
    for (uint8_t i = 0; i < ARRAY_SIZE(layer_colors); i++) {
        all_colors[i] = layer_colors[i];
    }
    for (uint8_t i = 0; i < SPEED_LEVELS; i++) {
        uint8_t level = i + 1;
        // blue (170) to green (85) at the default, then to red-orange (10)
        uint8_t hue = level <= SPEED_DEFAULT ? 170 - (level - 1) * 85 / (SPEED_DEFAULT - 1) : 85 - (level - SPEED_DEFAULT) * 75 / (SPEED_LEVELS - SPEED_DEFAULT);

        speed_colors[i][0] = (rgblight_segment_t){0, RGBLIGHT_LED_COUNT, hue, 255, 100};
        speed_colors[i][1] = (rgblight_segment_t){RGBLIGHT_END_SEGMENT_INDEX, 0, 0, 0, 0};
        all_colors[ARRAY_SIZE(layer_colors) + i] = is_keyboard_left() ? no_color : speed_colors[i];
    }
    rgblight_layers = all_colors;
}

// 1 (slowest) to SPEED_LEVELS (fastest)
static uint8_t speed_level(void) {
    if (show_scroll_speed) {
        uint8_t div = keyball_get_scroll_div(); // 1 (fastest) to 7, default 4
        return div <= 4 ? 22 - (div - 1) * 4 : 10 - (div - 4) * 3;
    }
    return MIN(keyball_get_cpi(), SPEED_LEVELS); // one level per 100 CPI
}

static void update_speed_color(void) {
    static uint8_t shown = 0;
    if (!is_keyboard_master()) return;

    bool on = layer_state_cmp(layer_state, BUTTON);
    if (!on) show_scroll_speed = false;
    uint8_t level = on ? speed_level() : 0;
    if (level == shown) return;
    if (shown) rgblight_set_layer_state(ARRAY_SIZE(layer_colors) + shown - 1, false);
    if (level) rgblight_set_layer_state(ARRAY_SIZE(layer_colors) + level - 1, true);
    shown = level;
}

static void show_layer_color(layer_state_t state) {
    uint8_t layer = get_highest_layer(state);
    for (uint8_t i = BASE; i <= FUN; i++) {
        rgblight_set_layer_state(i, i == layer);
    }
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    show_layer_color(state | layer_state);
    return state;
}

// Going to the bootloader: blink red, then stay red. Nothing runs in there, but
// the LEDs keep their last color.
bool shutdown_user(bool jump_to_bootloader) {
    rgblight_layers = NULL;
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    for (uint8_t i = 0; i < 4; i++) {
        rgblight_setrgb(100, 0, 0);
        wait_ms(100);
        rgblight_setrgb(0, 0, 0);
        wait_ms(100);
    }
    rgblight_setrgb(100, 0, 0);
    return true;
}
#endif

// The ball scrolls while Nav is held. Only act when that changes, to leave the
// Scroll key alone on other layers.
layer_state_t layer_state_set_user(layer_state_t state) {
    static bool was_nav = false;
    bool        is_nav  = layer_state_cmp(state, NAV);
    if (is_nav != was_nav) {
        was_nav = is_nav;
        keyball_set_scroll_mode(is_nav);
    }
#ifdef RGBLIGHT_ENABLE
    show_layer_color(state | default_layer_state);
#endif
    return state;
}

void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_ENABLE
    init_colors();
#endif
#ifdef VIAL_ENABLE
    if (vial_was_reset) {
        write_default_combos();
#    ifdef RGBLIGHT_ENABLE
        // Start from a known state: on, slowly rotating rainbow
        rgblight_enable();
        rgblight_mode(RGBLIGHT_MODE_RAINBOW_SWIRL);
        rgblight_sethsv(163, 255, 100);
#    endif
    }
#endif
}

//////////////////////////////////////////////////////////////////////////////

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t last_to_key  = KC_NO;
    static uint16_t last_to_time = 0;
    static uint8_t  saved_cpi    = 0;

    if (leader != LDR_OFF && record->event.pressed && keycode != LDR && keycode != LDR_SFT) {
        leader_key(keycode, record);
        return false;
    }

    if (!process_record_achordion(keycode, record)) return false;

    if (record->event.pressed && !(keycode >= TO_BASE && keycode <= TO_FUN)) last_to_key = KC_NO;

    switch (keycode) {
        case TO_BASE ... TO_FUN:
            if (record->event.pressed) {
                if (last_to_key == keycode && timer_elapsed(last_to_time) < TAPPING_TERM) {
                    default_layer_set((layer_state_t)1 << (keycode - TO_BASE));
                    last_to_key = KC_NO;
                } else {
                    last_to_key  = keycode;
                    last_to_time = timer_read();
                }
            }
            return false;

        case SNIPE:
            if (record->event.pressed) {
                saved_cpi = keyball_get_cpi();
                keyball_set_cpi(SNIPE_CPI);
            } else {
                keyball_set_cpi(saved_cpi);
            }
            return false;

#ifdef RGBLIGHT_ENABLE
        case SCRL_DVI:
        case SCRL_DVD:
            show_scroll_speed = true;
            break;

        case CPI_I100:
        case CPI_D100:
            show_scroll_speed = false;
            break;
#endif

        case U_CAPS:
            if (record->event.pressed) {
                if (get_mods() & MOD_MASK_SHIFT) {
                    tap_code(KC_CAPS);
                } else {
                    caps_word_toggle();
                }
            }
            return false;

        case LDR:
        case LDR_SFT:
            if (record->event.pressed) leader = keycode == LDR ? LDR_LOWER : LDR_UPPER;
            return false;
    }
    return true;
}

// Natural scrolling: the page follows the ball
report_mouse_t pointing_device_task_user(report_mouse_t report) {
    report.h = -report.h;
    report.v = -report.v;
    return report;
}

// First boot: scroll freely in both directions, like the Charybdis
void eeconfig_init_user(void) {
    keyball_config_t c = {.raw = 0};
    c.ssnap            = KEYBALL_SCROLLSNAP_MODE_FREE;
    eeconfig_update_kb(c.raw);
#ifdef VIAL_ENABLE
    write_default_combos();
#endif
}

#ifdef OLED_ENABLE
void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
