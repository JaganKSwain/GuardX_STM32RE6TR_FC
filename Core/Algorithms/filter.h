#ifndef FILTER_H
#define FILTER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <math.h>
#include <stdint.h>

/**
 * @brief Fast Inverse Square Root (1 / sqrt(x))
 */
float invSqrt(float x);

/* ------------------------------------------------------------------------- */
/* 1st-Order Low-Pass Filter (PT1)                                            */
/* ------------------------------------------------------------------------- */
typedef struct {
    float state;
    float rc;
} PT1Filter_t;

void PT1Filter_Init(PT1Filter_t *filter, float cutoff_freq_hz, float dt);
float PT1Filter_Update(PT1Filter_t *filter, float input, float dt);

/* ------------------------------------------------------------------------- */
/* 2nd-Order Biquad Low-Pass Filter                                         */
/* ------------------------------------------------------------------------- */
typedef struct {
    float b0, b1, b2;
    float a1, a2;
    float x1, x2;
    float y1, y2;
} BiquadFilter_t;

void BiquadFilter_InitLPF(BiquadFilter_t *filter, float cutoff_freq_hz, float sample_rate_hz);
float BiquadFilter_Update(BiquadFilter_t *filter, float input);

#ifdef __cplusplus
}
#endif

#endif /* FILTER_H */
