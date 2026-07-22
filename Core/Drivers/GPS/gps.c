#include "gps.h"
#include "usart.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

static GPS_Data_t current_gps_data = {0};
static char nmea_line_buffer[128];
static uint8_t nmea_line_index = 0;

/* Helper: Convert NMEA DDMM.MMMM format to Decimal Degrees */
static float NMEA_To_DecimalDegrees(const char *str, char dir)
{
    if (!str || strlen(str) < 4) return 0.0f;

    float raw = atof(str);
    int degrees = (int)(raw / 100.0f);
    float minutes = raw - (degrees * 100.0f);
    float dec = (float)degrees + (minutes / 60.0f);

    if (dir == 'S' || dir == 'W') {
        dec = -dec;
    }
    return dec;
}

/* Parse GGA sentence: $GNGGA,time,lat,N/S,lon,E/W,fix,sats,hdop,alt,M,... */
static void GPS_ParseGGA(char *line)
{
    char *token;
    char *rest = line;
    int field = 0;

    char lat_str[16] = {0}, lat_dir = 'N';
    char lon_str[16] = {0}, lon_dir = 'E';

    while ((token = strtok_r(rest, ",", &rest)) != NULL)
    {
        switch (field)
        {
            case 2: strncpy(lat_str, token, sizeof(lat_str)-1); break;
            case 3: lat_dir = token[0]; break;
            case 4: strncpy(lon_str, token, sizeof(lon_str)-1); break;
            case 5: lon_dir = token[0]; break;
            case 6: current_gps_data.fix_quality = (uint8_t)atoi(token); break;
            case 7: current_gps_data.satellites = (uint8_t)atoi(token); break;
            case 8: current_gps_data.hdop = (float)atof(token); break;
            case 9: current_gps_data.altitude = (float)atof(token); break;
            default: break;
        }
        field++;
    }

    if (lat_str[0] && lon_str[0]) {
        current_gps_data.latitude = NMEA_To_DecimalDegrees(lat_str, lat_dir);
        current_gps_data.longitude = NMEA_To_DecimalDegrees(lon_str, lon_dir);
        current_gps_data.updated = true;
    }
}

/* Parse RMC sentence: $GNRMC,time,status,lat,N/S,lon,E/W,speed,course,date,... */
static void GPS_ParseRMC(char *line)
{
    char *token;
    char *rest = line;
    int field = 0;

    while ((token = strtok_r(rest, ",", &rest)) != NULL)
    {
        switch (field)
        {
            case 7: /* Speed in knots -> convert to m/s (1 knot = 0.514444 m/s) */
                current_gps_data.speed_m_s = (float)atof(token) * 0.514444f;
                break;
            case 8: /* Course over ground in degrees */
                current_gps_data.course_deg = (float)atof(token);
                break;
            default: break;
        }
        field++;
    }
}

void GPS_ProcessChar(char c)
{
    if (c == '\r' || c == '\n')
    {
        if (nmea_line_index > 0)
        {
            nmea_line_buffer[nmea_line_index] = '\0';
            if (strncmp(nmea_line_buffer, "$GNGGA", 6) == 0 || strncmp(nmea_line_buffer, "$GPGGA", 6) == 0)
            {
                GPS_ParseGGA(nmea_line_buffer);
            }
            else if (strncmp(nmea_line_buffer, "$GNRMC", 6) == 0 || strncmp(nmea_line_buffer, "$GPRMC", 6) == 0)
            {
                GPS_ParseRMC(nmea_line_buffer);
            }
            nmea_line_index = 0;
        }
    }
    else
    {
        if (nmea_line_index < sizeof(nmea_line_buffer) - 1)
        {
            nmea_line_buffer[nmea_line_index++] = c;
        }
        else
        {
            nmea_line_index = 0; // Buffer overflow reset
        }
    }
}

#define GPS_DMA_BUF_SIZE 256
static uint8_t gps_dma_rx_buf[GPS_DMA_BUF_SIZE];

void GPS_ProcessBuffer(uint8_t *buffer, uint16_t length)
{
    if (!buffer) return;
    for (uint16_t i = 0; i < length; i++)
    {
        GPS_ProcessChar((char)buffer[i]);
    }
}

void GPS_Init(void)
{
    nmea_line_index = 0;
    memset(&current_gps_data, 0, sizeof(current_gps_data));

    /* Start DMA reception to idle line detection */
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, gps_dma_rx_buf, GPS_DMA_BUF_SIZE);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART3)
    {
        GPS_ProcessBuffer(gps_dma_rx_buf, Size);
        /* Restart reception for next frame */
        HAL_UARTEx_ReceiveToIdle_DMA(&huart3, gps_dma_rx_buf, GPS_DMA_BUF_SIZE);
    }
}

void GPS_GetData(GPS_Data_t *data)
{
    if (data)
    {
        *data = current_gps_data;
        current_gps_data.updated = false;
    }
}
