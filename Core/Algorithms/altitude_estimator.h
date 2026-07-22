#ifndef ALTITUDE_ESTIMATOR_H
#define ALTITUDE_ESTIMATOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

typedef struct {
    float estimated_altitude_m;    /* Current estimated altitude relative to takeoff (meters) */
    float estimated_climb_rate_ms; /* Vertical velocity (meters / second) */
    float initial_baro_alt_m;     /* Ground level reference altitude (meters) */
    bool is_initialized;

    /* Complementary Filter Weights */
    float kp_baro;
    float ki_baro;
} AltitudeEstimator_t;

/**
 * @brief Initialize Altitude Estimator
 */
void AltitudeEstimator_Init(AltitudeEstimator_t *est, float kp, float ki);

/**
 * @brief Reset Ground Level Reference Altitude
 */
void AltitudeEstimator_SetZero(AltitudeEstimator_t *est, float current_baro_alt_m);

/**
 * @brief Update Altitude Estimator (Fusion of Baro Altitude + Z-Acceleration)
 * @param est Estimator state pointer
 * @param raw_baro_alt_m Current barometric altitude reading in meters
 * @param accel_z_m_s2 Earth-frame vertical acceleration in m/s^2 (gravity subtracted)
 * @param dt Delta time in seconds
 */
void AltitudeEstimator_Update(AltitudeEstimator_t *est, float raw_baro_alt_m, float accel_z_m_s2, float dt);

#ifdef __cplusplus
}
#endif

#endif /* ALTITUDE_ESTIMATOR_H */
