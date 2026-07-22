#include "ahrs.h"
#include "filter.h"

void AHRS_Init(AHRS_State_t *state, float Kp, float Ki)
{
    if (state == NULL) return;
    
    state->q0 = 1.0f;
    state->q1 = 0.0f;
    state->q2 = 0.0f;
    state->q3 = 0.0f;

    state->roll_deg = 0.0f;
    state->pitch_deg = 0.0f;
    state->yaw_deg = 0.0f;

    state->gyro_bias_x = 0.0f;
    state->gyro_bias_y = 0.0f;
    state->gyro_bias_z = 0.0f;

    state->Kp = Kp;
    state->Ki = Ki;
}

void AHRS_UpdateIMU(AHRS_State_t *state, float gx, float gy, float gz, float ax, float ay, float az, float dt)
{
    if (state == NULL || dt <= 0.0f) return;

    float norm;
    float vx, vy, vz;
    float ex, ey, ez;
    float q0 = state->q0;
    float q1 = state->q1;
    float q2 = state->q2;
    float q3 = state->q3;

    /* Compute feedback only if accelerometer measurement is valid */
    if (!((ax == 0.0f) && (ay == 0.0f) && (az == 0.0f)))
    {
        /* Normalize accelerometer measurement */
        norm = invSqrt(ax * ax + ay * ay + az * az);
        ax *= norm;
        ay *= norm;
        az *= norm;

        /* Estimated direction of gravity in body frame */
        vx = 2.0f * (q1 * q3 - q0 * q2);
        vy = 2.0f * (q0 * q1 + q2 * q3);
        vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

        /* Error is cross product between estimated direction and measured direction of gravity */
        ex = (ay * vz - az * vy);
        ey = (az * vx - ax * vz);
        ez = (ax * vy - ay * vx);

        /* Apply integral feedback if enabled */
        if (state->Ki > 0.0f)
        {
            state->gyro_bias_x += state->Ki * ex * dt;
            state->gyro_bias_y += state->Ki * ey * dt;
            state->gyro_bias_z += state->Ki * ez * dt;

            gx += state->gyro_bias_x;
            gy += state->gyro_bias_y;
            gz += state->gyro_bias_z;
        }

        /* Apply proportional feedback */
        gx += state->Kp * ex;
        gy += state->Kp * ey;
        gz += state->Kp * ez;
    }

    /* Integrate rate of change of quaternion */
    gx *= (0.5f * dt);
    gy *= (0.5f * dt);
    gz *= (0.5f * dt);

    float qa = q0;
    float qb = q1;
    float qc = q2;

    q0 += (-qb * gx - qc * gy - q3 * gz);
    q1 += (qa * gx + qc * gz - q3 * gy);
    q2 += (qa * gy - qb * gz + q3 * gx);
    q3 += (qa * gz + qb * gy - qc * gx);

    /* Normalize quaternion */
    norm = invSqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);
    state->q0 = q0 * norm;
    state->q1 = q1 * norm;
    state->q2 = q2 * norm;
    state->q3 = q3 * norm;

    /* Update Euler Angles */
    AHRS_GetEuler(state, &state->roll_deg, &state->pitch_deg, &state->yaw_deg);
}

void AHRS_UpdateMARG(AHRS_State_t *state, float gx, float gy, float gz, float ax, float ay, float az, float mx, float my, float mz, float dt)
{
    if (state == NULL || dt <= 0.0f) return;

    /* Fall back to 6-axis update if magnetometer readings are zero/invalid */
    if ((mx == 0.0f) && (my == 0.0f) && (mz == 0.0f))
    {
        AHRS_UpdateIMU(state, gx, gy, gz, ax, ay, az, dt);
        return;
    }

    float norm;
    float hx, hy, bx, bz;
    float vx, vy, vz, wx, wy, wz;
    float ex, ey, ez;
    float q0 = state->q0;
    float q1 = state->q1;
    float q2 = state->q2;
    float q3 = state->q3;

    /* Normalize accelerometer measurement */
    norm = invSqrt(ax * ax + ay * ay + az * az);
    ax *= norm;
    ay *= norm;
    az *= norm;

    /* Normalize magnetometer measurement */
    norm = invSqrt(mx * mx + my * my + mz * mz);
    mx *= norm;
    my *= norm;
    mz *= norm;

    /* Reference direction of Earth's magnetic field */
    hx = 2.0f * (mx * (0.5f - q2 * q2 - q3 * q3) + my * (q1 * q2 - q0 * q3) + mz * (q1 * q3 + q0 * q2));
    hy = 2.0f * (mx * (q1 * q2 + q0 * q3) + my * (0.5f - q1 * q1 - q3 * q3) + mz * (q2 * q3 - q0 * q1));
    bx = sqrtf(hx * hx + hy * hy);
    bz = 2.0f * (mx * (q1 * q3 - q0 * q2) + my * (q2 * q3 + q0 * q1) + mz * (0.5f - q1 * q1 - q2 * q2));

    /* Estimated direction of gravity and magnetic field */
    vx = 2.0f * (q1 * q3 - q0 * q2);
    vy = 2.0f * (q0 * q1 + q2 * q3);
    vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

    wx = 2.0f * bx * (0.5f - q2 * q2 - q3 * q3) + 2.0f * bz * (q1 * q3 - q0 * q2);
    wy = 2.0f * bx * (q1 * q2 - q0 * q3) + 2.0f * bz * (q0 * q1 + q2 * q3);
    wz = 2.0f * bx * (q0 * q2 + q1 * q3) + 2.0f * bz * (0.5f - q1 * q1 - q2 * q2);

    /* Error is sum of cross-products between estimated direction and measured direction of vectors */
    ex = (ay * vz - az * vy) + (my * wz - mz * wy);
    ey = (az * vx - ax * vz) + (mz * wx - mx * wz);
    ez = (ax * vy - ay * vx) + (mx * wy - my * wx);

    /* Apply integral feedback */
    if (state->Ki > 0.0f)
    {
        state->gyro_bias_x += state->Ki * ex * dt;
        state->gyro_bias_y += state->Ki * ey * dt;
        state->gyro_bias_z += state->Ki * ez * dt;

        gx += state->gyro_bias_x;
        gy += state->gyro_bias_y;
        gz += state->gyro_bias_z;
    }

    /* Apply proportional feedback */
    gx += state->Kp * ex;
    gy += state->Kp * ey;
    gz += state->Kp * ez;

    /* Integrate rate of change of quaternion */
    gx *= (0.5f * dt);
    gy *= (0.5f * dt);
    gz *= (0.5f * dt);

    float qa = q0;
    float qb = q1;
    float qc = q2;

    q0 += (-qb * gx - qc * gy - q3 * gz);
    q1 += (qa * gx + qc * gz - q3 * gy);
    q2 += (qa * gy - qb * gz + q3 * gx);
    q3 += (qa * gz + qb * gy - qc * gx);

    /* Normalize quaternion */
    norm = invSqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);
    state->q0 = q0 * norm;
    state->q1 = q1 * norm;
    state->q2 = q2 * norm;
    state->q3 = q3 * norm;

    /* Update Euler Angles */
    AHRS_GetEuler(state, &state->roll_deg, &state->pitch_deg, &state->yaw_deg);
}

void AHRS_GetEuler(const AHRS_State_t *state, float *roll, float *pitch, float *yaw)
{
    if (state == NULL) return;

    float q0 = state->q0;
    float q1 = state->q1;
    float q2 = state->q2;
    float q3 = state->q3;

    /* Roll (x-axis rotation) */
    float sinr_cosp = 2.0f * (q0 * q1 + q2 * q3);
    float cosr_cosp = 1.0f - 2.0f * (q1 * q1 + q2 * q2);
    float r = atan2f(sinr_cosp, cosr_cosp) * RAD_TO_DEG;

    /* Pitch (y-axis rotation) */
    float sinp = 2.0f * (q0 * q2 - q3 * q1);
    float p;
    if (fabsf(sinp) >= 1.0f)
    {
        p = copysignf(90.0f, sinp); /* Use 90 degrees if out of domain */
    }
    else
    {
        p = asinf(sinp) * RAD_TO_DEG;
    }

    /* Yaw (z-axis rotation) */
    float siny_cosp = 2.0f * (q0 * q3 + q1 * q2);
    float cosy_cosp = 1.0f - 2.0f * (q2 * q2 + q3 * q3);
    float y = atan2f(siny_cosp, cosy_cosp) * RAD_TO_DEG;

    if (roll)  *roll = r;
    if (pitch) *pitch = p;
    if (yaw)   *yaw = y;
}
