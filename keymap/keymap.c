#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#define MOON_LED_LEVEL LED_LEVEL
#define ML_SAFE_RANGE SAFE_RANGE

#define BATON_PASS_FLIP 0x40
#define BATON_PASS_BACK 0x41

enum custom_keycodes {
  RGB_SLD = ML_SAFE_RANGE,
  BP_MAC,
  BP_DESKTOP,
};



enum tap_dance_codes {
  DANCE_0,
  DANCE_1,
};
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_moonlander(
    TD(DANCE_0),    KC_1,           KC_2,           KC_3,           KC_4,           KC_5,           BP_MAC,                                         BP_DESKTOP,     KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           KC_EQUAL,       
    KC_TAB,         KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,           KC_DELETE,                                      KC_BSLS,        KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_MINUS,       
    KC_ESCAPE,      KC_A,           KC_S,           KC_D,           KC_F,           KC_G,           TD(DANCE_1),                                                                    RGB_TOG,        KC_H,           KC_J,           KC_K,           KC_L,           KC_SCLN,        KC_QUOTE,       
    KC_LEFT_SHIFT,  KC_Z,           KC_X,           KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         KC_SLASH,       KC_RIGHT_SHIFT, 
    KC_LEFT_CTRL,   KC_LEFT_GUI,    KC_LEFT_ALT,    KC_LEFT,        KC_RIGHT,       LGUI(KC_SPACE),                                                                                                 MO(2),          KC_UP,          KC_DOWN,        KC_LBRC,        KC_RBRC,        TG(1),          
    KC_SPACE,       KC_BSPC,        KC_LEFT_CTRL,                   MO(2),          KC_TAB,         KC_ENTER
  ),
  [1] = LAYOUT_moonlander(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_LEFT_ALT,    KC_LEFT_GUI,    KC_TRANSPARENT, KC_TRANSPARENT, LGUI(KC_SPACE),                                                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_LEFT_GUI,                    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
  [2] = LAYOUT_moonlander(
    AU_TOGG,        KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, QK_BOOT,        
    MU_TOGG,        KC_MS_WH_UP,    KC_MS_UP,       KC_MS_WH_DOWN,  KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    MU_NEXT,        KC_MS_LEFT,     KC_MS_DOWN,     KC_MS_RIGHT,    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PLAY_PAUSE,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_MEDIA_PREV_TRACK,KC_MEDIA_NEXT_TRACK,KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN1,     KC_MS_BTN2,     KC_WWW_BACK,                                                                                                    KC_TRANSPARENT, KC_AUDIO_VOL_UP,KC_AUDIO_VOL_DOWN,KC_AUDIO_MUTE,  KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_MS_BTN1,     KC_PC_COPY,     KC_PC_PASTE,                    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT
  ),
};


/// Asks baton-pass on the host, over the raw HID interface it holds open, to flip the input to the
/// other machine (`BATON_PASS_FLIP`) or only bring it back (`BATON_PASS_BACK`).
static void baton_pass_request(uint8_t request) {
  uint8_t report[RAW_EPSIZE] = {0};
  report[0] = request;
  raw_hid_send(report, RAW_EPSIZE);
}


static uint16_t fn_chord_key = KC_NO;
static uint16_t fn_chord_sent = KC_NO;
static uint8_t fn_chord_mods = 0;

/// The F key a number-row key stands in for while Ctrl and Shift are held, or KC_NO.
static uint16_t fn_chord_target(uint16_t keycode) {
  switch (keycode) {
    case KC_1: return KC_F1;
    case KC_2: return KC_F2;
    case KC_3: return KC_F3;
    case KC_4: return KC_F4;
    case KC_5: return KC_F5;
    case KC_6: return KC_F6;
    case KC_7: return KC_F7;
    case KC_8: return KC_F8;
    case KC_9: return KC_F9;
    case KC_0: return KC_F10;
    case KC_EQUAL: return KC_F11;
    case KC_MINUS: return KC_F12;
  }
  return KC_NO;
}

/// True for the modifiers the F chord takes over, so their press and release can be kept from the
/// host while the F key is down.
static bool fn_chord_modifier(uint16_t keycode) {
  return keycode == KC_LEFT_CTRL || keycode == KC_RIGHT_CTRL || keycode == KC_LEFT_SHIFT || keycode == KC_RIGHT_SHIFT;
}

/// Gives the Moonlander the F row it does not have: Ctrl and Shift held with a number-row key send
/// F1 to F12. Ctrl and Shift stay out of the host's reports for as long as the F key is down, and
/// only those still held are put back afterwards, so a modifier released mid-chord cannot stick.
/// Alt and GUI still ride along, so Alt+F4 is Alt with the chord.
static bool fn_chord_handle(uint16_t keycode, keyrecord_t *record) {
  if (fn_chord_key != KC_NO) {
    if (keycode == fn_chord_key) {
      if (!record->event.pressed) {
        unregister_code16(fn_chord_sent);
        set_mods(get_mods() | fn_chord_mods);
        fn_chord_key = KC_NO;
        fn_chord_sent = KC_NO;
        fn_chord_mods = 0;
      }
      return true;
    }
    if (fn_chord_modifier(keycode)) {
      if (record->event.pressed) {
        fn_chord_mods |= MOD_BIT(keycode);
      } else {
        fn_chord_mods &= ~MOD_BIT(keycode);
      }
      return true;
    }
    return false;
  }

  if (!record->event.pressed) {
    return false;
  }
  uint8_t mods = get_mods();
  if (!(mods & MOD_MASK_CTRL) || !(mods & MOD_MASK_SHIFT)) {
    return false;
  }
  uint16_t target = fn_chord_target(keycode);
  if (target == KC_NO) {
    return false;
  }
  fn_chord_key = keycode;
  fn_chord_sent = target;
  fn_chord_mods = mods & (MOD_MASK_CTRL | MOD_MASK_SHIFT);
  del_mods(fn_chord_mods);
  register_code16(target);
  return true;
}


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (fn_chord_handle(keycode, record)) {
    return false;
  }
  switch (keycode) {

    case RGB_SLD:
        if (rawhid_state.rgb_control) {
            return false;
        }
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;

    case BP_MAC:
        if (record->event.pressed) {
            if (rawhid_state.paired) {
                baton_pass_request(BATON_PASS_FLIP);
            } else {
                tap_code16(KC_LEFT);
            }
        }
        return false;

    case BP_DESKTOP:
        if (record->event.pressed) {
            if (rawhid_state.paired) {
                baton_pass_request(BATON_PASS_BACK);
            } else {
                tap_code16(KC_RIGHT);
            }
        }
        return false;
  }
  return true;
}


typedef struct {
    bool is_press_action;
    uint8_t step;
} tap;

enum {
    SINGLE_TAP = 1,
    SINGLE_HOLD,
    DOUBLE_TAP,
    DOUBLE_HOLD,
    DOUBLE_SINGLE_TAP,
    MORE_TAPS
};

static tap dance_state[2];

uint8_t dance_step(tap_dance_state_t *state);

uint8_t dance_step(tap_dance_state_t *state) {
    if (state->count == 1) {
        if (state->interrupted || !state->pressed) return SINGLE_TAP;
        else return SINGLE_HOLD;
    } else if (state->count == 2) {
        if (state->interrupted) return DOUBLE_SINGLE_TAP;
        else if (state->pressed) return DOUBLE_HOLD;
        else return DOUBLE_TAP;
    }
    return MORE_TAPS;
}


void on_dance_0(tap_dance_state_t *state, void *user_data);
void dance_0_finished(tap_dance_state_t *state, void *user_data);
void dance_0_reset(tap_dance_state_t *state, void *user_data);

void on_dance_0(tap_dance_state_t *state, void *user_data) {
    if(state->count == 3) {
        tap_code16(KC_GRAVE);
        tap_code16(KC_GRAVE);
        tap_code16(KC_GRAVE);
    }
    if(state->count > 3) {
        tap_code16(KC_GRAVE);
    }
}

void dance_0_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[0].step = dance_step(state);
    switch (dance_state[0].step) {
        case SINGLE_TAP: register_code16(KC_GRAVE); break;
        case SINGLE_HOLD: register_code16(KC_TILD); break;
        case DOUBLE_TAP: register_code16(KC_GRAVE); register_code16(KC_GRAVE); break;
        case DOUBLE_SINGLE_TAP: tap_code16(KC_GRAVE); register_code16(KC_GRAVE);
    }
}

void dance_0_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[0].step) {
        case SINGLE_TAP: unregister_code16(KC_GRAVE); break;
        case SINGLE_HOLD: unregister_code16(KC_TILD); break;
        case DOUBLE_TAP: unregister_code16(KC_GRAVE); break;
        case DOUBLE_SINGLE_TAP: unregister_code16(KC_GRAVE); break;
    }
    dance_state[0].step = 0;
}
void on_dance_1(tap_dance_state_t *state, void *user_data);
void dance_1_finished(tap_dance_state_t *state, void *user_data);
void dance_1_reset(tap_dance_state_t *state, void *user_data);

void on_dance_1(tap_dance_state_t *state, void *user_data) {
    if(state->count == 3) {
        tap_code16(KC_MEDIA_PLAY_PAUSE);
        tap_code16(KC_MEDIA_PLAY_PAUSE);
        tap_code16(KC_MEDIA_PLAY_PAUSE);
    }
    if(state->count > 3) {
        tap_code16(KC_MEDIA_PLAY_PAUSE);
    }
}

void dance_1_finished(tap_dance_state_t *state, void *user_data) {
    dance_state[1].step = dance_step(state);
    switch (dance_state[1].step) {
        case SINGLE_TAP: register_code16(KC_MEDIA_PLAY_PAUSE); break;
        case SINGLE_HOLD: register_code16(KC_MEDIA_STOP); break;
        case DOUBLE_TAP: register_code16(KC_MEDIA_PLAY_PAUSE); register_code16(KC_MEDIA_PLAY_PAUSE); break;
        case DOUBLE_SINGLE_TAP: tap_code16(KC_MEDIA_PLAY_PAUSE); register_code16(KC_MEDIA_PLAY_PAUSE);
    }
}

void dance_1_reset(tap_dance_state_t *state, void *user_data) {
    wait_ms(10);
    switch (dance_state[1].step) {
        case SINGLE_TAP: unregister_code16(KC_MEDIA_PLAY_PAUSE); break;
        case SINGLE_HOLD: unregister_code16(KC_MEDIA_STOP); break;
        case DOUBLE_TAP: unregister_code16(KC_MEDIA_PLAY_PAUSE); break;
        case DOUBLE_SINGLE_TAP: unregister_code16(KC_MEDIA_PLAY_PAUSE); break;
    }
    dance_state[1].step = 0;
}

tap_dance_action_t tap_dance_actions[] = {
        [DANCE_0] = ACTION_TAP_DANCE_FN_ADVANCED(on_dance_0, dance_0_finished, dance_0_reset),
        [DANCE_1] = ACTION_TAP_DANCE_FN_ADVANCED(on_dance_1, dance_1_finished, dance_1_reset),
};
