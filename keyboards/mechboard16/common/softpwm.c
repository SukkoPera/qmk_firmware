/*
|| @author         Brett Hagman <bhagman@wiring.org.co>
|| @contribution   Paul Stoffregen (paul at pjrc dot com)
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
|| @notes
|| | Minor modification by Paul Stoffregen to support different timers.
|| |
|| #
||
|| @name Software PWM Library
|| @type Library
|| @target Atmel AVR 8 Bit
||
|| @version 1.0.1
||
*/

#include <avr/io.h>
#include <avr/interrupt.h>

#include "softpwm.h"

// allow certain chips to use different timers
#if defined(__AVR_ATmega32U4__)
#define USE_TIMER4_HS
#else
#define USE_TIMER2
#endif

// for each timer, these macros define how to actually use it
#if defined(USE_TIMER2)
#define SOFTPWM_TIMER_INTERRUPT    TIMER2_COMPA_vect
#define SOFTPWM_TIMER_SET(val)     (TCNT2 = (val))
#define SOFTPWM_TIMER_INIT(ocr) ({\
	TIFR2 = (1 << TOV2);    /* clear interrupt flag */ \
	TCCR2B = (1 << CS21);   /* start timer (ck/8 prescalar) */ \
	TCCR2A = (1 << WGM21);  /* CTC mode */ \
	OCR2A = (ocr);          /* We want to have at least 30Hz or else it gets choppy */ \
	TIMSK2 = (1 << OCIE2A); /* enable timer2 output compare match interrupt */ \
})
#elif defined(USE_TIMER4_HS)
#define SOFTPWM_TIMER_INTERRUPT    TIMER4_COMPA_vect
#define SOFTPWM_TIMER_SET(val)     (TCNT4 = (val))
#define SOFTPWM_TIMER_INIT(ocr) ({\
	TCCR4A = 0; \
	TCCR4B = 0x04; /* CTC Mode */\
	TCCR4C = 0; \
	TCCR4D  = 0; \
	TCCR4E  = 0; \
	OCR4C  = 0; \
	OCR4C  = (ocr); \
	TIMSK4  = (1 << OCIE4A); \
})
#endif


#define SOFTPWM_FREQ 100UL
#define SOFTPWM_OCR (F_CPU/(8UL*256UL*SOFTPWM_FREQ))

volatile uint8_t _isr_softcount = 0xff;

typedef struct {
	// hardware I/O port and pin for this channel
	bool used;
	pin_t pin;
	uint8_t pwmvalue;
	uint8_t checkval;
} softPWMChannel;

softPWMChannel _softpwm_channels[SOFTPWM_MAXCHANNELS];


// Here is the meat and gravy
ISR(SOFTPWM_TIMER_INTERRUPT) {
	uint8_t i;

	if(++_isr_softcount == 0) {
		// set all channels high - let's start again
		// and accept new checkvals
		for (i = 0; i < SOFTPWM_MAXCHANNELS; i++) {
			_softpwm_channels[i].checkval = _softpwm_channels[i].pwmvalue;

			// now set the pin high (if not 0)
			if (_softpwm_channels[i].checkval > 0)  // don't set if checkval == 0
			{
				gpio_write_pin_high(_softpwm_channels[i].pin);
			}
		}
	}

	for (i = 0; i < SOFTPWM_MAXCHANNELS; i++) {
		if (_softpwm_channels[i].used) {  // if it's a valid pin
			if (_softpwm_channels[i].checkval == _isr_softcount) { // if we have hit the width
				 // turn off the channel
				 gpio_write_pin_low(_softpwm_channels[i].pin);
			}
		}
	}
}

void softpwm_begin() {
	// We can tweak the number of PWM period by changing the prescalar
	// and the OCR - we'll default to ck/8 (CS21 set) and OCR=128.
	// This gives 1024 cycles between interrupts.  And the ISR consumes ~200 cycles, so
	// we are looking at about 20 - 30% of CPU time spent in the ISR.
	// At these settings on a 16 MHz part, we will get a PWM period of
	// approximately 60Hz (~16ms).

	uint8_t i;
	SOFTPWM_TIMER_INIT(SOFTPWM_OCR);

	for (i = 0; i < SOFTPWM_MAXCHANNELS; i++) {
		_softpwm_channels[i].used = false;
		_softpwm_channels[i].pin = -1;
	}
}

void softpwm_set_percent(pin_t pin, uint8_t percent) {
	softpwm_set_percent_hard(pin, percent, false);
}

void softpwm_set_percent_hard(pin_t pin, uint8_t percent, bool hardset) {
	softpwm_set_hard(pin, ((uint16_t)percent * 255) / 100, hardset);
}


void softpwm_set(pin_t pin, uint8_t value) {
	softpwm_set_hard(pin, value, false);
}

void softpwm_set_hard(pin_t pin, uint8_t value, bool hardset) {
	int8_t firstfree = -1;  // first free index
	uint8_t i;

	if (hardset) {
		SOFTPWM_TIMER_SET(0);
		_isr_softcount = 0xff;
	}

	// If the pin isn't already set, add it
	for (i = 0; i < SOFTPWM_MAXCHANNELS; i++) {
		if (_softpwm_channels[i].used && _softpwm_channels[i].pin == pin) {
			// set the pin (and exit, if individual pin)
			_softpwm_channels[i].pwmvalue = value;

			// we've set the individual pin
			return;
		}

		// get the first free pin if available
		if (firstfree < 0 && !_softpwm_channels[i].used) {
			firstfree = i;
		}
	}

	if (pin >= 0 && firstfree >= 0) {
		// we have a free pin we can use
		_softpwm_channels[firstfree].used = true;
		_softpwm_channels[firstfree].pin = pin;
		_softpwm_channels[firstfree].pwmvalue = value;
//    _softpwm_channels[firstfree].checkval = 0;

		// now prepare the pin for output
		// turn it off to start (no glitch)
		gpio_write_pin_low(pin);
		gpio_set_pin_output(pin);
	}
}

void softpwm_end(pin_t pin) {
	uint8_t i;

	for (i = 0; i < SOFTPWM_MAXCHANNELS; i++) {
		if (_softpwm_channels[i].used && _softpwm_channels[i].pin == pin) {
			// now disable the pin (put it into INPUT mode)
			gpio_write_pin_low(_softpwm_channels[i].pin);
			gpio_set_pin_input(_softpwm_channels[i].pin);

			// remove the pin
			 _softpwm_channels[i].used = false;
			 _softpwm_channels[i].pin = -1;
		}
	}
}
