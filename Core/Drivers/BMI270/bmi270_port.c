#include "bmi270_port.h"

#include "spi.h"
#include "gpio.h"
#include "main.h"
#include "spi_driver.h"

#include <string.h>

/*-------------------------------------------------------
 * PORT INITIALIZATION
 *------------------------------------------------------*/

int8_t BMI270_Port_Init(struct bmi2_dev *dev)
{
    dev->read = BMI270_SPI_Read;
    dev->write = BMI270_SPI_Write;
    dev->delay_us = BMI270_DelayUs;

    dev->intf = BMI2_SPI_INTF;
    dev->intf_ptr = NULL;

    /* Bosch recommendation */
    dev->read_write_len = 32;

    /* Use Bosch's internal config blob */
    dev->config_file_ptr = NULL;

    return BMI2_OK;
}

/*-------------------------------------------------------
 * SPI WRITE
 *------------------------------------------------------*/

int8_t BMI270_SPI_Write(uint8_t reg_addr,
                        const uint8_t *reg_data,
                        uint32_t len,
                        void *intf_ptr)
{
    (void)intf_ptr;

    if (len > 63) return BMI2_E_COM_FAIL;

    uint8_t tx[64];

    tx[0] = reg_addr & 0x7F;

    memcpy(&tx[1], reg_data, len);

    HAL_StatusTypeDef status;

    SPI_IMU_Select();

    status = HAL_SPI_Transmit(&hspi1,
                              tx,
                              len + 1,
                              20);

    SPI_IMU_Deselect();

    if (status == HAL_OK)
        return BMI2_OK;

    return BMI2_E_COM_FAIL;
}

/*-------------------------------------------------------
 * SPI READ
 *------------------------------------------------------*/

int8_t BMI270_SPI_Read(uint8_t reg_addr,
                       uint8_t *reg_data,
                       uint32_t len,
                       void *intf_ptr)
{
    (void)intf_ptr;

    if (len > 62) return BMI2_E_COM_FAIL;

    uint8_t tx[64];
    uint8_t rx[64];

    tx[0] = reg_addr | 0x80;
    tx[1] = 0x00;

    memset(&tx[2], 0x00, len);

    HAL_StatusTypeDef status;

    SPI_IMU_Select();

    status = HAL_SPI_TransmitReceive(&hspi1,
                                     tx,
                                     rx,
                                     len + 2,
                                     20);

    SPI_IMU_Deselect();

    if (status != HAL_OK)
        return BMI2_E_COM_FAIL;

    memcpy(reg_data, &rx[2], len);

    return BMI2_OK;
}

/*-------------------------------------------------------
 * DELAY
 *------------------------------------------------------*/

void BMI270_DelayUs(uint32_t period,
                    void *intf_ptr)
{
    (void)intf_ptr;

    if (period == 0)
        return;

    /*
     * Cube HAL only provides millisecond delays.
     * During initialization the BMI270 requests delays
     * of 450 us, 2 ms, etc.
     *
     * Until a microsecond timer is added, round up.
     */

    HAL_Delay((period + 999U) / 1000U);
}
