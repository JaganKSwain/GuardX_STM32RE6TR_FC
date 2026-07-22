#ifndef FLIGHT_CONTROL_H
#define FLIGHT_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "pid.h"
#include "mixer.h"
#include "ahrs.h"

typedef struct {
    /* Outer Loop Angle Controllers */
    PID_t pid_angle_roll;
    PID_t pid_angle_pitch;

    /* Inner Loop Gyro Rate Controllers */
    PID_t pid_rate_roll;
    PID_t pid_rate_pitch;
    PID_t pid_rate_yaw;

    /* Altitude Hold Controller */
    PID_t pid_alt_hold;

    bool is_armed;
} FlightController_t;

/**
 * @brief Initialize Cascaded Flight Controller PID Gains and States
 */
void FlightControl_Init(FlightController_t *fc);

/**
 * @brief Reset Flight Controller Integrators and States
 */
void FlightControl_Reset(FlightController_t *fc);

/**
 * @brief Main Control Loop Processing (Angle Loop + Rate Loop + Mixer Output)
 * @param fc Pointer to FlightController_t instance
 * @param ahrs Pointer to current AHRS attitude state
 * @param gyro_x_dps Current filtered X gyro rate in deg/s
 * @param gyro_y_dps Current filtered Y gyro rate in deg/s
 * @param gyro_z_dps Current filtered Z gyro rate in deg/s
 * @param target_roll_deg Desired roll angle in degrees
 * @param target_pitch_deg Desired pitch angle in degrees
 * @param target_yaw_rate_dps Desired yaw rate in deg/s
 * @param throttle_in Base throttle input (0..1000)
 * @param armed Arming status
 * @param motors Output motor commands structure pointer
 * @param dt Delta time in seconds
 */
void FlightControl_Update(
    FlightController_t *fc,
    const AHRS_State_t *ahrs,
    float gyro_x_dps,
    float gyro_y_dps,
    float gyro_z_dps,
    float target_roll_deg,
    float target_pitch_deg,
    float target_yaw_rate_dps,
    float throttle_in,
    bool armed,
    MotorOutput_t *motors,
    float dt
);

#ifdef __cplusplus
}
#endif

#endif /* FLIGHT_CONTROL_H */
