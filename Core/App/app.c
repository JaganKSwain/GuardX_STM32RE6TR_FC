#include "app.h"
#include "bmi270_driver.h"
#include "lis3mdl.h"
#include "bmp390_driver.h"
#include "atecc608b_driver.h"
#include "sx1280.h"
#include "rtc6705.h"
#include "gps.h"
#include "esp32.h"
#include "esc.h"
#include "battery.h"
#include "filter.h"
#include "ahrs.h"
#include "altitude_estimator.h"
#include "flight_control.h"
#include "rc_receiver.h"
#include "safety.h"
#include "flight_mode.h"
#include "main.h"
#include "iwdg.h"
#include <stdio.h>

BMI270_Data_t imu_data;
LIS3MDL_Data_t mag_data;
BMP390_Data_t baro_data;
GPS_Data_t gps_data;
Battery_Data_t battery_data;

AHRS_State_t ahrs_state;
AltitudeEstimator_t alt_estimator;
BiquadFilter_t gyro_lpf[3];
PT1Filter_t accel_lpf[3];

FlightController_t flight_control;
MotorOutput_t motor_outputs;
RC_Channels_t rc_channels;
FlightModeState_t flight_mode;

uint8_t atecc_serial[9] = {0};

typedef struct {
    bool bmi270_ok;
    bool lis3mdl_ok;
    bool bmp390_ok;
    bool atecc_ok;
    bool sx1280_ok;
    bool rtc6705_ok;
    bool gps_ok;
    bool esp32_ok;
    bool esc_ok;
} Sensor_Health_t;

Sensor_Health_t sensor_health;

uint32_t last_imu_read = 0;
uint32_t last_bms_read = 0;
uint32_t last_lv_read = 0;
uint32_t last_telemetry = 0;

void App_Init(void)
{
    /* Initialize BMI270 */
    sensor_health.bmi270_ok = (BMI270_Init() == BMI270_OK);

    /* Initialize BMS Subsystem */
    sensor_health.lis3mdl_ok = (LIS3MDL_Init() == LIS3MDL_OK);
    sensor_health.bmp390_ok  = (BMP390_Init() == BMP390_OK);
    Battery_Init();
    
    if (ATECC608B_Init() == ATECC_OK)
    {
        sensor_health.atecc_ok = true;
        ATECC608B_ReadSerial(atecc_serial);
    }
    else
    {
        sensor_health.atecc_ok = false;
    }

    /* Initialize Algorithms: Filters, AHRS, Altitude Estimator */
    for (int i = 0; i < 3; i++)
    {
        BiquadFilter_InitLPF(&gyro_lpf[i], 80.0f, 100.0f); /* 80Hz cutoff @ 100Hz sample rate */
        PT1Filter_Init(&accel_lpf[i], 30.0f, 0.01f);       /* 30Hz cutoff */
    }
    AHRS_Init(&ahrs_state, 1.0f, 0.05f);
    AltitudeEstimator_Init(&alt_estimator, 0.5f, 0.05f);

    /* Initialize Cascaded Flight Controller PIDs, RC, and Flight Mode State Machine */
    FlightControl_Init(&flight_control);
    RC_Init(&rc_channels);
    FlightMode_Init(&flight_mode);

    /* Initialize LV Subsystem (LoRa + VTX on SPI2) */
    sensor_health.sx1280_ok  = (SX1280_Init() == SX1280_OK);
    sensor_health.rtc6705_ok = (RTC6705_Init() == RTC6705_OK);

    /* Initialize GPS, ESP32, and ESCs */
    GPS_Init();
    sensor_health.gps_ok   = true;
    sensor_health.esp32_ok = (ESP32_Init() == ESP32_OK);
    sensor_health.esc_ok   = (ESC_Init() == ESC_OK);
}

void App_Run(void)
{
    /* Always refresh Independent Watchdog in the main execution loop */
    HAL_IWDG_Refresh(&hiwdg);

    /* Poll IMU, Run AHRS & Flight Controller PIDs every 10ms (100Hz) */
    if (HAL_GetTick() - last_imu_read >= 10)
    {
        last_imu_read = HAL_GetTick();
        BMI270_ReadSensor(&imu_data);

        /* Apply Gyro low-pass filtering */
        float gx_filt = BiquadFilter_Update(&gyro_lpf[0], imu_data.gyro.x * DEG_TO_RAD);
        float gy_filt = BiquadFilter_Update(&gyro_lpf[1], imu_data.gyro.y * DEG_TO_RAD);
        float gz_filt = BiquadFilter_Update(&gyro_lpf[2], imu_data.gyro.z * DEG_TO_RAD);

        /* Apply Accel low-pass filtering */
        float ax_filt = PT1Filter_Update(&accel_lpf[0], imu_data.accel.x, 0.01f);
        float ay_filt = PT1Filter_Update(&accel_lpf[1], imu_data.accel.y, 0.01f);
        float az_filt = PT1Filter_Update(&accel_lpf[2], imu_data.accel.z, 0.01f);

        /* Update Mahony AHRS Quaternion state (100Hz 6-DOF update) */
        AHRS_UpdateIMU(&ahrs_state, gx_filt, gy_filt, gz_filt, ax_filt, ay_filt, az_filt, 0.01f);

        /* Update Flight Mode State Machine & Safety Logic */
        FlightMode_Update(&flight_mode, &rc_channels, &ahrs_state, &alt_estimator, &battery_data, HAL_GetTick());

        /* Update Hardware Arming State on ESCs */
        if (flight_mode.is_armed && sensor_health.bmi270_ok && sensor_health.esc_ok)
        {
            ESC_Arm();
        }
        else
        {
            ESC_Disarm();
        }

        /* Run Cascaded PID Flight Control Loop (Angle -> Rate -> Mixer) */
        FlightControl_Update(
            &flight_control,
            &ahrs_state,
            imu_data.gyro.x,  /* deg/s */
            imu_data.gyro.y,  /* deg/s */
            imu_data.gyro.z,  /* deg/s */
            flight_mode.target_roll_deg,
            flight_mode.target_pitch_deg,
            flight_mode.target_yaw_rate_dps,
            flight_mode.target_throttle,
            flight_mode.is_armed,
            &motor_outputs,
            0.01f             /* dt = 10ms */
        );

        /* Drive ESC TIM8 PWM Compare Registers */
        ESC_SetMotors(motor_outputs.motor1, motor_outputs.motor2, motor_outputs.motor3, motor_outputs.motor4);
    }

    /* Poll Baro & Mag every 20ms (50Hz) */
    if (HAL_GetTick() - last_bms_read >= 20)
    {
        last_bms_read = HAL_GetTick();
        LIS3MDL_ReadData(&mag_data);
        BMP390_ReadSensor(&baro_data);

        /* Rotate body accel (g) into earth vertical Z (m/s^2) using AHRS Quaternion */
        float q0 = ahrs_state.q0;
        float q1 = ahrs_state.q1;
        float q2 = ahrs_state.q2;
        float q3 = ahrs_state.q3;

        float r31 = 2.0f * (q1 * q3 - q0 * q2);
        float r32 = 2.0f * (q2 * q3 + q0 * q1);
        float r33 = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

        float ax_g = accel_lpf[0].state;
        float ay_g = accel_lpf[1].state;
        float az_g = accel_lpf[2].state;

        float az_earth_mps2 = (r31 * ax_g + r32 * ay_g + r33 * az_g) * 9.81f - 9.81f;

        /* Update Altitude Complementary Estimator */
        AltitudeEstimator_Update(&alt_estimator, baro_data.altitude, az_earth_mps2, 0.02f);
    }

    /* Check LV Radio / VTX Status every 500ms */
    if (HAL_GetTick() - last_lv_read >= 500)
    {
        last_lv_read = HAL_GetTick();
        SX1280_GetStatus();
    }

    /* Send ESP32 Wi-Fi Telemetry & Read Battery every 100ms (10Hz) */
    if (HAL_GetTick() - last_telemetry >= 100)
    {
        last_telemetry = HAL_GetTick();
        GPS_GetData(&gps_data);
        Battery_Read(&battery_data, 0.1f);

        ESP32_SendTelemetry(
            ahrs_state.roll_deg, ahrs_state.pitch_deg, ahrs_state.yaw_deg,
            alt_estimator.estimated_altitude_m, gps_data.latitude, gps_data.longitude,
            (uint16_t)(battery_data.voltage_v * 1000.0f),
            flight_mode.is_armed ? 1 : 0
        );
    }
}


