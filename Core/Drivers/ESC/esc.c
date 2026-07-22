#include "esc.h"
#include "tim.h"

static bool esc_armed = false;

ESC_Status_t ESC_Init(void)
{
    esc_armed = false;

    /* Start PWM output on TIM8 Channels 1-4 */
    if (HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1) != HAL_OK ||
        HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2) != HAL_OK ||
        HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_3) != HAL_OK ||
        HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_4) != HAL_OK)
    {
        return ESC_ERROR;
    }

    /* Set default disarmed state */
    ESC_Disarm();
    return ESC_OK;
}

void ESC_Arm(void)
{
    esc_armed = true;
}

void ESC_Disarm(void)
{
    esc_armed = false;
    /* 1000us pulse width corresponds to 0% / min throttle stop signal */
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 1000);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 1000);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_3, 1000);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_4, 1000);
}

bool ESC_IsArmed(void)
{
    return esc_armed;
}

ESC_Status_t ESC_SetMotor(uint8_t motor_index, uint16_t throttle)
{
    if (motor_index >= ESC_NUM_MOTORS) return ESC_ERROR;
    if (!esc_armed)
    {
        ESC_Disarm();
        return ESC_DISARMED;
    }

    if (throttle > ESC_THROTTLE_MAX) throttle = ESC_THROTTLE_MAX;

    /* Map throttle 0..1000 to pulse width 1000us..2000us */
    uint32_t compare = 1000 + (((uint32_t)throttle * 1000) / ESC_THROTTLE_MAX);

    switch (motor_index)
    {
        case 0: __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, compare); break;
        case 1: __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, compare); break;
        case 2: __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_3, compare); break;
        case 3: __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_4, compare); break;
        default: return ESC_ERROR;
    }

    return ESC_OK;
}

ESC_Status_t ESC_SetMotors(uint16_t m1, uint16_t m2, uint16_t m3, uint16_t m4)
{
    if (!esc_armed)
    {
        ESC_Disarm();
        return ESC_DISARMED;
    }

    ESC_Status_t status = ESC_OK;
    if (ESC_SetMotor(0, m1) != ESC_OK) status = ESC_ERROR;
    if (ESC_SetMotor(1, m2) != ESC_OK) status = ESC_ERROR;
    if (ESC_SetMotor(2, m3) != ESC_OK) status = ESC_ERROR;
    if (ESC_SetMotor(3, m4) != ESC_OK) status = ESC_ERROR;

    return status;
}
