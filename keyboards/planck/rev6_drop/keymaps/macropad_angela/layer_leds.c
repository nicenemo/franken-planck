// Underglow colours (set per LED) and a short tune per layer, so you can tell which layer is active. Kept apart from keymap.json, which
// stays a Configurator export. Colours are not written to EEPROM; the brightness keys (UG_VALU, UG_VALD) still work.
#include QMK_KEYBOARD_H

// Hue of each of the 9 LEDs (0-255 is one turn of the colour wheel), arranged left, middle, right. Positions from
// keyboards/planck/rev6_drop/keyboard.json in QMK (rgb_matrix layout), seen from above:
//   top:     6 (left)    5    4    3 (right)
//   middle:                 0
//   bottom:  7 (left)    8    1    2 (right)
//                                              LED: 0    1    2    3    4    5    6    7    8
static const uint8_t HYPER_HUES[RGBLIGHT_LED_COUNT]  = {128, 128, 191, 191, 128, 128, 170, 170, 128};  // blue cyan violet
static const uint8_t NUMBER_HUES[RGBLIGHT_LED_COUNT] = { 64,  64,  43,  43,  64,  64,  85,  85,  64};  // green lime yellow
static const uint8_t SYSTEM_HUES[RGBLIGHT_LED_COUNT] = { 21,  21, 234, 234,  21,  21,   0,   0,  21};  // red orange pink

static void show_hues(const uint8_t *hues) {
    for (uint8_t i = 0; i < RGBLIGHT_LED_COUNT; i++) {
        rgblight_sethsv_at(hues[i], 255, rgblight_get_val(), i);
    }
}

static void show_layer_colour(layer_state_t state) {
    switch (get_highest_layer(state)) {
        case 0:  // Hyper shortcuts
            show_hues(HYPER_HUES);
            break;
        case 1:  // numbers and F-keys
            show_hues(NUMBER_HUES);
            break;
        case 6:  // system (Ins held)
            show_hues(SYSTEM_HUES);
            break;
        default:  // layers without keys: white
            rgblight_sethsv_noeeprom(0, 0, rgblight_get_val());
            break;
    }
}

void keyboard_post_init_user(void) {
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    show_layer_colour(layer_state);
}

#ifdef AUDIO_ENABLE
// A short tune per layer: one low note for Hyper, two rising notes for numbers, three for system.
static float hyper_song[][2]  = SONG(Q__NOTE(_C5));
static float number_song[][2] = SONG(E__NOTE(_E5), E__NOTE(_A5));
static float system_song[][2] = SONG(E__NOTE(_C6), E__NOTE(_E6), E__NOTE(_G6));

static void play_layer_song(layer_state_t state) {
    static uint8_t previous = 0;
    uint8_t        layer    = get_highest_layer(state);

    if (layer == previous) {
        return;
    }
    previous = layer;

    if (layer == 0) {
        PLAY_SONG(hyper_song);
    } else if (layer == 1) {
        PLAY_SONG(number_song);
    } else if (layer == 6) {
        PLAY_SONG(system_song);
    }
}
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
    show_layer_colour(state);
#ifdef AUDIO_ENABLE
    play_layer_song(state);
#endif
    return state;
}
