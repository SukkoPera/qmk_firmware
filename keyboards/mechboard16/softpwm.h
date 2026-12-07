/*
|| @author         Brett Hagman <bhagman@wiring.org.co>
|| @url            http://wiring.org.co/
|| @url            http://roguerobotics.com/
||
|| @description
|| | A Software PWM Library
|| |
|| | Written by Brett Hagman
|| | http://www.roguerobotics.com/
|| | bhagman@roguerobotics.com, bhagman@wiring.org.co
|| |
|| | A Wiring (and Arduino) Library, for Atmel AVR8 bit series microcontrollers,
|| | to produce PWM signals on any arbitrary pin.
|| |
|| | It was originally designed for controlling the brightness of LEDs, but
|| | could be adapted to control servos and other low frequency PWM controlled
|| | devices as well.
|| |
|| | It uses a single hardware timer (Timer 2) on the Atmel microcontroller to
|| | generate up to 20 PWM channels (your mileage may vary).
|| |
|| #
||
|| @license Please see the accompanying LICENSE.txt file for this project.
||
|| @name Software PWM Library
|| @type Library
|| @target Atmel AVR 8 Bit
||
|| @version 1.0.1
||
*/

#pragma once

#define softpwm__VERSION 10000

#include <stdint.h>

#include QMK_KEYBOARD_H

#define SOFTPWM_MAXCHANNELS 20
#define SOFTPWM_PWMDEFAULT 0x00

#define SOFTPWM_NORMAL 0
#define SOFTPWM_INVERTED 1

#define ALL -1

void softpwm_begin(void);
void softpwm_begin_polarity(uint8_t defaultPolarity);
void softpwm_set(pin_t pin, uint8_t value);
void softpwm_set_hard(pin_t pin, uint8_t value, uint8_t hardset);
void softpwm_set_percent(pin_t pin, uint8_t percent);
void softpwm_set_percent_hard(pin_t pin, uint8_t percent, uint8_t hardset);
void softpwm_end(pin_t pin);
void softpwm_set_fade_time(pin_t pin, uint16_t fadeUpTime, uint16_t fadeDownTime);
void softpwm_set_polarity(pin_t pin, uint8_t polarity);
