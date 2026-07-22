# BMI270 Driver Implementation Plan

## Goal Description
Complete the BMI270 IMU integration, fix existing bugs, and implement a continuous read loop for sensor data.

## Open Questions
- **Interrupts:** `main.h` does not define an EXTI pin for the IMU (e.g. `PC13`). I plan to implement a polling-based read loop in `app.c` using `HAL_GetTick()`. Is this acceptable for now, or would you like to configure an EXTI pin in CubeMX first?

## Proposed Changes

### 1. Fix SPI Chip Select Bug
The current SPI driver and BMI270 port hardcode the Chip Select (NSS) to `PA15`. According to `main.h`, the correct pin is `PA4` (`IMU_SP1_NSS_Pin`).
- **`Core/Drivers/spi_driver.c`**: [MODIFY] Update `SPI_IMU_Select` and `SPI_IMU_Deselect` to use `IMU_SP1_NSS_GPIO_Port` and `IMU_SP1_NSS_Pin`.
- **`Core/Drivers/BMI270/bmi270_port.c`**: [MODIFY] Update `BMI270_SPI_Write` and `BMI270_SPI_Read` to use `IMU_SP1_NSS_GPIO_Port` and `IMU_SP1_NSS_Pin`.

### 2. Resolve Driver Duplication
Currently, there are two wrappers for the BMI270:
1. `Core/Drivers/BMI270/bmi270.c` (a lightweight, incomplete custom driver).
2. `Core/Drivers/BMI270/bmi270_driver.c` (a wrapper around the official Bosch driver).
The BMI270 *requires* an 8KB configuration blob to be uploaded during initialization for full functionality. The official Bosch driver handles this automatically, while the custom one does not.
- **`Core/Drivers/BMI270/bmi270.c`**: [DELETE] Remove the incomplete custom wrapper to avoid naming conflicts (`BMI270_Init`).
- **`Core/Drivers/BMI270/bmi270.h`**: [DELETE] Remove the corresponding header.

### 3. Complete the Official Driver Wrapper
- **`Core/Drivers/BMI270/bmi270_driver.c`**: [MODIFY]
  - Add the `BMI270_Test()` function.
  - Implement `BMI270_ReadAccel`, `BMI270_ReadGyro`, `BMI270_ReadTemperature`, and `BMI270_ReadSensor` by calling the Bosch API (`bmi270_get_sensor_data`).

### 4. Implement Application Loop
- **`Core/App/app.c`**: [MODIFY]
  - Include `bmi270_driver.h`.
  - Update `App_Init()` to initialize the sensor.
  - Create a non-blocking delay in `App_Run()` using `HAL_GetTick()` to fetch and store sensor data at 100Hz or 200Hz.

## Verification Plan
### Automated Tests
- N/A

### Manual Verification
- Review the code changes for correctness.
- You will need to flash the board and use a debugger/SWO to verify that the `BMI270_Init()` succeeds (it should return 0) and that realistic values are populated in the sensor data structures during `App_Run()`.
