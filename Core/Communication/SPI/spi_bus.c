#include "spi_bus.h"
#include "spi.h"

HAL_StatusTypeDef SPI1_Write(uint8_t *tx, uint16_t size)
{
    return HAL_SPI_Transmit(&hspi1, tx, size, 20);
}

HAL_StatusTypeDef SPI1_Read(uint8_t *tx,
                            uint8_t *rx,
                            uint16_t size)
{
    return HAL_SPI_TransmitReceive(&hspi1,
                                   tx,
                                   rx,
                                   size,
                                   20);
}

HAL_StatusTypeDef SPI2_Write(uint8_t *tx,
                             uint16_t size)
{
    return HAL_SPI_Transmit(&hspi2,
                            tx,
                            size,
                            20);
}

HAL_StatusTypeDef SPI2_Read(uint8_t *tx,
                            uint8_t *rx,
                            uint16_t size)
{
    return HAL_SPI_TransmitReceive(&hspi2,
                                   tx,
                                   rx,
                                   size,
                                   20);
}
