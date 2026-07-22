#include "atecc608b_driver.h"
#include "cryptoauthlib.h"
#include "atca_hal.h"
#include "i2c_driver.h"
#include <string.h>

/* Global ATCA device instance */
static ATCAIfaceCfg cfg_atecc608b_i2c_default = {
    .iface_type             = ATCA_I2C_IFACE,
    .devtype                = ATECC608B,
    .atcai2c.slave_address  = 0xC0, /* Default 8-bit I2C address */
    .atcai2c.bus            = 2,    /* I2C2 */
    .atcai2c.baud           = 100000,
    .wake_delay             = 1500, /* 1.5ms wake delay */
    .rx_retries             = 20
};

/* High level initialization */
ATECC_Status_t ATECC608B_Init(void)
{
    ATCA_STATUS status = atcab_init(&cfg_atecc608b_i2c_default);
    if (status != ATCA_SUCCESS) {
        return ATECC_ERROR;
    }
    return ATECC_OK;
}

ATECC_Status_t ATECC608B_ReadSerial(uint8_t *serial_num)
{
    ATCA_STATUS status = atcab_read_serial_number(serial_num);
    if (status != ATCA_SUCCESS) {
        return ATECC_ERROR;
    }
    return ATECC_OK;
}

/* ========================================================================= */
/* STM32 I2C HAL implementation for CryptoAuthLib                            */
/* ========================================================================= */

ATCA_STATUS hal_i2c_init(ATCAIface iface, ATCAIfaceCfg *cfg)
{
    /* I2C is already initialized by STM32CubeMX HAL */
    (void)iface;
    (void)cfg;
    return ATCA_SUCCESS;
}

ATCA_STATUS hal_i2c_post_init(ATCAIface iface)
{
    (void)iface;
    return ATCA_SUCCESS;
}

ATCA_STATUS hal_i2c_send(ATCAIface iface, uint8_t word_address, uint8_t *txdata, int txlength)
{
    (void)word_address;
    ATCAIfaceCfg *cfg = atgetifacecfg(iface);
    uint16_t addr = cfg->atcai2c.slave_address;
    
    if (HAL_I2C_Master_Transmit(&hi2c2, addr, txdata, txlength, 50) != HAL_OK)
    {
        return ATCA_COMM_FAIL;
    }
    return ATCA_SUCCESS;
}

ATCA_STATUS hal_i2c_receive(ATCAIface iface, uint8_t word_address, uint8_t *rxdata, uint16_t *rxlength)
{
    (void)word_address;
    ATCAIfaceCfg *cfg = atgetifacecfg(iface);
    uint16_t addr = cfg->atcai2c.slave_address;

    /* Microchip requires retries on receive */
    int retries = cfg->rx_retries;
    HAL_StatusTypeDef status;

    while (retries-- > 0)
    {
        status = HAL_I2C_Master_Receive(&hi2c2, addr, rxdata, *rxlength, 50);
        if (status == HAL_OK)
        {
            return ATCA_SUCCESS;
        }
        HAL_Delay(1);
    }
    return ATCA_COMM_FAIL;
}

ATCA_STATUS hal_i2c_wake(ATCAIface iface)
{
    ATCAIfaceCfg *cfg = atgetifacecfg(iface);
    (void)cfg;
    
    uint8_t dummy = 0x00;
    HAL_I2C_Master_Transmit(&hi2c2, 0x00, &dummy, 1, 10);
    
    /* Delay for wake_delay (e.g. 1500 us -> ~2ms) */
    HAL_Delay(2);

    /* Read response from device */
    uint8_t rxdata[4];
    uint16_t rxlen = sizeof(rxdata);
    
    return hal_i2c_receive(iface, 0, rxdata, &rxlen);
}

ATCA_STATUS hal_i2c_idle(ATCAIface iface)
{
    ATCAIfaceCfg *cfg = atgetifacecfg(iface);
    uint16_t addr = cfg->atcai2c.slave_address;
    uint8_t idle_cmd = 0x02; /* ATCA_IDLE */
    
    if (HAL_I2C_Master_Transmit(&hi2c2, addr, &idle_cmd, 1, 50) != HAL_OK)
    {
        return ATCA_COMM_FAIL;
    }
    return ATCA_SUCCESS;
}

ATCA_STATUS hal_i2c_sleep(ATCAIface iface)
{
    ATCAIfaceCfg *cfg = atgetifacecfg(iface);
    uint16_t addr = cfg->atcai2c.slave_address;
    uint8_t sleep_cmd = 0x01; /* ATCA_SLEEP */
    
    if (HAL_I2C_Master_Transmit(&hi2c2, addr, &sleep_cmd, 1, 50) != HAL_OK)
    {
        return ATCA_COMM_FAIL;
    }
    return ATCA_SUCCESS;
}

__attribute__((weak)) ATCA_STATUS hal_i2c_control(ATCAIface iface, uint8_t option, void* param, size_t paramlen)
{
    (void)iface;
    (void)option;
    (void)param;
    (void)paramlen;
    return ATCA_UNIMPLEMENTED;
}

ATCA_STATUS hal_i2c_release(void *hal_data)
{
    (void)hal_data;
    return ATCA_SUCCESS;
}

ATCA_STATUS hal_i2c_discover_buses(int i2c_buses[], int max_buses)
{
    (void)i2c_buses;
    (void)max_buses;
    return ATCA_UNIMPLEMENTED;
}

ATCA_STATUS hal_i2c_discover_devices(int busNum, ATCAIfaceCfg cfg[], int *found)
{
    (void)busNum;
    (void)cfg;
    (void)found;
    return ATCA_UNIMPLEMENTED;
}

void atca_delay_us(uint32_t delay)
{
    /* Convert us to ms, minimum 1ms */
    uint32_t ms = (delay + 999) / 1000;
    HAL_Delay(ms);
}

void atca_delay_ms(uint32_t delay)
{
    HAL_Delay(delay);
}
