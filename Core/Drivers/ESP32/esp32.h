#ifndef ESP32_H
#define ESP32_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

/* Telemetry Frame Structure for ESP32 Wi-Fi/BT Bridge */
typedef struct __attribute__((packed)) {
    uint8_t sync_header[2];   /* 0xAA, 0x55 */
    float roll;
    float pitch;
    float yaw;
    float altitude;
    float latitude;
    float longitude;
    uint16_t vbat_mv;
    uint8_t armed;
    uint8_t crc;
} ESP32_TelemetryFrame_t;

/* Status Enum */
typedef enum {
    ESP32_OK = 0,
    ESP32_ERROR = 1
} ESP32_Status_t;

/* API Functions */
ESP32_Status_t ESP32_Init(void);
ESP32_Status_t ESP32_SendTelemetry(float roll, float pitch, float yaw, float alt, float lat, float lon, uint16_t vbat, uint8_t armed);
void ESP32_ProcessRxByte(uint8_t byte);

#ifdef __cplusplus
}
#endif

#endif /* ESP32_H */
