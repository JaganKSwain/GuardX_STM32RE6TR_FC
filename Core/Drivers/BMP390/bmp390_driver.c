#include "bmp390_driver.h"
#include "Bosch/bmp3.h"
#include "i2c_driver.h"
#include <math.h>

static struct bmp3_dev bmp390;
static struct bmp3_settings settings;

/* Bosch API Callbacks */
static int8_t BMP390_I2C_Read(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    uint8_t dev_addr = *(uint8_t*)intf_ptr;
    return I2C_ReadReg(dev_addr, reg_addr, reg_data, (uint16_t)len) == I2C_OK ? 0 : -1;
}

static int8_t BMP390_I2C_Write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr)
{
    uint8_t dev_addr = *(uint8_t*)intf_ptr;
    /* HAL I2C write reg expects non-const pointer, we can cast */
    return I2C_WriteReg(dev_addr, reg_addr, (uint8_t*)reg_data, (uint16_t)len) == I2C_OK ? 0 : -1;
}

static void BMP390_Delay_Us(uint32_t period, void *intf_ptr)
{
    (void)intf_ptr;
    HAL_Delay((period + 999U) / 1000U);
}

BMP390_Status_t BMP390_Init(void)
{
    static uint8_t dev_addr = BMP390_I2C_ADDR;

    bmp390.intf = BMP3_I2C_INTF;
    bmp390.read = BMP390_I2C_Read;
    bmp390.write = BMP390_I2C_Write;
    bmp390.delay_us = BMP390_Delay_Us;
    bmp390.intf_ptr = &dev_addr;

    if (bmp3_init(&bmp390) != BMP3_OK)
    {
        /* Try alt address */
        dev_addr = 0x77;
        if (bmp3_init(&bmp390) != BMP3_OK)
        {
            return BMP390_ERROR;
        }
    }

    settings.int_settings.drdy_en = BMP3_ENABLE;
    settings.press_en = BMP3_ENABLE;
    settings.temp_en = BMP3_ENABLE;

    settings.odr_filter.press_os = BMP3_OVERSAMPLING_8X;
    settings.odr_filter.temp_os = BMP3_OVERSAMPLING_2X;
    settings.odr_filter.odr = BMP3_ODR_25_HZ;
    settings.odr_filter.iir_filter = BMP3_IIR_FILTER_COEFF_3;

    uint16_t settings_sel = BMP3_SEL_PRESS_EN | BMP3_SEL_TEMP_EN | BMP3_SEL_PRESS_OS | BMP3_SEL_TEMP_OS | BMP3_SEL_ODR | BMP3_SEL_IIR_FILTER | BMP3_SEL_DRDY_EN;

    if (bmp3_set_sensor_settings(settings_sel, &settings, &bmp390) != BMP3_OK)
    {
        return BMP390_ERROR;
    }

    settings.op_mode = BMP3_MODE_NORMAL;
    if (bmp3_set_op_mode(&settings, &bmp390) != BMP3_OK)
    {
        return BMP390_ERROR;
    }

    return BMP390_OK;
}

BMP390_Status_t BMP390_ReadSensor(BMP390_Data_t *data)
{
    struct bmp3_data sensor_data;

    if (bmp3_get_sensor_data(BMP3_PRESS | BMP3_TEMP, &sensor_data, &bmp390) != BMP3_OK)
    {
        return BMP390_ERROR;
    }

    data->temperature = sensor_data.temperature;
    data->pressure = sensor_data.pressure; // Pascals

    /* Standard barometric formula for altitude: 
     * h = 44330 * (1 - (P/P0)^(1/5.255))
     * Using P0 = 101325.0 Pa
     */
    data->altitude = 44330.0f * (1.0f - powf(data->pressure / 101325.0f, 0.1902949f));

    return BMP390_OK;
}
