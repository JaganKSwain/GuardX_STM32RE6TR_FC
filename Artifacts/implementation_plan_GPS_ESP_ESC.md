# GPS, ESP32, and ESC Subsystems Implementation Plan

## Goal Description
Implement the firmware drivers and application loop integration for three key flight controller components:
1. **GPS Subsystem**: NMEA & UBX GPS parser on `USART3` (`PC10` TX, `PC11` RX, `PD2` PPS EXTI).
2. **ESP32 Subsystem**: Wi-Fi/BT Telemetry & Communication bridge on `USART2` (`PA2` TX, `PA3` RX).
3. **ESC Motor Control Subsystem**: 4-Channel Quadcopter Motor Output driver on `TIM8` (`PC6` M1, `PC7` M2, `PC8` M3, `PC9` M4) supporting PWM and DShot DMA.

---

## User Review Required

> [!IMPORTANT]
> **ESC Signal Protocol Choice**:
> `TIM8` has DMA channels (DMA1 Channels 1-4) enabled in CubeMX with Period 169.
> - **Standard PWM (50Hz - 400Hz)**: 1000us - 2000us pulse widths.
> - **DShot300 / DShot600**: High-speed digital frame protocol transmitted via DMA.
> 
> The driver will support standard motor pulse setting (`0%` to `100%` throttle) with safety disarm features (`0%` throttle when disarmed).

---

## Proposed Changes

### 1. GPS Driver Subsystem

#### [NEW] [gps.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/GPS/gps.h)
#### [NEW] [gps.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/GPS/gps.c)
- Define `GPS_Data_t` struct (Latitude, Longitude, Altitude, Satellites, Fix Status, Speed, HDOP).
- Implement UART circular buffer receive for `huart3`.
- Implement NMEA parser for `$GNGGA`, `$GNRMC`, and `$GNGSA` sentences.

---

### 2. ESP32 Communication Bridge

#### [NEW] [esp32.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ESP32/esp32.h)
#### [NEW] [esp32.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ESP32/esp32.c)
- Define `ESP32_Status_t` and telemetry packet headers.
- Implement DMA UART driver for `huart2` (115200 baud).
- Implement telemetry frame transmission function (`ESP32_SendTelemetry()`) and command receiver.

---

### 3. ESC Motor Driver

#### [NEW] [esc.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ESC/esc.h)
#### [NEW] [esc.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/ESC/esc.c)
- Configure `htim8` Channels 1-4 (`PC6`, `PC7`, `PC8`, `PC9`).
- Implement Arming/Disarming state machine.
- Implement `ESC_SetMotors(uint16_t m1, uint16_t m2, uint16_t m3, uint16_t m4)` with percentage/microseconds normalization.

---

### 4. Application Loop Integration

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Initialize GPS, ESP32, and ESC modules in `App_Init()`.
- Add periodic tasks in `App_Run()`:
  - GPS NMEA buffer processing.
  - ESP32 telemetry packet transmission (~10Hz).
  - ESC safety check & motor update loop.

---

## Verification Plan

### Automated Build Verification
- Compile the code to ensure zero compilation errors or link errors with `huart2`, `huart3`, and `htim8`.

### Manual Verification
- **GPS**: Verify parsed `GPS_Data_t` fields in debugger when NMEA string stream is supplied to `huart3`.
- **ESP32**: Verify byte output stream on `PA2` (USART2 TX).
- **ESCs**: Verify PWM/Timer Duty Cycle registers (`TIM8->CCR1` through `TIM8->CCR4`) update proportionally to input throttle commands.
