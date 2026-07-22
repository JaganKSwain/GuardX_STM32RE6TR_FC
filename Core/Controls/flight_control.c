#include "flight_control.h"
#include <stddef.h>

void FlightControl_Init(FlightController_t *fc)
{
    if (fc == NULL) return;

    /* Outer Angle Loop Controllers (P-dominant for angle to rate conversion) */
    /* Target Angle (deg) -> Target Gyro Rate (deg/s) */
    PID_Init(&fc->pid_angle_roll,  4.5f, 0.0f, 0.0f, 0.0f, -250.0f, 250.0f, 0.0f, 0.01f);
    PID_Init(&fc->pid_angle_pitch, 4.5f, 0.0f, 0.0f, 0.0f, -250.0f, 250.0f, 0.0f, 0.01f);

    /* Inner Rate Loop Controllers (PID tuned for 5" quadcopter response) */
    /* Gyro Rate Error (deg/s) -> Motor Torque Command (-500..+500) */
    PID_Init(&fc->pid_rate_roll,  1.2f, 0.15f, 0.035f, 150.0f, -400.0f, 400.0f, 60.0f, 0.01f);
    PID_Init(&fc->pid_rate_pitch, 1.3f, 0.15f, 0.038f, 150.0f, -400.0f, 400.0f, 60.0f, 0.01f);
    PID_Init(&fc->pid_rate_yaw,   2.5f, 0.20f, 0.000f, 100.0f, -300.0f, 300.0f, 0.0f,  0.01f);

    /* Altitude Hold Controller */
    PID_Init(&fc->pid_alt_hold,   1.5f, 0.10f, 0.200f, 100.0f, -200.0f, 200.0f, 20.0f, 0.02f);

    fc->is_armed = false;
}

void FlightControl_Reset(FlightController_t *fc)
{
    if (fc == NULL) return;

    PID_Reset(&fc->pid_angle_roll);
    PID_Reset(&fc->pid_angle_pitch);
    PID_Reset(&fc->pid_rate_roll);
    PID_Reset(&fc->pid_rate_pitch);
    PID_Reset(&fc->pid_rate_yaw);
    PID_Reset(&fc->pid_alt_hold);
}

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
)
{
    if (fc == NULL || ahrs == NULL || motors == NULL || dt <= 0.0f) return;

    /* Handle Disarm / Arm Transition */
    if (!armed)
    {
        if (fc->is_armed)
        {
            FlightControl_Reset(fc);
            fc->is_armed = false;
        }
        Mixer_MixQuadX(0.0f, 0.0f, 0.0f, 0.0f, false, motors);
        return;
    }
    else
    {
        if (!fc->is_armed)
        {
            FlightControl_Reset(fc);
            fc->is_armed = true;
        }
    }

    /* Step 1: Outer Angle Loop -> Target Rate Calculation */
    float target_rate_roll  = PID_Calculate(&fc->pid_angle_roll,  target_roll_deg,  ahrs->roll_deg,  dt);
    float target_rate_pitch = PID_Calculate(&fc->pid_angle_pitch, target_pitch_deg, ahrs->pitch_deg, dt);

    /* Step 2: Inner Gyro Rate Loop -> Motor Torque Commands */
    float cmd_roll  = PID_Calculate(&fc->pid_rate_roll,  target_rate_roll,       gyro_x_dps, dt);
    float cmd_pitch = PID_Calculate(&fc->pid_rate_pitch, target_rate_pitch,      gyro_y_dps, dt);
    float cmd_yaw   = PID_Calculate(&fc->pid_rate_yaw,   target_yaw_rate_dps,  gyro_z_dps, dt);

    /* Step 3: Quad-X Mixer Output */
    Mixer_MixQuadX(throttle_in, cmd_roll, cmd_pitch, cmd_yaw, true, motors);
}
