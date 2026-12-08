/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 SukkoPera
 * 
 */

#pragma once

#include QMK_KEYBOARD_H

static const pin_t PIN_RESET = C6;
static const pin_t PIN_ROMSWITCH = E6;

static const pin_t PIN_LED_R = F0;
static const pin_t PIN_LED_G = F1;
static const pin_t PIN_LED_B = F4;

// Simil-SPI bus for controlling the MAX7221 chip
static const pin_t PIN_SPI_SS = F5;
static const pin_t PIN_SPI_MOSI = F6;
static const pin_t PIN_SPI_SCK = F7;

// Soft-i2c bus for controlling the Si5351 clock generator
static const pin_t PIN_SOFT_I2C_SDA = E2;
static const pin_t PIN_SOFT_I2C_SCL = C7;
