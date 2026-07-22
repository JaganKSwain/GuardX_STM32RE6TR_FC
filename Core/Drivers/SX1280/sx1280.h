#ifndef SX1280_H
#define SX1280_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>

/* SX1280 Opcodes */
#define SX1280_GET_STATUS               0xC0
#define SX1280_WRITE_REGISTER            0x18
#define SX1280_READ_REGISTER             0x19
#define SX1280_WRITE_BUFFER              0x1A
#define SX1280_READ_BUFFER               0x1B
#define SX1280_SET_SLEEP                 0x84
#define SX1280_SET_STANDBY               0x80
#define SX1280_SET_PACKET_TYPE           0x8A
#define SX1280_GET_PACKET_TYPE           0x8B
#define SX1280_SET_RF_FREQUENCY          0x86
#define SX1280_SET_TX_PARAMS             0x8E
#define SX1280_SET_BUFFER_BASE_ADDRESS   0x8F
#define SX1280_SET_MODULATION_PARAMS     0x8B
#define SX1280_SET_PACKET_PARAMS         0x8C
#define SX1280_SET_TX                    0x83
#define SX1280_SET_RX                    0x82

/* Operating Constants */
#define SX1280_STANDBY_RC                0x00
#define SX1280_STANDBY_XOSC              0x01
#define SX1280_PACKET_TYPE_LORA          0x01

/* Driver Status */
typedef enum {
    SX1280_OK = 0,
    SX1280_ERROR = 1,
    SX1280_BUSY_TIMEOUT = 2
} SX1280_Status_t;

/* API Functions */
SX1280_Status_t SX1280_Init(void);
uint8_t SX1280_GetStatus(void);
SX1280_Status_t SX1280_SetStandby(uint8_t standbyConfig);
SX1280_Status_t SX1280_SetPacketType(uint8_t packetType);
SX1280_Status_t SX1280_SetFrequency(uint32_t freqHz);
SX1280_Status_t SX1280_SetTxParams(int8_t power, uint8_t rampTime);
SX1280_Status_t SX1280_SendPacket(uint8_t *payload, uint8_t size);

#ifdef __cplusplus
}
#endif

#endif /* SX1280_H */
