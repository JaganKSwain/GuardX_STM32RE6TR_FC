#include "spi_driver.h"
#include "gpio.h"
#include "spi.h"

/*--------------------------------------------------------------------
 * IMU Chip Select
 *-------------------------------------------------------------------*/

void SPI_IMU_Select(void)
{
    HAL_GPIO_WritePin(IMU_SP1_NSS_GPIO_Port, IMU_SP1_NSS_Pin, GPIO_PIN_RESET);
}

void SPI_IMU_Deselect(void)
{
    HAL_GPIO_WritePin(IMU_SP1_NSS_GPIO_Port, IMU_SP1_NSS_Pin, GPIO_PIN_SET);
}

/*--------------------------------------------------------------------
 * Write Single Register
 *-------------------------------------------------------------------*/

HAL_StatusTypeDef SPI_WriteReg(uint8_t reg, uint8_t data)
{
    uint8_t tx[2];

    reg &= 0x7F;          // Write operation
    tx[0] = reg;
    tx[1] = data;

    SPI_IMU_Select();

    HAL_StatusTypeDef status =
        HAL_SPI_Transmit(&hspi1, tx, 2, 20);

    SPI_IMU_Deselect();

    return status;
}

/*--------------------------------------------------------------------
 * Read Single Register
 *-------------------------------------------------------------------*/

HAL_StatusTypeDef SPI_ReadReg(uint8_t reg, uint8_t *data)
{
    HAL_StatusTypeDef status;

    uint8_t tx[3];
    uint8_t rx[3];

    tx[0] = reg | 0x80;   // Read command
    tx[1] = 0x00;         // Dummy byte
    tx[2] = 0x00;         // Clock out register data

    SPI_IMU_Select();

    status = HAL_SPI_TransmitReceive(
                &hspi1,
                tx,
                rx,
                3,
                20);

    SPI_IMU_Deselect();

    if (status == HAL_OK)
    {
        *data = rx[2];
    }

    return status;
}

/*--------------------------------------------------------------------
 * Write Buffer
 *-------------------------------------------------------------------*/

HAL_StatusTypeDef SPI_WriteBuffer(uint8_t reg,
                                  uint8_t *buffer,
                                  uint16_t length)
{
    HAL_StatusTypeDef status;

    reg &= 0x7F;      // Ensure write operation

    SPI_IMU_Select();

    status = HAL_SPI_Transmit(
                &hspi1,
                &reg,
                1,
                20);

    if (status == HAL_OK)
    {
        status = HAL_SPI_Transmit(
                    &hspi1,
                    buffer,
                    length,
                    20);
    }

    SPI_IMU_Deselect();

    return status;
}

/*--------------------------------------------------------------------
 * Read Buffer
 *-------------------------------------------------------------------*/

HAL_StatusTypeDef SPI_ReadBuffer(uint8_t reg,
                                 uint8_t *buffer,
                                 uint16_t length)
{
    HAL_StatusTypeDef status;

    reg |= 0x80;      // Read operation

    SPI_IMU_Select();

    status = HAL_SPI_Transmit(
                &hspi1,
                &reg,
                1,
                20);

    if (status == HAL_OK)
    {
        uint8_t dummy = 0x00;

        for (uint16_t i = 0; i < length; i++)
        {
            status = HAL_SPI_TransmitReceive(
                        &hspi1,
                        &dummy,
                        &buffer[i],
                        1,
                        20);

            if (status != HAL_OK)
            {
                break;
            }
        }
    }

    SPI_IMU_Deselect();

    return status;
}

/*--------------------------------------------------------------------
 * SPI2 (LoRa & VTX) Chip Select Functions
 *-------------------------------------------------------------------*/

void SPI_LoRa_Select(void)
{
    HAL_GPIO_WritePin(LoRa_NSS_GPIO_Port, LoRa_NSS_Pin, GPIO_PIN_RESET);
}

void SPI_LoRa_Deselect(void)
{
    HAL_GPIO_WritePin(LoRa_NSS_GPIO_Port, LoRa_NSS_Pin, GPIO_PIN_SET);
}

void SPI_VTX_Select(void)
{
    HAL_GPIO_WritePin(VTX_NSS_GPIO_Port, VTX_NSS_Pin, GPIO_PIN_RESET);
}

void SPI_VTX_Deselect(void)
{
    HAL_GPIO_WritePin(VTX_NSS_GPIO_Port, VTX_NSS_Pin, GPIO_PIN_SET);
}

/*--------------------------------------------------------------------
 * SPI2 Transfer Functions
 *-------------------------------------------------------------------*/

HAL_StatusTypeDef SPI2_Transmit(uint8_t *tx_data, uint16_t length)
{
    return HAL_SPI_Transmit(&hspi2, tx_data, length, 20);
}

HAL_StatusTypeDef SPI2_Receive(uint8_t *rx_data, uint16_t length)
{
    return HAL_SPI_Receive(&hspi2, rx_data, length, 20);
}

HAL_StatusTypeDef SPI2_TransmitReceive(uint8_t *tx_data, uint8_t *rx_data, uint16_t length)
{
    return HAL_SPI_TransmitReceive(&hspi2, tx_data, rx_data, length, 20);
}

