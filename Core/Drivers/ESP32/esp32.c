#include "esp32.h"
#include "usart.h"
#include <string.h>

static uint8_t ESP32_CalculateCRC(uint8_t *data, uint16_t length)
{
    uint8_t crc = 0x00;
    for (uint16_t i = 0; i < length; i++)
    {
        crc ^= data[i];
    }
    return crc;
}

ESP32_Status_t ESP32_Init(void)
{
    /* USART2 is initialized in main.c via MX_USART2_UART_Init() */
    return ESP32_OK;
}

ESP32_Status_t ESP32_SendTelemetry(float roll, float pitch, float yaw, float alt, float lat, float lon, uint16_t vbat, uint8_t armed)
{
    ESP32_TelemetryFrame_t frame;
    frame.sync_header[0] = 0xAA;
    frame.sync_header[1] = 0x55;
    frame.roll = roll;
    frame.pitch = pitch;
    frame.yaw = yaw;
    frame.altitude = alt;
    frame.latitude = lat;
    frame.longitude = lon;
    frame.vbat_mv = vbat;
    frame.armed = armed;
    frame.crc = ESP32_CalculateCRC((uint8_t*)&frame, sizeof(frame) - 1);

    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart2, (uint8_t*)&frame, sizeof(frame), 50);
    return (status == HAL_OK) ? ESP32_OK : ESP32_ERROR;
}

void ESP32_ProcessRxByte(uint8_t byte)
{
    /* Receive incoming commands from ESP32 (e.g. Wi-Fi config, parameter change) */
    (void)byte;
}
