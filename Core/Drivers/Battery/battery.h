#ifndef BATTERY_H
#define BATTERY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32g4xx_hal.h"
#include <stdbool.h>

/* Voltage Divider Coefficients (Adjust based on PCB resistor values: default ~11:1) */
#ifndef BATTERY_VOLTAGE_SCALE
#define BATTERY_VOLTAGE_SCALE   11.0f
#endif

/* Current Sensor Scale (Amps per Volt, e.g. 50.0A/V) */
#ifndef BATTERY_CURRENT_SCALE
#define BATTERY_CURRENT_SCALE   50.0f
#endif

/* Current Sensor Zero Offset Voltage (Volts) */
#ifndef BATTERY_CURRENT_OFFSET_V
#define BATTERY_CURRENT_OFFSET_V 0.0f
#endif

/* LiPo Voltage Thresholds per Cell */
#define LIPO_CELL_NOMINAL_V     3.70f
#define LIPO_CELL_FULL_V        4.20f
#define LIPO_CELL_LOW_V         3.50f
#define LIPO_CELL_CRITICAL_V    3.30f

typedef struct {
    float voltage_v;            /* Total battery voltage in Volts */
    float current_a;            /* Current draw in Amperes */
    float consumed_mah;         /* Accumulated energy consumed in mAh */
    float cell_voltage_v;       /* Average single-cell voltage */
    uint8_t cell_count;         /* Auto-detected cell count (e.g. 3S, 4S, 6S) */
    uint8_t percentage;         /* Estimated remaining capacity percentage (0-100%) */
    bool is_low_battery;        /* True if cell voltage < LIPO_CELL_LOW_V */
    bool is_critical_battery;   /* True if cell voltage < LIPO_CELL_CRITICAL_V */
} Battery_Data_t;

/**
 * @brief Initialize Battery Monitoring Subsystem & ADC Calibration
 */
void Battery_Init(void);

/**
 * @brief Read ADC channels and update Battery_Data_t metrics
 * @param data Pointer to Battery_Data_t structure
 * @param dt_seconds Elapsed time since last call in seconds (for mAh integration)
 */
void Battery_Read(Battery_Data_t *data, float dt_seconds);

#ifdef __cplusplus
}
#endif

#endif /* BATTERY_H */
