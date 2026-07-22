#ifndef I2C_DRIVER_H
#define I2C_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

extern I2C_HandleTypeDef hi2c2;

/* Common Status enum for I2C */
typedef enum {
    I2C_OK = 0,
    I2C_ERROR = 1,
    I2C_BUSY = 2,
    I2C_TIMEOUT = 3
} I2C_Status_t;

/* I2C Read/Write Wrapper Functions */
I2C_Status_t I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t length);
I2C_Status_t I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t length);

I2C_Status_t I2C_Write(uint8_t dev_addr, uint8_t *data, uint16_t length);
I2C_Status_t I2C_Read(uint8_t dev_addr, uint8_t *data, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif /* I2C_DRIVER_H */
