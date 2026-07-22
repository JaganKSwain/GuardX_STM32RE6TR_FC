#include "i2c_driver.h"
#include "i2c.h"

I2C_Status_t I2C_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t length)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(&hi2c2, (dev_addr << 1), reg_addr, I2C_MEMADD_SIZE_8BIT, data, length, 20);
    return (status == HAL_OK) ? I2C_OK : I2C_ERROR;
}

I2C_Status_t I2C_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t length)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c2, (dev_addr << 1), reg_addr, I2C_MEMADD_SIZE_8BIT, data, length, 20);
    return (status == HAL_OK) ? I2C_OK : I2C_ERROR;
}

I2C_Status_t I2C_Write(uint8_t dev_addr, uint8_t *data, uint16_t length)
{
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(&hi2c2, (dev_addr << 1), data, length, 20);
    return (status == HAL_OK) ? I2C_OK : I2C_ERROR;
}

I2C_Status_t I2C_Read(uint8_t dev_addr, uint8_t *data, uint16_t length)
{
    HAL_StatusTypeDef status = HAL_I2C_Master_Receive(&hi2c2, (dev_addr << 1), data, length, 20);
    return (status == HAL_OK) ? I2C_OK : I2C_ERROR;
}
