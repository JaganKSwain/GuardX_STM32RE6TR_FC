#ifndef GPS_H
#define GPS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

/* GPS Data Structure */
typedef struct {
    float latitude;           /* Degrees (decimal) */
    float longitude;          /* Degrees (decimal) */
    float altitude;           /* Meters above sea level */
    float speed_m_s;          /* Ground speed in meters/second */
    float course_deg;         /* Course over ground in degrees */
    uint8_t fix_quality;      /* 0=Invalid, 1=GPS fix, 2=DGPS fix */
    uint8_t satellites;       /* Number of satellites in use */
    float hdop;               /* Horizontal dilution of precision */
    bool updated;             /* True when fresh position data parsed */
} GPS_Data_t;

/* API Functions */
void GPS_Init(void);
void GPS_ProcessChar(char c);
void GPS_ProcessBuffer(uint8_t *buffer, uint16_t length);
void GPS_GetData(GPS_Data_t *data);

#ifdef __cplusplus
}
#endif

#endif /* GPS_H */
