#include "rc_receiver.h"
#include <stddef.h>

static float ConstrainFloat(float val, float min, float max)
{
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

void RC_Init(RC_Channels_t *rc)
{
    if (rc == NULL) return;

    rc->roll = 0.0f;
    rc->pitch = 0.0f;
    rc->yaw = 0.0f;
    rc->throttle = 0.0f;
    rc->aux1_arm = false;
    rc->aux2_mode = 0; /* Acro mode default */
    rc->is_failsafe = true;
    rc->last_frame_time_ms = 0;
}

void RC_UpdateRawPWM(RC_Channels_t *rc, uint16_t ch_roll, uint16_t ch_pitch, uint16_t ch_yaw, uint16_t ch_throttle, uint16_t ch_aux1, uint16_t ch_aux2, uint32_t current_time_ms)
{
    if (rc == NULL) return;

    /* Constrain inputs to 1000 - 2000 us */
    ch_roll     = (ch_roll < 1000) ? 1000 : ((ch_roll > 2000) ? 2000 : ch_roll);
    ch_pitch    = (ch_pitch < 1000) ? 1000 : ((ch_pitch > 2000) ? 2000 : ch_pitch);
    ch_yaw      = (ch_yaw < 1000) ? 1000 : ((ch_yaw > 2000) ? 2000 : ch_yaw);
    ch_throttle = (ch_throttle < 1000) ? 1000 : ((ch_throttle > 2000) ? 2000 : ch_throttle);

    /* Normalize Roll, Pitch, Yaw to -1.0 to +1.0 */
    rc->roll  = ConstrainFloat(((float)ch_roll - 1500.0f) / 500.0f, -1.0f, 1.0f);
    rc->pitch = ConstrainFloat(((float)ch_pitch - 1500.0f) / 500.0f, -1.0f, 1.0f);
    rc->yaw   = ConstrainFloat(((float)ch_yaw - 1500.0f) / 500.0f, -1.0f, 1.0f);

    /* Normalize Throttle to 0.0 to 1000.0 scale */
    rc->throttle = ConstrainFloat(((float)ch_throttle - 1000.0f), 0.0f, 1000.0f);

    /* AUX1: Arming Switch (>1500us = ARMED) */
    rc->aux1_arm = (ch_aux1 > 1500);

    /* AUX2: Flight Mode Selection (1000-1300=Acro, 1300-1700=Angle, 1700-2000=AltHold) */
    if (ch_aux2 < 1300)
    {
        rc->aux2_mode = 0; /* Acro */
    }
    else if (ch_aux2 < 1700)
    {
        rc->aux2_mode = 1; /* Angle (Self-level) */
    }
    else
    {
        rc->aux2_mode = 2; /* Altitude Hold */
    }

    rc->last_frame_time_ms = current_time_ms;
    rc->is_failsafe = false;
}

void RC_CheckFailsafe(RC_Channels_t *rc, uint32_t current_time_ms)
{
    if (rc == NULL) return;

    if (current_time_ms - rc->last_frame_time_ms > RC_FAILSAFE_TIMEOUT_MS)
    {
        rc->is_failsafe = true;
        rc->aux1_arm = false;    /* Force disarm */
        rc->throttle = 0.0f;     /* Force zero throttle */
        rc->roll = 0.0f;
        rc->pitch = 0.0f;
        rc->yaw = 0.0f;
    }
}
