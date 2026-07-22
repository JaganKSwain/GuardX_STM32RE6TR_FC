#ifndef SAFETY_H
#define SAFETY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ahrs.h"
#include "battery.h"
#include "rc_receiver.h"
#include <stdbool.h>

#define SAFETY_MAX_ARM_TILT_DEG    25.0f
#define SAFETY_MAX_CRASH_TILT_DEG  80.0f
#define SAFETY_MAX_ARM_THROTTLE    50.0f  /* 5% max throttle to arm */

typedef enum {
    ARM_PREVENTED_NONE = 0,
    ARM_PREVENTED_THROTTLE_HIGH,
    ARM_PREVENTED_TILT_EXCEEDED,
    ARM_PREVENTED_BATTERY_CRITICAL,
    ARM_PREVENTED_FAILSAFE
} ArmingPreventReason_t;

/**
 * @brief Evaluate whether system is allowed to transition to ARMED state
 */
bool Safety_CanArm(const AHRS_State_t *ahrs, const Battery_Data_t *battery, const RC_Channels_t *rc, ArmingPreventReason_t *reason);

/**
 * @brief Check for Tumble / Crash Flip condition during flight
 * @return True if drone is tumbling / crashed and must be disarmed immediately
 */
bool Safety_IsTumbling(const AHRS_State_t *ahrs);

#ifdef __cplusplus
}
#endif

#endif /* SAFETY_H */
