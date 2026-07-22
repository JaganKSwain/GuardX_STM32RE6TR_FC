#ifndef SPI_DRIVER_H
#define SPI_DRIVER_H
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ----------------------------------------------------------*/
#include "main.h"
#include <stdint.h>

/* External SPI Handles ----------------------------------------------*/
extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;

/* SPI1 (IMU) Chip Select --------------------------------------------*/
void SPI_IMU_Select(void);
void SPI_IMU_Deselect(void);

/* SPI2 (LoRa & VTX) Chip Select -------------------------------------*/
void SPI_LoRa_Select(void);
void SPI_LoRa_Deselect(void);
void SPI_VTX_Select(void);
void SPI_VTX_Deselect(void);

/* SPI1 Basic Functions ----------------------------------------------*/
HAL_StatusTypeDef SPI_WriteReg(uint8_t reg, uint8_t data);
HAL_StatusTypeDef SPI_ReadReg(uint8_t reg, uint8_t *data);

HAL_StatusTypeDef SPI_WriteBuffer(uint8_t reg,
                                  uint8_t *buffer,
                                  uint16_t length);

HAL_StatusTypeDef SPI_ReadBuffer(uint8_t reg,
                                 uint8_t *buffer,
                                 uint16_t length);

/* SPI2 Transfer Functions -------------------------------------------*/
HAL_StatusTypeDef SPI2_Transmit(uint8_t *tx_data, uint16_t length);
HAL_StatusTypeDef SPI2_Receive(uint8_t *rx_data, uint16_t length);
HAL_StatusTypeDef SPI2_TransmitReceive(uint8_t *tx_data, uint8_t *rx_data, uint16_t length);

#ifdef __cplusplus
}
#endif
#endif /* SPI_DRIVER_H */

