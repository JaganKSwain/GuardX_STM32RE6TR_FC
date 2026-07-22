#ifndef AHRS_H
#define AHRS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <math.h>
#include <stdbool.h>

#define RAD_TO_DEG  (180.0f / 3.14159265358979323846f)
#define DEG_TO_RAD  (3.14159265358979323846f / 180.0f)

typedef struct {
    /* 4D Quaternion State */
    float q0, q1, q2, q3;
    
    /* Calculated Euler Angles (Degrees) */
    float roll_deg;
    float pitch_deg;
    float yaw_deg;

    /* Gyro Bias Integrator State */
    float gyro_bias_x;
    float gyro_bias_y;
    float gyro_bias_z;

    /* Filter Gains */
    float Kp;
    float Ki;
} AHRS_State_t;

/**
 * @brief Initialize AHRS State Quaternions and Gains
 */
void AHRS_Init(AHRS_State_t *state, float Kp, float Ki);

/**
 * @brief Mahony AHRS Update (6-DOF: Gyro + Accel)
 * @param state AHRS State pointer
 * @param gx, gy, gz Gyroscope angular rates in rad/s
 * @param ax, ay, az Accelerometer readings in m/s^2 or g
 * @param dt Sampling period in seconds
 */
void AHRS_UpdateIMU(AHRS_State_t *state, float gx, float gy, float gz, float ax, float ay, float az, float dt);

/**
 * @brief Mahony AHRS Update (9-DOF: Gyro + Accel + Magnetometer)
 * @param state AHRS State pointer
 * @param gx, gy, gz Gyroscope angular rates in rad/s
 * @param ax, ay, az Accelerometer readings in m/s^2 or g
 * @param mx, my, mz Magnetometer readings in uT or Gauss
 * @param dt Sampling period in seconds
 */
void AHRS_UpdateMARG(AHRS_State_t *state, float gx, float gy, float gz, float ax, float ay, float az, float mx, float my, float mz, float dt);

/**
 * @brief Convert Quaternions to Euler Angles (Roll, Pitch, Yaw in degrees)
 */
void AHRS_GetEuler(const AHRS_State_t *state, float *roll, float *pitch, float *yaw);

#ifdef __cplusplus
}
#endif

#endif /* AHRS_H */
