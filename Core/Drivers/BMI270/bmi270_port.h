#ifndef BMI270_PORT_H
#define BMI270_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "bmi2.h"

/*-------------------------------------------------------
 * PORT INITIALIZATION
 *------------------------------------------------------*/

int8_t BMI270_Port_Init(struct bmi2_dev *dev);

/*-------------------------------------------------------
 * BOSCH CALLBACKS
 *------------------------------------------------------*/

int8_t BMI270_SPI_Read(uint8_t reg_addr,
                       uint8_t *reg_data,
                       uint32_t len,
                       void *intf_ptr);

int8_t BMI270_SPI_Write(uint8_t reg_addr,
                        const uint8_t *reg_data,
                        uint32_t len,
                        void *intf_ptr);

void BMI270_DelayUs(uint32_t period,
                    void *intf_ptr);

#ifdef __cplusplus
}
#endif

#endif
