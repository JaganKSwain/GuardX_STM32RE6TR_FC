#include "safety.h"
#include <math.h>
#include <stddef.h>

bool Safety_CanArm(const AHRS_State_t *ahrs, const Battery_Data_t *battery, const RC_Channels_t *rc, ArmingPreventReason_t *reason)
{
    if (rc == NULL || ahrs == NULL || battery == NULL)
    {
        if (reason) *reason = ARM_PREVENTED_FAILSAFE;
        return false;
    }

    /* Condition 1: Signal Loss Failsafe */
    if (rc->is_failsafe)
    {
        if (reason) *reason = ARM_PREVENTED_FAILSAFE;
        return false;
    }

    /* Condition 2: Throttle Position Check */
    if (rc->throttle > SAFETY_MAX_ARM_THROTTLE)
    {
        if (reason) *reason = ARM_PREVENTED_THROTTLE_HIGH;
        return false;
    }

    /* Condition 3: Tilt Angle Check (Must be level) */
    if (fabsf(ahrs->roll_deg) > SAFETY_MAX_ARM_TILT_DEG || fabsf(ahrs->pitch_deg) > SAFETY_MAX_ARM_TILT_DEG)
    {
        if (reason) *reason = ARM_PREVENTED_TILT_EXCEEDED;
        return false;
    }

    /* Condition 4: Critical Low Battery Check */
    if (battery->is_critical_battery)
    {
        if (reason) *reason = ARM_PREVENTED_BATTERY_CRITICAL;
        return false;
    }

    if (reason) *reason = ARM_PREVENTED_NONE;
    return true;
}

bool Safety_IsTumbling(const AHRS_State_t *ahrs)
{
    if (ahrs == NULL) return true;

    /* If roll or pitch angle exceeds 80 degrees, declare crash flip */
    if (fabsf(ahrs->roll_deg) > SAFETY_MAX_CRASH_TILT_DEG || fabsf(ahrs->pitch_deg) > SAFETY_MAX_CRASH_TILT_DEG)
    {
        return true;
    }
    return false;
}
