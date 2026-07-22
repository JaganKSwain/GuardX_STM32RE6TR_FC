#ifndef BMI270_TYPES_H
#define BMI270_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/*=========================================================
 * 3-AXIS INTEGER
 *========================================================*/

typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;

} BMI270_Axis3i16_t;

/*=========================================================
 * 3-AXIS FLOAT
 *========================================================*/

typedef struct
{
    float x;
    float y;
    float z;

} BMI270_Axis3f_t;

/*=========================================================
 * SENSOR DATA
 *========================================================*/

typedef struct
{
    BMI270_Axis3i16_t accelRaw;

    BMI270_Axis3i16_t gyroRaw;

    BMI270_Axis3f_t accel;

    BMI270_Axis3f_t gyro;

    float temperature;

} BMI270_Data_t;

#ifdef __cplusplus
}
#endif

#endif
