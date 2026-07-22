#ifndef BMI270_DRIVER_H
#define BMI270_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "bmi270_types.h"
#include "bmi270_defs.h"

BMI270_Status_t BMI270_Init(void);

BMI270_Status_t BMI270_ReadAccel(BMI270_Axis3f_t *accel);

BMI270_Status_t BMI270_ReadGyro(BMI270_Axis3f_t *gyro);

BMI270_Status_t BMI270_ReadTemperature(float *temperature);

BMI270_Status_t BMI270_ReadSensor(BMI270_Data_t *sensor);

#ifdef __cplusplus
}
#endif

#endif
