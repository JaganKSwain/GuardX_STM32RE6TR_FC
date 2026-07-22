#include "flight_mode.h"
#include <stddef.h>

void FlightMode_Init(FlightModeState_t *fm)
{
    if (fm == NULL) return;

    fm->current_mode = FLIGHT_MODE_DISARMED;
    fm->is_armed = false;
    fm->prevent_reason = ARM_PREVENTED_NONE;
    fm->target_roll_deg = 0.0f;
    fm->target_pitch_deg = 0.0f;
    fm->target_yaw_rate_dps = 0.0f;
    fm->target_throttle = 0.0f;
}

void FlightMode_Update(
    FlightModeState_t *fm,
    RC_Channels_t *rc,
    const AHRS_State_t *ahrs,
    const AltitudeEstimator_t *alt_est,
    const Battery_Data_t *battery,
    uint32_t current_time_ms
)
{
    if (fm == NULL || rc == NULL || ahrs == NULL || battery == NULL) return;

    /* Check Failsafe Timeout */
    RC_CheckFailsafe(rc, current_time_ms);

    /* Emergency Safety Check: Tumble / Crash Detection */
    if (fm->is_armed && Safety_IsTumbling(ahrs))
    {
        fm->is_armed = false;
        fm->current_mode = FLIGHT_MODE_FAILSAFE;
        fm->target_throttle = 0.0f;
        return;
    }

    /* Handle Arming Switch Transition */
    if (rc->aux1_arm && !fm->is_armed)
    {
        /* Requesting Arming: Evaluate Safety Conditions */
        if (Safety_CanArm(ahrs, battery, rc, &fm->prevent_reason))
        {
            fm->is_armed = true;
        }
        else
        {
            fm->is_armed = false;
        }
    }
    else if (!rc->aux1_arm && fm->is_armed)
    {
        /* User requested Disarm */
        fm->is_armed = false;
    }

    /* Handle Mode Selection when Armed */
    if (!fm->is_armed)
    {
        fm->current_mode = FLIGHT_MODE_DISARMED;
        fm->target_throttle = 0.0f;
        fm->target_roll_deg = 0.0f;
        fm->target_pitch_deg = 0.0f;
        fm->target_yaw_rate_dps = 0.0f;
        return;
    }

    if (rc->is_failsafe)
    {
        fm->current_mode = FLIGHT_MODE_FAILSAFE;
        fm->target_throttle = 0.0f;
        return;
    }

    /* Map RC AUX2 to Mode */
    switch (rc->aux2_mode)
    {
        case 0:
            fm->current_mode = FLIGHT_MODE_ACRO;
            break;
        case 1:
            fm->current_mode = FLIGHT_MODE_ANGLE;
            break;
        case 2:
            fm->current_mode = FLIGHT_MODE_ALT_HOLD;
            break;
        default:
            fm->current_mode = FLIGHT_MODE_ANGLE;
            break;
    }

    /* Calculate Target Setpoints based on Mode */
    fm->target_throttle = rc->throttle;
    fm->target_roll_deg = rc->roll * 45.0f;    /* Max 45 deg tilt angle */
    fm->target_pitch_deg = rc->pitch * 45.0f;  /* Max 45 deg tilt angle */
    fm->target_yaw_rate_dps = rc->yaw * 200.0f;/* Max 200 deg/s yaw rate */
}
