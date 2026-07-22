#include "altitude_estimator.h"
#include <stddef.h>

void AltitudeEstimator_Init(AltitudeEstimator_t *est, float kp, float ki)
{
    if (est == NULL) return;

    est->estimated_altitude_m = 0.0f;
    est->estimated_climb_rate_ms = 0.0f;
    est->initial_baro_alt_m = 0.0f;
    est->is_initialized = false;

    est->kp_baro = (kp > 0.0f) ? kp : 0.5f;
    est->ki_baro = (ki > 0.0f) ? ki : 0.05f;
}

void AltitudeEstimator_SetZero(AltitudeEstimator_t *est, float current_baro_alt_m)
{
    if (est == NULL) return;
    est->initial_baro_alt_m = current_baro_alt_m;
    est->estimated_altitude_m = 0.0f;
    est->estimated_climb_rate_ms = 0.0f;
    est->is_initialized = true;
}

void AltitudeEstimator_Update(AltitudeEstimator_t *est, float raw_baro_alt_m, float accel_z_m_s2, float dt)
{
    if (est == NULL || dt <= 0.0f) return;

    if (!est->is_initialized)
    {
        AltitudeEstimator_SetZero(est, raw_baro_alt_m);
        return;
    }

    /* Relative barometric height from ground zero */
    float rel_baro_alt = raw_baro_alt_m - est->initial_baro_alt_m;

    /* Predict position and velocity using accelerometer Z axis */
    float alt_pred = est->estimated_altitude_m + est->estimated_climb_rate_ms * dt + 0.5f * accel_z_m_s2 * dt * dt;
    float climb_pred = est->estimated_climb_rate_ms + accel_z_m_s2 * dt;

    /* Calculate innovation / residual error */
    float error = rel_baro_alt - alt_pred;

    /* Apply complementary correction gains */
    est->estimated_altitude_m = alt_pred + est->kp_baro * error;
    est->estimated_climb_rate_ms = climb_pred + est->ki_baro * error;
}
