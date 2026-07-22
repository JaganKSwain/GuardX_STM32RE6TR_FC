#ifndef BMI270_DEFS_H
#define BMI270_DEFS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/*=========================================================
 * ACCELEROMETER RANGE
 *========================================================*/

typedef enum
{
    BMI270_ACC_RANGE_2G = 0,
    BMI270_ACC_RANGE_4G,
    BMI270_ACC_RANGE_8G,
    BMI270_ACC_RANGE_16G

} BMI270_AccelRange_t;

/*=========================================================
 * GYROSCOPE RANGE
 *========================================================*/

typedef enum
{
    BMI270_GYR_RANGE_2000 = 0,
    BMI270_GYR_RANGE_1000,
    BMI270_GYR_RANGE_500,
    BMI270_GYR_RANGE_250,
    BMI270_GYR_RANGE_125

} BMI270_GyroRange_t;

/*=========================================================
 * ACCEL ODR
 *========================================================*/

typedef enum
{
    BMI270_ACC_ODR_12_5HZ = 0x05,
    BMI270_ACC_ODR_25HZ   = 0x06,
    BMI270_ACC_ODR_50HZ   = 0x07,
    BMI270_ACC_ODR_100HZ  = 0x08,
    BMI270_ACC_ODR_200HZ  = 0x09,
    BMI270_ACC_ODR_400HZ  = 0x0A,
    BMI270_ACC_ODR_800HZ  = 0x0B,
    BMI270_ACC_ODR_1600HZ = 0x0C

} BMI270_AccelODR_t;

/*=========================================================
 * GYRO ODR
 *========================================================*/

typedef enum
{
    BMI270_GYR_ODR_25HZ   = 0x06,
    BMI270_GYR_ODR_50HZ   = 0x07,
    BMI270_GYR_ODR_100HZ  = 0x08,
    BMI270_GYR_ODR_200HZ  = 0x09,
    BMI270_GYR_ODR_400HZ  = 0x0A,
    BMI270_GYR_ODR_800HZ  = 0x0B,
    BMI270_GYR_ODR_1600HZ = 0x0C,
    BMI270_GYR_ODR_3200HZ = 0x0D

} BMI270_GyroODR_t;

/*=========================================================
 * DRIVER STATUS
 *========================================================*/

typedef enum
{
    BMI270_OK = 0,

    BMI270_ERROR,

    BMI270_ERROR_SPI,

    BMI270_ERROR_CHIP_ID,

    BMI270_ERROR_CONFIG,

    BMI270_ERROR_TIMEOUT

} BMI270_Status_t;

#ifdef __cplusplus
}
#endif

#endif
