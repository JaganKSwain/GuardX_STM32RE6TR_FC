#ifndef FLIGHT_MODE_H
#define FLIGHT_MODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "rc_receiver.h"
#include "ahrs.h"
#include "altitude_estimator.h"
#include "flight_control.h"
#include "safety.h"
#include <stdbool.h>

typedef enum {
    FLIGHT_MODE_DISARMED = 0,
    FLIGHT_MODE_ACRO,
    FLIGHT_MODE_ANGLE,
    FLIGHT_MODE_ALT_HOLD,
    FLIGHT_MODE_FAILSAFE
} FlightMode_t;

typedef struct {
    FlightMode_t current_mode;
    bool is_armed;
    ArmingPreventReason_t prevent_reason;
    
    /* Target setpoints calculated from RC & Mode */
    float target_roll_deg;
    float target_pitch_deg;
    float target_yaw_rate_dps;
    float target_throttle;
} FlightModeState_t;

/**
 * @brief Initialize Flight Mode State Machine
 */
void FlightMode_Init(FlightModeState_t *fm);

/**
 * @brief Update Flight Mode State Machine & Setpoints
 */
void FlightMode_Update(
    FlightModeState_t *fm,
    RC_Channels_t *rc,
    const AHRS_State_t *ahrs,
    const AltitudeEstimator_t *alt_est,
    const Battery_Data_t *battery,
    uint32_t current_time_ms
);

#ifdef __cplusplus
}
#endif

#endif /* FLIGHT_MODE_H */
