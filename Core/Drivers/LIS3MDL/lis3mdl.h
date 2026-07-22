#ifndef LIS3MDL_H
#define LIS3MDL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* LIS3MDL I2C Address (7-bit)
 * SDO connected to GND = 0x1C
 * SDO connected to VDD = 0x1E
 */
#define LIS3MDL_I2C_ADDR 0x1C

/* Register Map */
#define LIS3MDL_WHO_AM_I   0x0F
#define LIS3MDL_CTRL_REG1  0x20
#define LIS3MDL_CTRL_REG2  0x21
#define LIS3MDL_CTRL_REG3  0x22
#define LIS3MDL_CTRL_REG4  0x23
#define LIS3MDL_CTRL_REG5  0x24
#define LIS3MDL_STATUS_REG 0x27
#define LIS3MDL_OUT_X_L    0x28
#define LIS3MDL_OUT_X_H    0x29
#define LIS3MDL_OUT_Y_L    0x2A
#define LIS3MDL_OUT_Y_H    0x2B
#define LIS3MDL_OUT_Z_L    0x2C
#define LIS3MDL_OUT_Z_H    0x2D

#define LIS3MDL_CHIP_ID    0x3D

/* Status codes */
typedef enum {
    LIS3MDL_OK = 0,
    LIS3MDL_ERROR = 1,
    LIS3MDL_ERROR_CHIP_ID = 2
} LIS3MDL_Status_t;

/* Data Structure */
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
    float mx;
    float my;
    float mz;
} LIS3MDL_Data_t;

/* Functions */
LIS3MDL_Status_t LIS3MDL_Init(void);
LIS3MDL_Status_t LIS3MDL_ReadData(LIS3MDL_Data_t *data);

#ifdef __cplusplus
}
#endif

#endif /* LIS3MDL_H */
