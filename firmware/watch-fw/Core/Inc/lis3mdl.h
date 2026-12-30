/*
 * lis3mdl.h
 *
 *  Created on: Dec 29, 2026
 *      Author: agarc
 */

#ifndef INC_LIS3MDL_H_
#define INC_LIS3MDL_H_

#include "stm32l4xx_hal.h"

#define LIS3MDL_I2C_ADDR        (0x1E << 1)
#define LIS3MDL_REG_WHO_AM_I    0x0F
#define LIS3MDL_WHO_AM_I_VALUE  0x3D

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint16_t addr;
} lis3mdl_t;

HAL_StatusTypeDef lis3mdl_init(lis3mdl_t *dev, I2C_HandleTypeDef *hi2c);

#endif /* INC_LIS3MDL_H_ */
