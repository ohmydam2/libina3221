#include "ina3221.h"

#include "stm32l4xx_hal_i2c.h"

#include "stdint.h"

INA_Error INA_init(INA_Handle *handle, I2C_HandleTypeDef i2cHandle, uint32_t timeout, uint16_t address)
{
    handle->i2cHandle = i2cHandle;
    handle->timeout = timeout;
    return INA_OK;
}

INA_Error INA_writeReg(INA_Handle *handle, uint8_t reg, uint16_t val)
{
    I2C_HandleTypeDef i2cHandle = handle->i2cHandle;
    uint32_t timeout = handle->timeout;
    uint16_t address = (handle->address << 1) | 1;

    uint8_t message[3] = { reg, val >> 8, val & 0xFF };

    int ret = HAL_I2C_Master_Transmit(i2cHandle, address, message, sizeof(message), timeout);
    if (!ret) {
        return INA_ERROR_I2C;
    }

    return INA_OK;
}

INA_Error INA_readReg(INA_Handle *handle, uint8_t reg, uint16_t *val)
{
    I2C_HandleTypeDef i2cHandle = handle->i2cHandle;
    uint32_t timeout = handle->timeout;
    uint16_t address = handle->address << 1;

    uint8_t message[1] = { reg };
    int ret = HAL_I2C_Master_Transmit(i2cHandle, address, message, sizeof(message), timeout);
    if (!ret) {
        return INA_ERROR_I2C;
    }

    uint8_t buf[2] = { 0 };
    ret = HAL_I2C_Master_Receive(i2cHandle, address, buf, sizeof(buf), timeout);
    if (!ret) {
        return INA_ERROR_I2C;
    }

    *val = buf[0] << 8 | buf[1];
    return INA_OK;
}