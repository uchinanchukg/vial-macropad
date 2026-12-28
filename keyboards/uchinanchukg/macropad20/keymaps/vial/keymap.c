#include QMK_KEYBOARD_H

// Layer 0 Windows, 1 number pad, 2 navigation, 3 macOS.
// The top row of every layer switches layers.

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_5x4(  // Windows shortcuts
        TO(0),             TO(1),              TO(2),            TO(3),
        KC_ESC,            C(KC_1),            C(KC_2),          G(S(KC_S)),
        C(KC_Y),           KC_BSPC,            KC_DEL,           KC_ENT,
        C(KC_Z),           C(KC_X),            C(KC_C),          C(KC_V),
        A(KC_TAB),         G(S(KC_LEFT)),      G(A(KC_K)),       KC_MUTE
    ),
    [1] = LAYOUT_5x4(  // Number pad
        TO(0),             TO(1),              TO(2),            TO(3),
        KC_PSLS,           KC_P7,              KC_P8,            KC_P9,
        KC_PAST,           KC_P4,              KC_P5,            KC_P6,
        KC_PPLS,           KC_P1,              KC_P2,            KC_P3,
        KC_PMNS,           KC_P0,              KC_PDOT,          KC_PENT
    ),
    [2] = LAYOUT_5x4(  // Navigation
        TO(0),             TO(1),              TO(2),            TO(3),
        KC_ESC,            KC_HOME,            KC_HOME,          KC_END,
        KC_WH_U,           KC_PGUP,            KC_UP,            KC_PGDN,
        KC_WH_D,           KC_LEFT,            KC_DOWN,          KC_RGHT,
        A(KC_TAB),         G(S(KC_LEFT)),      G(A(KC_K)),       KC_MUTE
    ),
    [3] = LAYOUT_5x4(  // macOS shortcuts
        TO(0),             TO(1),              TO(2),            TO(3),
        KC_ESC,            C(KC_UP),           C(KC_DOWN),       G(S(KC_S)),
        G(S(KC_Z)),        KC_BSPC,            KC_DEL,           KC_ENT,
        G(KC_Z),           G(KC_X),            G(KC_C),          G(KC_V),
        G(KC_TAB),         G(S(KC_LEFT)),      G(S(KC_M)),       KC_MUTE
    ),
};

// Encoder 1: screen brightness (navigation: Up / Down).
// Encoder 2: volume (navigation: Alt+Left / Alt+Right).
const uint16_t PROGMEM encoder_map[][2][2] = {
    [0] = { ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [1] = { ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [2] = { ENCODER_CCW_CW(KC_UP, KC_DOWN),   ENCODER_CCW_CW(A(KC_LEFT), A(KC_RGHT)) },
    [3] = { ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
};

// Per-layer LED look: hue (0-255), RGBLIGHT mode, brightness (0-255).
// Same hues and brightness as the KMK version.
typedef struct {
    uint8_t hue;
    uint8_t mode;
    uint8_t val;
} layer_rgb_t;

static const layer_rgb_t layer_rgb[] = {
    [0] = {180, RGBLIGHT_MODE_BREATHING + 2,   50},   // purple, breathing
    [1] = {170, RGBLIGHT_MODE_BREATHING + 3,   50},   // blue, breathing (faster)
    [2] = { 85, RGBLIGHT_MODE_KNIGHT + 1,      50},   // green, knight
    [3] = {230, RGBLIGHT_MODE_RAINBOW_MOOD + 1, 120}, // rainbow, brighter
};

static void apply_layer_rgb(uint8_t layer) {
    if (layer >= ARRAY_SIZE(layer_rgb)) return;
    const layer_rgb_t *l = &layer_rgb[layer];
    rgblight_sethsv_noeeprom(l->hue, 255, l->val);
    rgblight_mode_noeeprom(l->mode);
}

void keyboard_post_init_user(void) {
    rgblight_enable_noeeprom();
    apply_layer_rgb(0);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    apply_layer_rgb(get_highest_layer(state));
    return state;
}
