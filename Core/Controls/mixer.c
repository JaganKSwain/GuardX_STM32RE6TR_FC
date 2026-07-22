#include "mixer.h"
#include <stddef.h>

void Mixer_MixQuadX(float throttle, float roll, float pitch, float yaw, bool armed, MotorOutput_t *output)
{
    if (output == NULL) return;

    if (!armed)
    {
        output->motor1 = 0;
        output->motor2 = 0;
        output->motor3 = 0;
        output->motor4 = 0;
        return;
    }

    /* Quad-X Mixing Equations */
    float m1 = throttle - roll + pitch + yaw; /* Front Right (CCW) */
    float m2 = throttle - roll - pitch - yaw; /* Rear Right  (CW)  */
    float m3 = throttle + roll - pitch + yaw; /* Rear Left   (CCW) */
    float m4 = throttle + roll + pitch - yaw; /* Front Left  (CW)  */

    /* Constrain Motor 1 */
    if (m1 < 0.0f) m1 = 0.0f;
    if (m1 > 1000.0f) m1 = 1000.0f;

    /* Constrain Motor 2 */
    if (m2 < 0.0f) m2 = 0.0f;
    if (m2 > 1000.0f) m2 = 1000.0f;

    /* Constrain Motor 3 */
    if (m3 < 0.0f) m3 = 0.0f;
    if (m3 > 1000.0f) m3 = 1000.0f;

    /* Constrain Motor 4 */
    if (m4 < 0.0f) m4 = 0.0f;
    if (m4 > 1000.0f) m4 = 1000.0f;

    output->motor1 = (uint16_t)m1;
    output->motor2 = (uint16_t)m2;
    output->motor3 = (uint16_t)m3;
    output->motor4 = (uint16_t)m4;
}
