#ifndef SPI_BUS_H
#define SPI_BUS_H

#include "main.h"

HAL_StatusTypeDef SPI1_Write(uint8_t *tx, uint16_t size);
HAL_StatusTypeDef SPI1_Read(uint8_t *tx,
                            uint8_t *rx,
                            uint16_t size);

HAL_StatusTypeDef SPI2_Write(uint8_t *tx,
                             uint16_t size);

HAL_StatusTypeDef SPI2_Read(uint8_t *tx,
                            uint8_t *rx,
                            uint16_t size);

#endif
