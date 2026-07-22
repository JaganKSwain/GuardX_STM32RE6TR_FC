#ifndef RTC6705_H
#define RTC6705_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>

/* FPV Bands */
typedef enum {
    VTX_BAND_A = 0,
    VTX_BAND_B = 1,
    VTX_BAND_E = 2,
    VTX_BAND_F = 3,
    VTX_BAND_R = 4,
    VTX_BAND_MAX
} VTX_Band_t;

/* Status Enum */
typedef enum {
    RTC6705_OK = 0,
    RTC6705_ERROR = 1
} RTC6705_Status_t;

/* API Functions */
RTC6705_Status_t RTC6705_Init(void);
RTC6705_Status_t RTC6705_SetFrequency(uint16_t freqMhz);
RTC6705_Status_t RTC6705_SetBandChannel(VTX_Band_t band, uint8_t channel);
RTC6705_Status_t RTC6705_SetPowerMute(uint8_t mute);

#ifdef __cplusplus
}
#endif

#endif /* RTC6705_H */
