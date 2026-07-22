#ifndef BMI270_REG_H
#define BMI270_REG_H

#ifdef __cplusplus
extern "C" {
#endif

/*=========================================================
 * CHIP INFORMATION
 *========================================================*/

#define BMI270_CHIP_ID                 0x24

/*=========================================================
 * REGISTER MAP
 *========================================================*/

#define BMI270_CHIP_ID_REG             0x00
#define BMI270_ERR_REG                 0x02
#define BMI270_STATUS_REG              0x03
#define BMI270_AUX_X_LSB_REG           0x04

#define BMI270_ACC_X_LSB_REG           0x0C
#define BMI270_ACC_X_MSB_REG           0x0D
#define BMI270_ACC_Y_LSB_REG           0x0E
#define BMI270_ACC_Y_MSB_REG           0x0F
#define BMI270_ACC_Z_LSB_REG           0x10
#define BMI270_ACC_Z_MSB_REG           0x11

#define BMI270_GYR_X_LSB_REG           0x12
#define BMI270_GYR_X_MSB_REG           0x13
#define BMI270_GYR_Y_LSB_REG           0x14
#define BMI270_GYR_Y_MSB_REG           0x15
#define BMI270_GYR_Z_LSB_REG           0x16
#define BMI270_GYR_Z_MSB_REG           0x17

#define BMI270_SENSORTIME_0_REG        0x18
#define BMI270_SENSORTIME_1_REG        0x19
#define BMI270_SENSORTIME_2_REG        0x1A

#define BMI270_EVENT_REG               0x1B

#define BMI270_INT_STATUS_0_REG        0x1C
#define BMI270_INT_STATUS_1_REG        0x1D

#define BMI270_TEMP_LSB_REG            0x22
#define BMI270_TEMP_MSB_REG            0x23

#define BMI270_FIFO_LENGTH_0_REG       0x24
#define BMI270_FIFO_LENGTH_1_REG       0x25

#define BMI270_FIFO_DATA_REG           0x26

#define BMI270_FEAT_PAGE_REG           0x2F
#define BMI270_FEATURES_REG            0x30

#define BMI270_ACC_CONF_REG            0x40
#define BMI270_ACC_RANGE_REG           0x41

#define BMI270_GYR_CONF_REG            0x42
#define BMI270_GYR_RANGE_REG           0x43

#define BMI270_FIFO_DOWNS_REG          0x45
#define BMI270_FIFO_WTM_0_REG          0x46
#define BMI270_FIFO_WTM_1_REG          0x47

#define BMI270_FIFO_CONFIG_0_REG       0x48
#define BMI270_FIFO_CONFIG_1_REG       0x49

#define BMI270_SATURATION_REG          0x4A

#define BMI270_INT1_IO_CTRL_REG        0x53
#define BMI270_INT2_IO_CTRL_REG        0x54
#define BMI270_INT_LATCH_REG           0x55

#define BMI270_INT1_MAP_FEAT_REG       0x56
#define BMI270_INT2_MAP_FEAT_REG       0x57

#define BMI270_INT_MAP_DATA_REG        0x58

#define BMI270_INIT_CTRL_REG           0x59
#define BMI270_INIT_ADDR_0_REG         0x5B
#define BMI270_INIT_ADDR_1_REG         0x5C
#define BMI270_INIT_DATA_REG           0x5E

#define BMI270_INTERNAL_STATUS_REG     0x21

#define BMI270_PWR_CONF_REG            0x7C
#define BMI270_PWR_CTRL_REG            0x7D

#define BMI270_CMD_REG                 0x7E

/*=========================================================
 * COMMANDS
 *========================================================*/

#define BMI270_CMD_SOFT_RESET          0xB6

#ifdef __cplusplus
}
#endif

#endif
