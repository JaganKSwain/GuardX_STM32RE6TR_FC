#include "battery.h"
#include "adc.h"

static float accumulated_mah = 0.0f;

void Battery_Init(void)
{
    /* Run ADC self-calibration */
    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
    accumulated_mah = 0.0f;
}

static uint8_t DetectCellCount(float voltage_v)
{
    if (voltage_v < 5.0f) return 1;       /* 1S */
    if (voltage_v < 9.0f) return 2;       /* 2S */
    if (voltage_v < 13.0f) return 3;      /* 3S */
    if (voltage_v < 17.5f) return 4;      /* 4S */
    if (voltage_v < 22.0f) return 5;      /* 5S */
    return 6;                              /* 6S */
}

void Battery_Read(Battery_Data_t *data, float dt_seconds)
{
    if (data == NULL) return;

    uint32_t adc_val_v = 0;
    uint32_t adc_val_a = 0;

    /* Sample Channel 1 (Voltage on PA0) */
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        adc_val_v = HAL_ADC_GetValue(&hadc1);
    }

    /* Sample Channel 6 (Current on PC0) */
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        adc_val_a = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);

    /* Convert ADC 12-bit raw counts to Pin Voltages (Vref = 3.3V) */
    float pin_voltage_v = ((float)adc_val_v / 4095.0f) * 3.3f;
    float pin_voltage_a = ((float)adc_val_a / 4095.0f) * 3.3f;

    /* Calculate Battery Voltage and Current */
    data->voltage_v = pin_voltage_v * BATTERY_VOLTAGE_SCALE;
    
    float current_sense_v = pin_voltage_a - BATTERY_CURRENT_OFFSET_V;
    if (current_sense_v < 0.0f) current_sense_v = 0.0f;
    data->current_a = current_sense_v * BATTERY_CURRENT_SCALE;

    /* Integrate Current over time to calculate consumed mAh */
    if (dt_seconds > 0.0f)
    {
        accumulated_mah += (data->current_a * (dt_seconds / 3600.0f)) * 1000.0f;
    }
    data->consumed_mah = accumulated_mah;

    /* Cell level diagnostics */
    data->cell_count = DetectCellCount(data->voltage_v);
    if (data->cell_count > 0)
    {
        data->cell_voltage_v = data->voltage_v / (float)data->cell_count;
    }
    else
    {
        data->cell_voltage_v = 0.0f;
    }

    /* Remaining Percentage Estimation (Linear between 3.3V and 4.2V per cell) */
    if (data->cell_voltage_v >= LIPO_CELL_FULL_V)
    {
        data->percentage = 100;
    }
    else if (data->cell_voltage_v <= LIPO_CELL_CRITICAL_V)
    {
        data->percentage = 0;
    }
    else
    {
        float pct = ((data->cell_voltage_v - LIPO_CELL_CRITICAL_V) / (LIPO_CELL_FULL_V - LIPO_CELL_CRITICAL_V)) * 100.0f;
        data->percentage = (uint8_t)pct;
    }

    /* Low & Critical Battery Flags */
    data->is_low_battery = (data->cell_voltage_v <= LIPO_CELL_LOW_V);
    data->is_critical_battery = (data->cell_voltage_v <= LIPO_CELL_CRITICAL_V);
}
