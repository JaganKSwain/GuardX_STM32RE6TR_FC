# Comprehensive Firmware Bug Fixes & Refactoring Plan

This implementation plan systematically addresses the 18 architectural, safety, driver, and algorithmic bugs identified across the STM32G473 FC firmware codebase.

---

## User Review Required

> [!IMPORTANT]
> **ESC PWM Frequency and Resolution**:
> `TIM8` was configured with Prescaler = 0, ARR = 169 (1 MHz PWM signal frequency), mapping 0..1000 to 0..1µs pulse width. Standard PWM ESCs expect 50Hz–400Hz with 1000µs–2000µs high pulse widths.
> We propose updating `TIM8` Prescaler = 169 (1 MHz timer clock, 1 tick = 1µs) and ARR = 19999 (50 Hz frame period), mapping 0..1000 throttle to 1000µs..2000µs pulse width. (Alternatively, 400Hz with ARR=2499).

> [!WARNING]
> **Watchdog (IWDG) Feeding Strategy**:
> `IWDG` has a 512ms timeout and was never fed in `App_Run()`. Furthermore, SPI/I2C calls with `HAL_MAX_DELAY` can lock up execution and trigger system resets.
> We will add explicit `HAL_IWDG_Refresh(&hiwdg)` calls in the primary loop of `App_Run()` and replace all `HAL_MAX_DELAY` bus transactions with finite timeouts (e.g. 10ms–50ms).

---

## Open Questions

> [!NOTE]
> 1. **GPS Reception Protocol**: Should GPS use UART DMA with Idle Line Interrupt (`HAL_UARTEx_ReceiveToIdle_DMA`) on USART3 for non-blocking line parsing into `GPS_ProcessBuffer`?
> 2. **ESC Signal Protocol**: Do your ESCs expect standard 50Hz PWM (1ms–2ms pulse width) or 400Hz fast PWM?

---

## Proposed Changes

---

### Component 1: Main Control Loop & Watchdog

#### [MODIFY] [main.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/main.c)
- Wrap `App_Run()` in a `while (1)` loop inside `main()`.

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Add `HAL_IWDG_Refresh(&hiwdg)` inside `App_Run()`.
- Record return status of all peripheral/sensor initializations in `App_Init()` and manage system health flags.
- Fix altitude estimator update: Convert IMU body accel Z from $g$ to $\text{m/s}^2$ and project body acceleration into earth-frame vertical $a_z$ using AHRS attitude quaternion/rotation matrix before subtracting $9.81\,\text{m/s}^2$.

---

### Component 2: Hardware Peripherals (SPI, I2C, Timers, DMA, GPIO)

#### [MODIFY] [spi.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/spi.c)
- Change PA4 (`IMU_SP1_NSS`) and PB12 (`SPI2_NSS`) pin configurations in `HAL_SPI_MspInit` from `GPIO_MODE_AF_PP` to `GPIO_MODE_OUTPUT_PP` to allow manual software Chip Select control.

#### [MODIFY] [tim.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/tim.c)
- Reconfigure `TIM8` Prescaler = 169 (1 tick = 1µs) and Period ARR = 19999 (50Hz PWM) for standard 1ms–2ms ESC control.

#### [MODIFY] [dma.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/dma.c)
- Set distinct DMA IRQ priorities (e.g. priority 2,0 for USART/SPI DMA) so they don't compete with fault handlers.

#### [MODIFY] [gpio.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/gpio.c)
- Clean up unused EXTI pin definitions or bind callbacks for PC13/PB0/PB1/PD2.

---

### Component 3: Sensor & Peripheral Drivers

#### [MODIFY] [spi_driver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/spi_driver.c)
- Replace `HAL_MAX_DELAY` with a finite timeout (e.g., 20ms).

#### [MODIFY] [i2c_driver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/i2c_driver.h) / [i2c_driver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/i2c_driver.c)
- Replace `HAL_MAX_DELAY` with a 20ms timeout and implement bus recovery on timeout.

#### [MODIFY] [bmi270_port.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/BMI270/bmi270_port.c)
- Replace variable-length arrays (`uint8_t tx[len + 1]`) with fixed-size bounded stack buffers (`uint8_t tx[64]`).
- Replace `HAL_MAX_DELAY` with a 20ms timeout.

#### [MODIFY] [atecc608b_driver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ATECC608B/atecc608b_driver.c)
- Resolve duplicate `hal_i2c_control` symbol clash with CryptoAuthLib by marking or unifying weak/extern bindings.
- Replace `HAL_MAX_DELAY` with 50ms timeout.

#### [MODIFY] [esc.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ESC/esc.c)
- Check return status of `HAL_TIM_PWM_Start()`.
- Update pulse width math to output 1000µs + throttle (0..1000µs) for standard ESC input.

#### [MODIFY] [gps.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/GPS/gps.c) & [stm32g4xx_it.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Src/stm32g4xx_it.c)
- Initialize UART DMA reception on USART3 in `GPS_Init()` and handle USART3 interrupt in `stm32g4xx_it.c` to continuously pass incoming NMEA data to `GPS_ProcessBuffer()`.
- Replace `strtok_r` with a custom thread-safe string tokenizer if toolchain compatibility is restricted.

#### [DELETE] / [MODIFY] [spi_bus.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Communication/SPI/spi_bus.c)
- Consolidate duplicate SPI helper functions into `spi_driver.c`.

---

### Component 4: Controls & Navigation

#### [MODIFY] [flight_control.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/flight_control.c)
- Add missing NULL pointer check for `ahrs` in `FlightControl_Update()`.
- Reset PID state when transitioning from disarmed to armed (`!fc->is_armed && armed`).

#### [MODIFY] [rc_receiver.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Communication/rc_receiver.h)
- Align throttle comments and API contract to consistent 0..1000 integer range.

---

## Verification Plan

### Automated Build Verification
- Compile code using GCC ARM Toolchain / Makefile / STM32CubeIDE to confirm:
  1. Zero warnings / compilation errors.
  2. No duplicate symbol linker errors (`hal_i2c_control`).

### Manual Bench & Runtime Testing
1. **Watchdog Verification**: Run flight loop and ensure IWDG does not trigger reset during normal execution.
2. **Motor Output**: Measure PWM signal pulse width on TIM8 channels with oscilloscope/logic analyzer to verify 1000µs–2000µs pulse output.
3. **SPI CS Toggle**: Verify PA4 and PB12 transition cleanly between HIGH and LOW during SPI transfers.
4. **GPS Streaming**: Feed NMEA strings into USART3 RX and verify `gps_data` fields update automatically.
