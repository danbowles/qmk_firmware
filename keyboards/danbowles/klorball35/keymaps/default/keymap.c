// Copyright 2026 Dan Bowles
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
  _QWERTY = 0,
  _SYM,
  _NAV,
  _SCROLL,
  _MOUSE,
};

#define SPC_SYM LT(_SYM, KC_SPC)
#define ENT_NAV LT(_NAV, KC_ENT)
#define WD_L LGUI(LCTL(KC_LEFT))
#define WD_R LGUI(LCTL(KC_RIGHT))
#define MO_ADJ MO(_ADJUST)

#define TAB_MSE LT(_MOUSE, KC_TAB)

#define G_A MT(MOD_LGUI, KC_A)
#define A_S MT(MOD_LALT, KC_S)
#define C_D MT(MOD_LCTL, KC_D)
#define S_F MT(MOD_LSFT, KC_F)

#define ESC_SCR LT(_SCROLL, KC_ESC)
#define M_SCR LT(_SCROLL, KC_M)

#define S_J   MT(MOD_RSFT, KC_J)
#define C_K   MT(MOD_LCTL, KC_K)
#define A_L   MT(MOD_LALT, KC_L)
#define G_SC  MT(MOD_LGUI, KC_SEMICOLON)

#define SCROLL_DIVISOR 8

static int16_t scroll_h;
static int16_t scroll_v;

static int8_t scroll_step(int16_t *accum) {
    int16_t step = *accum / SCROLL_DIVISOR;

    if (step > 127) {
        step = 127;
    } else if (step < -127) {
        step = -127;
    }

    *accum -= step * SCROLL_DIVISOR;
    return (int8_t)step;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
      KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,                          KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
      G_A ,     A_S,      C_D,      S_F,      KC_G,                          KC_H,     S_J,      C_K,      A_L,      G_SC,
      KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                          KC_N,     M_SCR,    KC_COMM,  KC_DOT,   KC_SLSH,
                          ESC_SCR,  TAB_MSE,  SPC_SYM,          ENT_NAV,  KC_BSPC
    ),

    [_SYM] = LAYOUT(
      KC_1,     KC_2,     KC_3,     KC_4,     KC_5,                          KC_6,     KC_7,     KC_8,     KC_9,     KC_0,
      KC_GRV,   _______,  _______,  _______,  _______,                       KC_EQL,   KC_LBRC,  KC_RBRC,  KC_MINS,  KC_QUOT,
      _______,  _______,  _______,  _______,  _______,                       _______,  _______,  _______,  _______,  KC_BSLS,
                          _______,  _______,  _______,                       _______,  _______
    ),

    [_NAV] = LAYOUT(
      _______,  _______,  _______,  _______,  _______,                       _______,  KC_HOME,  _______,  KC_END,   _______,
      _______,  _______,  _______,  _______,  _______,                       KC_LEFT,  KC_DOWN,  KC_UP,    KC_RIGHT, _______,
      _______,  _______,  _______,  _______,  _______,                       _______,  WD_L,     WD_R,     _______,  _______,
                          _______,  _______,  _______,                       _______,  _______
    ),

    [_SCROLL] = LAYOUT(
      _______,  _______,  _______,  _______,  _______,                       _______,  _______,  _______,  _______,  _______,
      _______,  _______,  _______,  _______,  _______,                       _______,  MS_BTN1,  MS_BTN3,  MS_BTN2,  _______,
      _______,  _______,  _______,  _______,  _______,                       _______,  _______,  _______,  _______,  _______,
                          _______,  _______,  _______,                       _______,  _______
    ),

    [_MOUSE] = LAYOUT(
      _______,  _______,  _______,  _______,  _______,                       _______,  _______,  _______,  _______,  _______,
      _______,  _______,  _______,  _______,  _______,                       _______,  MS_BTN1,  MS_BTN3,  MS_BTN2,  _______,
      _______,  _______,  _______,  _______,  _______,                       _______,  _______,  _______,  _______,  _______,
                          _______,  _______,  _______,                       _______,  _______
    )
};

void pointing_device_init_user(void) {
    set_auto_mouse_layer(_MOUSE);
    set_auto_mouse_enable(true);
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (layer_state_is(_SCROLL)) {
        scroll_h += mouse_report.x;
        scroll_v += mouse_report.y;

        mouse_report.h = scroll_step(&scroll_h);
        mouse_report.v = -scroll_step(&scroll_v);
        mouse_report.x = 0;
        mouse_report.y = 0;
    } else {
        scroll_h = 0;
        scroll_v = 0;
    }

    return mouse_report;
}
