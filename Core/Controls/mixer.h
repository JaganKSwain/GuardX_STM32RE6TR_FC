#ifndef MIXER_H
#define MIXER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint16_t motor1; /* Front Right (CCW) */
    uint16_t motor2; /* Rear Right  (CW)  */
    uint16_t motor3; /* Rear Left   (CCW) */
    uint16_t motor4; /* Front Left  (CW)  */
} MotorOutput_t;

/**
 * @brief Mix Throttle, Roll, Pitch, Yaw commands for Quad-X geometry
 * @param throttle Base throttle (0..1000)
 * @param roll Roll torque command (-500..+500)
 * @param pitch Pitch torque command (-500..+500)
 * @param yaw Yaw torque command (-500..+500)
 * @param armed System arming status
 * @param output Pointer to MotorOutput_t structure
 */
void Mixer_MixQuadX(float throttle, float roll, float pitch, float yaw, bool armed, MotorOutput_t *output);

#ifdef __cplusplus
}
#endif

#endif /* MIXER_H */
