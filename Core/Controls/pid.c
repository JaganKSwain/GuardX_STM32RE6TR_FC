#include "pid.h"
#include <stddef.h>

void PID_Init(PID_t *pid, float Kp, float Ki, float Kd, float i_max, float out_min, float out_max, float d_cutoff_hz, float dt)
{
    if (pid == NULL) return;

    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    pid->i_max = (i_max >= 0.0f) ? i_max : 0.0f;
    pid->out_min = out_min;
    pid->out_max = out_max;

    pid->integrator = 0.0f;
    pid->last_input = 0.0f;
    pid->last_derivative = 0.0f;

    /* Compute PT1 alpha for D-term filter */
    if (d_cutoff_hz > 0.0f && dt > 0.0f)
    {
        float rc = 1.0f / (2.0f * 3.14159265358979323846f * d_cutoff_hz);
        pid->d_lpf_alpha = dt / (rc + dt);
    }
    else
    {
        pid->d_lpf_alpha = 1.0f; /* Unfiltered */
    }
}

void PID_Reset(PID_t *pid)
{
    if (pid == NULL) return;
    pid->integrator = 0.0f;
    pid->last_input = 0.0f;
    pid->last_derivative = 0.0f;
}

float PID_Calculate(PID_t *pid, float setpoint, float measurement, float dt)
{
    if (pid == NULL || dt <= 0.0f) return 0.0f;

    /* Error Calculation */
    float error = setpoint - measurement;

    /* Proportional Term */
    float p_term = pid->Kp * error;

    /* Integral Term with Anti-Windup Clamping */
    pid->integrator += pid->Ki * error * dt;
    if (pid->i_max > 0.0f)
    {
        if (pid->integrator > pid->i_max) pid->integrator = pid->i_max;
        if (pid->integrator < -pid->i_max) pid->integrator = -pid->i_max;
    }
    float i_term = pid->integrator;

    /* Derivative on Measurement (prevents derivative kick on setpoint change) */
    float d_raw = -(measurement - pid->last_input) / dt;
    pid->last_input = measurement;

    /* Apply D-term Low-Pass Filter */
    pid->last_derivative += pid->d_lpf_alpha * (d_raw - pid->last_derivative);
    float d_term = pid->Kd * pid->last_derivative;

    /* Sum Components */
    float output = p_term + i_term + d_term;

    /* Output Saturation Clamping */
    if (output > pid->out_max) output = pid->out_max;
    if (output < pid->out_min) output = pid->out_min;

    return output;
}
