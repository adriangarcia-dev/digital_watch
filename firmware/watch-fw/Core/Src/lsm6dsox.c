/*
 * lsm6dsox.c
 *
 *  Created on: Dec 29, 2026
 *      Author: agarc
 */

#include "lsm6dsox.h"

/* Helper: read one register. 'static' = only this file can use it; can't be accidentally called my main.c. */
static HAL_StatusTypeDef read_reg(lsm6dsox_t *dev, uint8_t reg, uint8_t *value) {
    return HAL_I2C_Mem_Read(dev->hi2c, dev->addr, reg,
                            I2C_MEMADD_SIZE_8BIT, value, 1, 100);
}

HAL_StatusTypeDef lsm6dsox_init(lsm6dsox_t *dev, I2C_HandleTypeDef *hi2c) {
    dev->hi2c = hi2c;
    dev->addr = LSM6DSOX_I2C_ADDR;

    uint8_t id;
    if (read_reg(dev, LSM6DSOX_REG_WHO_AM_I, &id) != HAL_OK)
        return HAL_ERROR;            // chip didn't answer

    if (id != LSM6DSOX_WHO_AM_I_VALUE)
        return HAL_ERROR;            // answered, but it's the wrong chip

    return HAL_OK;
}

