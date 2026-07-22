# BMI270 Driver Integration Walkthrough

I have successfully completed the BMI270 driver integration and fixed the existing bugs according to our plan. Here is a summary of the changes:

## Changes Made

### 1. SPI Chip Select Bug Fix
- **`Core/Drivers/spi_driver.c`**: Updated the `SPI_IMU_Select` and `SPI_IMU_Deselect` functions to use the correct `IMU_SP1_NSS_GPIO_Port` and `IMU_SP1_NSS_Pin` macros as defined in `main.h`, replacing the hardcoded `PA15` pin.
- **`Core/Drivers/BMI270/bmi270_port.c`**: Replaced the hardcoded `HAL_GPIO_WritePin` calls for `PA15` with the `SPI_IMU_Select()` and `SPI_IMU_Deselect()` abstractions from `spi_driver.h`.

### 2. Resolved Driver Duplication
- **`Core/Drivers/BMI270/bmi270.c` & `bmi270.h`**: Deleted the incomplete custom driver wrapper. The project now correctly relies exclusively on the official Bosch driver wrapped by `bmi270_driver.c`, ensuring the required 8KB configuration blob is uploaded during initialization.

### 3. Completed Driver Implementation
- **`Core/Drivers/BMI270/bmi270_driver.c`**:
  - Implemented `BMI270_ReadAccel`, `BMI270_ReadGyro`, `BMI270_ReadTemperature`, and `BMI270_ReadSensor`.
  - These functions now fetch raw integer data using the Bosch API (`bmi2_get_sensor_data`) and convert it to floating-point values based on the configured ranges (4G for accelerometer, 2000 dps for gyroscope).
  - Added the `BMI270_Test()` function.

### 4. Application Loop Integration
- **`Core/App/app.c`**:
  - Replaced the deleted `#include "bmi270.h"` with `#include "bmi270_driver.h"`.
  - Added a global `BMI270_Data_t imu_data` structure.
  - Implemented a non-blocking, polling-based read loop in `App_Run()` that fetches sensor data every 10ms (100Hz) using `HAL_GetTick()`.

> [!NOTE]
> Regarding the EXTI pin: You are absolutely right that `PC13` is configured as an EXTI pin in `gpio.c`. However, because the NVIC (Nested Vectored Interrupt Controller) interrupt for `EXTI line[15:10]` was not enabled in CubeMX, `stm32g4xx_it.c` does not contain the `EXTI15_10_IRQHandler` function.
> 
> I have implemented a polling loop for now. Once you check the NVIC box for the EXTI line in CubeMX and regenerate the code, you can easily move the `BMI270_ReadSensor(&imu_data);` call from `App_Run()` into the `HAL_GPIO_EXTI_Callback()` function.

## Next Steps
The firmware is now ready to read from the BMI270! 
You can flash this to the board and place a breakpoint in `App_Run()` to verify that `imu_data` is populating correctly. 

Which subsystem would you like to focus on next? We can start on the **BMS (Baro/Mag on I2C2)** or the **LV (LoRa/VTX on SPI2)**.
