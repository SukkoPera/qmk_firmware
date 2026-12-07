/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 SukkoPera
 * 
 */

#include "pins.h"

#include QMK_KEYBOARD_H

void keyboard_post_init_kb(void) {
    // These are always outputs
    gpio_set_pin_output(PIN_LED_R);
    gpio_set_pin_output(PIN_LED_G);
    gpio_set_pin_output(PIN_LED_B);

    // This is an open-collector-style output
    gpio_set_pin_input_high(PIN_RESET);

    // Continue with user init
    keyboard_post_init_user();
}
