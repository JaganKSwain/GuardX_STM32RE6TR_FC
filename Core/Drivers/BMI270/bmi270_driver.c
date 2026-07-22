#include "bmi270_driver.h"

#include "bmi270_port.h"

#include "bmi270.h"
#include "bmi2.h"

#include <string.h>

/*-------------------------------------------------------
 * Private Objects
 *------------------------------------------------------*/

static struct bmi2_dev bmi270;

static struct bmi2_sens_config sens_cfg[2];

static uint8_t sensor_list[2] =
{
    BMI2_ACCEL,
    BMI2_GYRO
};

/*-------------------------------------------------------
 * Private Functions
 *------------------------------------------------------*/

static BMI270_Status_t BMI270_ConfigSensors(void);

/*-------------------------------------------------------
 * BMI270 Initialization
 *------------------------------------------------------*/

BMI270_Status_t BMI270_Init(void)
{
    int8_t rslt;

    memset(&bmi270, 0, sizeof(bmi270));

    BMI270_Port_Init(&bmi270);

    rslt = bmi270_init(&bmi270);

    if (rslt != BMI2_OK)
    {
        return BMI270_ERROR_CONFIG;
    }

    rslt = bmi270_sensor_enable(sensor_list,
                                2,
                                &bmi270);

    if (rslt != BMI2_OK)
    {
        return BMI270_ERROR_CONFIG;
    }

    return BMI270_ConfigSensors();
}

/*-------------------------------------------------------
 * Sensor Configuration
 *------------------------------------------------------*/

static BMI270_Status_t BMI270_ConfigSensors(void)
{
    int8_t rslt;

    sens_cfg[0].type = BMI2_ACCEL;
    sens_cfg[1].type = BMI2_GYRO;

    rslt = bmi270_get_sensor_config(sens_cfg,
                                    2,
                                    &bmi270);

    if (rslt != BMI2_OK)
    {
        return BMI270_ERROR_CONFIG;
    }

    /*
     * Accelerometer
     */

    sens_cfg[0].cfg.acc.odr = BMI2_ACC_ODR_200HZ;

    sens_cfg[0].cfg.acc.range = BMI2_ACC_RANGE_4G;

    sens_cfg[0].cfg.acc.bwp = BMI2_ACC_NORMAL_AVG4;

    sens_cfg[0].cfg.acc.filter_perf = BMI2_PERF_OPT_MODE;

    /*
     * Gyroscope
     */

    sens_cfg[1].cfg.gyr.odr = BMI2_GYR_ODR_200HZ;

    sens_cfg[1].cfg.gyr.range = BMI2_GYR_RANGE_2000;

    sens_cfg[1].cfg.gyr.bwp = BMI2_GYR_NORMAL_MODE;

    sens_cfg[1].cfg.gyr.noise_perf = BMI2_POWER_OPT_MODE;

    sens_cfg[1].cfg.gyr.filter_perf = BMI2_PERF_OPT_MODE;

    rslt = bmi270_set_sensor_config(sens_cfg,
                                    2,
                                    &bmi270);

    if (rslt != BMI2_OK)
    {
        return BMI270_ERROR_CONFIG;
    }

    return BMI270_OK;
}

/*-------------------------------------------------------
 * SENSOR DATA READING
 *------------------------------------------------------*/

BMI270_Status_t BMI270_ReadAccel(BMI270_Axis3f_t *accel)
{
    struct bmi2_sens_data sens_data;
    int8_t rslt = bmi2_get_sensor_data(&sens_data, &bmi270);
    if (rslt != BMI2_OK) return BMI270_ERROR;

    accel->x = (float)sens_data.acc.x * (4.0f / 32768.0f);
    accel->y = (float)sens_data.acc.y * (4.0f / 32768.0f);
    accel->z = (float)sens_data.acc.z * (4.0f / 32768.0f);
    return BMI270_OK;
}

BMI270_Status_t BMI270_ReadGyro(BMI270_Axis3f_t *gyro)
{
    struct bmi2_sens_data sens_data;
    int8_t rslt = bmi2_get_sensor_data(&sens_data, &bmi270);
    if (rslt != BMI2_OK) return BMI270_ERROR;

    gyro->x = (float)sens_data.gyr.x * (2000.0f / 32768.0f);
    gyro->y = (float)sens_data.gyr.y * (2000.0f / 32768.0f);
    gyro->z = (float)sens_data.gyr.z * (2000.0f / 32768.0f);
    return BMI270_OK;
}

BMI270_Status_t BMI270_ReadTemperature(float *temperature)
{
    int16_t temp_raw;
    int8_t rslt = bmi2_get_temperature_data(&temp_raw, &bmi270);
    if (rslt != BMI2_OK) return BMI270_ERROR;

    /* Based on BMI270 datasheet: temp = raw / 512.0 + 23.0 (if raw is signed 16-bit) */
    /* Bosch driver scales it internally as well. We'll use the driver's raw value */
    /* Assuming temp_raw is the 16-bit value from register */
    /* Actually Bosch driver returns the temperature in 0.001953125 K/LSB or similar.
     * In bmi2.c bmi2_get_temperature_data simply reads 2 bytes.
     */
    *temperature = (float)temp_raw / 512.0f + 23.0f;
    return BMI270_OK;
}

BMI270_Status_t BMI270_ReadSensor(BMI270_Data_t *sensor)
{
    struct bmi2_sens_data sens_data;
    int8_t rslt = bmi2_get_sensor_data(&sens_data, &bmi270);
    if (rslt != BMI2_OK) return BMI270_ERROR;

    sensor->accelRaw.x = sens_data.acc.x;
    sensor->accelRaw.y = sens_data.acc.y;
    sensor->accelRaw.z = sens_data.acc.z;
    
    sensor->gyroRaw.x = sens_data.gyr.x;
    sensor->gyroRaw.y = sens_data.gyr.y;
    sensor->gyroRaw.z = sens_data.gyr.z;

    sensor->accel.x = (float)sens_data.acc.x * (4.0f / 32768.0f);
    sensor->accel.y = (float)sens_data.acc.y * (4.0f / 32768.0f);
    sensor->accel.z = (float)sens_data.acc.z * (4.0f / 32768.0f);

    sensor->gyro.x = (float)sens_data.gyr.x * (2000.0f / 32768.0f);
    sensor->gyro.y = (float)sens_data.gyr.y * (2000.0f / 32768.0f);
    sensor->gyro.z = (float)sens_data.gyr.z * (2000.0f / 32768.0f);

    BMI270_ReadTemperature(&sensor->temperature);

    return BMI270_OK;
}

void BMI270_Test(void)
{
    BMI270_Init();
}
