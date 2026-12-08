/* Arduino DigitalIO Library
 * Copyright (C) 2013 by William Greiman
 *
 * This file is part of the Arduino DigitalIO Library
 *
 * This Library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This Library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with the Arduino DigitalIO Library.  If not, see
 * <http://www.gnu.org/licenses/>.
 */

#ifndef SOFT_I2C_MASTER_H
#define SOFT_I2C_MASTER_H

/**
 * @file
 * @brief AVR Software I2C library
 *
 * @defgroup softI2C Software I2C
 * @details  Software Two Wire Interface library.
 * @{
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <util/delay_basic.h>

/**
 * @defgroup twoWire I2C constants
 * @details  Two Wire Interface library.
 * @{
 */

/** Option argument for transfer() of transferContinue() to continue a
   an I2C operation. */
static const uint8_t I2C_CONTINUE =  0;

/** Option argument for transfer() of transferContinue() to end a
    transfer with a STOP condition */
static const uint8_t I2C_STOP      = 1;

/** Option argument for transfer() of transferContinue() to end a
    transfer with a repeated START condition */
static const uint8_t I2C_REP_START = 2;

/** Set I2C bus speed to 100 kHz. Used by TwiMaster class. */
static const uint8_t I2C_100KHZ    = 0;

/** Set I2C bus speed to 400 kHz. Used by TwiMaster class. */
static const uint8_t I2C_400KHZ    = 1;

/** Bit to OR with address for a read operation. */
static const uint8_t I2C_READ = 1;

/** Bit to OR with address for write operation. */
static const uint8_t I2C_WRITE = 0;

/** Disable internal pull-ups on SDA and SCL. Used by TwiMaster class. */
static const uint8_t I2C_NO_PULLUPS = 0;

/** Enable internal pull-ups on SDA and SCL. Used by TwiMaster class. */
static const uint8_t I2C_INTERNAL_PULLUPS = 1;

/** @} */

//------------------------------------------------------------------------------
// State codes.

/** Stop condition transmitted. */
static const uint8_t STATE_STOP = 0;

/** Repeated start condition transmitted. */
static const uint8_t STATE_REP_START = 1;

/** Read data transfer active. */
static const uint8_t STATE_RX_DATA = 2;

/** Write data transfer active. */
static const uint8_t STATE_TX_DATA = 3;

/** Slave address plus read bit transmitted, NACK received. */
static const uint8_t STATE_RX_ADDR_NACK = 4;

/** Slave address plus write bit transmitted, NACK received. */
static const uint8_t STATE_TX_ADDR_NACK = 5;
/** Data byte transmitted, NACK received. */
static const uint8_t STATE_TX_DATA_NACK = 6;

void i2c_begin(void);

bool i2c_transfer(uint8_t addressRW, void *buf, size_t nbyte);
bool i2c_transfer_opts(uint8_t addressRW, void *buf, size_t nbyte, uint8_t option);

bool i2c_transferContinue(void *buf, size_t nbyte);
bool i2c_transferContinue_opts(void *buf, size_t nbyte, uint8_t option);

#endif  // SOFT_I2C_MASTER_H
/** @} */

