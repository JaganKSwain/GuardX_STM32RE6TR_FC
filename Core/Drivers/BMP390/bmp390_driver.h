#ifndef BMP390_DRIVER_H
#define BMP390_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define BMP390_I2C_ADDR (0x76) /* or 0x77 */

typedef enum {
    BMP390_OK = 0,
    BMP390_ERROR = 1
} BMP390_Status_t;

typedef struct {
    float temperature;
    float pressure;
    float altitude; /* Computed based on standard sea level pressure */
} BMP390_Data_t;

BMP390_Status_t BMP390_Init(void);
BMP390_Status_t BMP390_ReadSensor(BMP390_Data_t *data);

#ifdef __cplusplus
}
#endif

#endif /* BMP390_DRIVER_H */
