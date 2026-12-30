/*
 * lsm6dsox.h
 *
 *  Created on: Dec 29, 2026
 *      Author: agarc
 */

#ifndef INC_LSM6DSOX_H_
#define INC_LSM6DSOX_H_

#include "stm32l4xx_hal.h"

#define LSM6DSOX_I2C_ADDR        (0x6A << 1)
#define LSM6DSOX_REG_WHO_AM_I    0x0F
#define LSM6DSOX_WHO_AM_I_VALUE  0x6C

typedef struct {
    I2C_HandleTypeDef *hi2c;   // which I2C bus it's on
    uint16_t addr;             // its address on that bus
} lsm6dsox_t;

HAL_StatusTypeDef lsm6dsox_init(lsm6dsox_t *dev, I2C_HandleTypeDef *hi2c);

#endif /* INC_LSM6DSOX_H_ */
