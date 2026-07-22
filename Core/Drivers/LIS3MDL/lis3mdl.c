#include "lis3mdl.h"
#include "i2c_driver.h"

/* Initialization */
LIS3MDL_Status_t LIS3MDL_Init(void)
{
    uint8_t chip_id = 0;
    
    /* Wait for I2C to be ready */
    HAL_Delay(10);

    if (I2C_ReadReg(LIS3MDL_I2C_ADDR, LIS3MDL_WHO_AM_I, &chip_id, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    if (chip_id != LIS3MDL_CHIP_ID)
    {
        /* Try alternate I2C address 0x1E just in case? Or return error */
        return LIS3MDL_ERROR_CHIP_ID;
    }

    /* CTRL_REG1: Ultra-high performance mode on X/Y, 40Hz ODR, FAST_ODR=0, TEMP_EN=0 */
    uint8_t ctrl1 = 0x78; // UHP mode (OM=11), 40Hz ODR (DO=110)
    if (I2C_WriteReg(LIS3MDL_I2C_ADDR, LIS3MDL_CTRL_REG1, &ctrl1, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    /* CTRL_REG2: +/- 4 gauss full scale */
    uint8_t ctrl2 = 0x00;
    if (I2C_WriteReg(LIS3MDL_I2C_ADDR, LIS3MDL_CTRL_REG2, &ctrl2, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    /* CTRL_REG3: Continuous-conversion mode */
    uint8_t ctrl3 = 0x00;
    if (I2C_WriteReg(LIS3MDL_I2C_ADDR, LIS3MDL_CTRL_REG3, &ctrl3, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    /* CTRL_REG4: Ultra-high performance mode on Z, LSB at lower address */
    uint8_t ctrl4 = 0x0C;
    if (I2C_WriteReg(LIS3MDL_I2C_ADDR, LIS3MDL_CTRL_REG4, &ctrl4, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    /* CTRL_REG5: Block Data Update (BDU) enabled */
    uint8_t ctrl5 = 0x40;
    if (I2C_WriteReg(LIS3MDL_I2C_ADDR, LIS3MDL_CTRL_REG5, &ctrl5, 1) != I2C_OK)
        return LIS3MDL_ERROR;

    return LIS3MDL_OK;
}

/* Read Data */
LIS3MDL_Status_t LIS3MDL_ReadData(LIS3MDL_Data_t *data)
{
    uint8_t buffer[6];

    /* Note: MSB of register address must be set to 1 for multi-byte I2C read on LIS3MDL */
    if (I2C_ReadReg(LIS3MDL_I2C_ADDR, LIS3MDL_OUT_X_L | 0x80, buffer, 6) != I2C_OK)
        return LIS3MDL_ERROR;

    data->x = (int16_t)((buffer[1] << 8) | buffer[0]);
    data->y = (int16_t)((buffer[3] << 8) | buffer[2]);
    data->z = (int16_t)((buffer[5] << 8) | buffer[4]);

    /* Sensitivity for +/- 4 gauss scale is 6842 LSB/gauss */
    data->mx = (float)data->x / 6842.0f;
    data->my = (float)data->y / 6842.0f;
    data->mz = (float)data->z / 6842.0f;

    return LIS3MDL_OK;
}
