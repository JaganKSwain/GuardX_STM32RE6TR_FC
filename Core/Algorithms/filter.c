#include "filter.h"

float invSqrt(float x)
{
    if (x <= 0.0f) return 0.0f;
    
    /* Use standard C library sqrtf with single-precision float for FPU hardware acceleration */
    return 1.0f / sqrtf(x);
}

/* PT1 Filter Implementation */
void PT1Filter_Init(PT1Filter_t *filter, float cutoff_freq_hz, float dt)
{
    if (filter == NULL) return;
    filter->state = 0.0f;
    if (cutoff_freq_hz > 0.0f)
    {
        filter->rc = 1.0f / (2.0f * 3.14159265358979323846f * cutoff_freq_hz);
    }
    else
    {
        filter->rc = 0.0f;
    }
}

float PT1Filter_Update(PT1Filter_t *filter, float input, float dt)
{
    if (filter == NULL) return input;
    if (filter->rc <= 0.0f || dt <= 0.0f)
    {
        filter->state = input;
        return input;
    }
    
    float alpha = dt / (filter->rc + dt);
    filter->state += alpha * (input - filter->state);
    return filter->state;
}

/* Biquad LPF Implementation (Butterworth 2nd order) */
void BiquadFilter_InitLPF(BiquadFilter_t *filter, float cutoff_freq_hz, float sample_rate_hz)
{
    if (filter == NULL) return;
    
    filter->x1 = filter->x2 = 0.0f;
    filter->y1 = filter->y2 = 0.0f;

    if (cutoff_freq_hz <= 0.0f || sample_rate_hz <= 0.0f)
    {
        filter->b0 = 1.0f;
        filter->b1 = filter->b2 = filter->a1 = filter->a2 = 0.0f;
        return;
    }

    float omega = 2.0f * 3.14159265358979323846f * cutoff_freq_hz / sample_rate_hz;
    float sn = sinf(omega);
    float cs = cosf(omega);
    float alpha = sn / (2.0f * 0.70710678118654752440f); /* Q = 1/sqrt(2) */

    float b0 = (1.0f - cs) / 2.0f;
    float b1 = 1.0f - cs;
    float b2 = (1.0f - cs) / 2.0f;
    float a0 = 1.0f + alpha;
    float a1 = -2.0f * cs;
    float a2 = 1.0f - alpha;

    filter->b0 = b0 / a0;
    filter->b1 = b1 / a0;
    filter->b2 = b2 / a0;
    filter->a1 = a1 / a0;
    filter->a2 = a2 / a0;
}

float BiquadFilter_Update(BiquadFilter_t *filter, float input)
{
    if (filter == NULL) return input;

    float result = filter->b0 * input + filter->b1 * filter->x1 + filter->b2 * filter->x2
                   - filter->a1 * filter->y1 - filter->a2 * filter->y2;

    filter->x2 = filter->x1;
    filter->x1 = input;
    filter->y2 = filter->y1;
    filter->y1 = result;

    return result;
}
