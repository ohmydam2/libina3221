#ifndef INA_3221_H
#define INA_3221_H

#include "stdint.h"
#include "stm32l4xx_hal_i2c.h"

#define INA_REG_CONFIGURE        (0x00) // read and write
#define INA_REG_CHAN_1_SHUNT     (0x01) // only read
#define INA_REG_CHAN_1_BUS       (0x02) // only read
#define INA_REG_CHAN_2_SHUNT     (0x03) // only read
#define INA_REG_CHAN_2_BUS       (0x04) // only read
#define INA_REG_CHAN_3_SHUNT     (0x05) // only read
#define INA_REG_CHAN_3_BUS       (0x06) // only read
#define INA_REG_CHAN_1_CRIT_LIM  (0x07) // read and write
#define INA_REG_CHAN_1_WARN_LIM  (0x08) // read and write 
#define INA_REG_CHAN_2_CRIT_LIM  (0x09) // read and write 
#define INA_REG_CHAN_2_WARN_LIM  (0x0A) // read and write 
#define INA_REG_CHAN_3_CRIT_LIM  (0x0B) // read and write 
#define INA_REG_CHAN_3_WARN_LIM  (0x0C) // read and write 
#define INA_REG_SHUNT_SUM        (0x0D) // only read
#define INA_REG_SHUNT_SUM_LIM    (0x0E) // read and write
#define INA_REG_MASK_ENABLE      (0x0F) // read and write 
#define INA_REG_PV_UPPER_LIM     (0x10) // read and write
#define INA_REG_PV_LOWER_LIM     (0x11) // read and write
#define INA_REG_MANUFAC_ID       (0xFE) // only read 
#define INA_REG_DIE_ID           (0xFF) // only 
   
#define INA_CONFIG_RST_OFF                    (0x00)
#define INA_CONFIG_RST_ON                     (0x01)
#define INA_CONFIG_CHAN_1                     (0x04)
#define INA_CONFIG_CHAN_2                     (0x02)
#define INA_CONFIG_CHAN_3                     (0x01)
#define INA_CONFIG_TIME_140US                 (0x00)
#define INA_CONFIG_TIME_204US                 (0x01)
#define INA_CONFIG_TIME_332US                 (0x02)
#define INA_CONFIG_TIME_588US                 (0x03)
#define INA_CONFIG_TIME_1100US                (0x04)
#define INA_CONFIG_TIME_2116US                (0x05)
#define INA_CONFIG_TIME_4156US                (0x06)
#define INA_CONFIG_TIME_8244US                (0x07)
#define INA_CONFIG_MODE_POWER_DOWN            (0x00)
#define INA_CONFIG_MODE_SHUNT_SINGLE_SHOT     (0x01)
#define INA_CONFIG_MODE_BUS_SINGLE_SHOT       (0x02)
#define INA_CONFIG_MODE_SHUNT_BUS_SINGLE_SHOT (0x03)
#define INA_CONFIG_MODE_SHUNT_CONT            (0x05)
#define INA_CONFIG_MODE_BUS_CONT              (0x06)
#define INA_CONFIG_MODE_SHUNT_BUS_CONT        (0x07)

#define INA_ADDR_GND (0x40)
#define INA_ADDR_VS  (0x41)
#define INA_ADDR_SDA (0x42)
#define INA_ADDR_SCL (0x43)

typedef enum INA_Error {
    INA_OK = 0,
    INA_ERROR_I2C,
} INA_Error;

typedef struct INA_Config {
    uint16_t reset: 1;
    uint16_t channels: 3;
    uint16_t average: 3;
    uint16_t busTime: 3;
    uint16_t shuntTime: 3;
    uint16_t mode: 3;
} INA_Config;

typedef struct INA_Handle {
    I2C_HandleTypeDef i2cHandle;
    uint32_t timeout;
    uint16_t address;
} INA_Handle;

INA_Error INA_init(INA_Handle *handle, I2C_HandleTypeDef i2cHandle, uint32_t timeout, uint16_t address);
INA_Error INA_writeReg(INA_Handle *handle, uint8_t reg, uint16_t val);
INA_Error INA_readReg(INA_Handle *handle, uint8_t reg, uint16_t *val);

#endif // INA_3221_H