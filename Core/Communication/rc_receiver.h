#ifndef RC_RECEIVER_H
#define RC_RECEIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#define RC_FAILSAFE_TIMEOUT_MS 500

typedef struct {
    float roll;        /* Normalized roll command (-1.0f to +1.0f) */
    float pitch;       /* Normalized pitch command (-1.0f to +1.0f) */
    float yaw;         /* Normalized yaw command (-1.0f to +1.0f) */
    float throttle;    /* Throttle command scaled 0.0f to 1000.0f */
    bool aux1_arm;     /* Arm switch state */
    uint8_t aux2_mode; /* Flight mode switch (0=Acro, 1=Angle, 2=AltHold) */
    bool is_failsafe;  /* Signal loss failsafe flag */
    uint32_t last_frame_time_ms;
} RC_Channels_t;

/**
 * @brief Initialize RC Receiver Subsystem
 */
void RC_Init(RC_Channels_t *rc);

/**
 * @brief Update RC Channels from Raw PWM / Pulse Widths (1000us - 2000us)
 */
void RC_UpdateRawPWM(RC_Channels_t *rc, uint16_t ch_roll, uint16_t ch_pitch, uint16_t ch_yaw, uint16_t ch_throttle, uint16_t ch_aux1, uint16_t ch_aux2, uint32_t current_time_ms);

/**
 * @brief Check for Signal Loss Timeout and update failsafe status
 */
void RC_CheckFailsafe(RC_Channels_t *rc, uint32_t current_time_ms);

#ifdef __cplusplus
}
#endif

#endif /* RC_RECEIVER_H */
