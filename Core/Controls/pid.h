#ifndef PID_H
#define PID_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

typedef struct {
    /* Tuning Gains */
    float Kp;
    float Ki;
    float Kd;

    /* Integrator State & Anti-Windup Limits */
    float integrator;
    float i_max;

    /* Derivative Filtering State */
    float last_input;
    float d_lpf_alpha;  /* D-term PT1 filter cutoff alpha */
    float last_derivative;

    /* Output Limits */
    float out_min;
    float out_max;
} PID_t;

/**
 * @brief Initialize PID Controller Parameters
 */
void PID_Init(PID_t *pid, float Kp, float Ki, float Kd, float i_max, float out_min, float out_max, float d_cutoff_hz, float dt);

/**
 * @brief Reset PID Integrator and Derivative States
 */
void PID_Reset(PID_t *pid);

/**
 * @brief Calculate PID Controller Output
 * @param pid Pointer to PID_t structure
 * @param setpoint Desired target value
 * @param measurement Current measured process variable
 * @param dt Delta time in seconds
 * @return Clamped controller output
 */
float PID_Calculate(PID_t *pid, float setpoint, float measurement, float dt);

#ifdef __cplusplus
}
#endif

#endif /* PID_H */
