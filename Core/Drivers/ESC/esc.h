#ifndef ESC_H
#define ESC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

/* Number of Motors */
#define ESC_NUM_MOTORS 4

/* Throttle Range Constants */
#define ESC_THROTTLE_MIN 0
#define ESC_THROTTLE_MAX 1000

/* Status Enum */
typedef enum {
    ESC_OK = 0,
    ESC_ERROR = 1,
    ESC_DISARMED = 2
} ESC_Status_t;

/* API Functions */
ESC_Status_t ESC_Init(void);
void ESC_Arm(void);
void ESC_Disarm(void);
bool ESC_IsArmed(void);
ESC_Status_t ESC_SetMotor(uint8_t motor_index, uint16_t throttle);
ESC_Status_t ESC_SetMotors(uint16_t m1, uint16_t m2, uint16_t m3, uint16_t m4);

#ifdef __cplusplus
}
#endif

#endif /* ESC_H */
