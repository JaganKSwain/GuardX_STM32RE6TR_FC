# Complete Firmware Architecture & Subsystem Walkthrough

All 10 peripheral drivers and application integration for the **STM32G473R6 Drone Flight Controller** are complete.

---

## 1. Battery Monitoring Subsystem (`Core/Drivers/Battery/`)

- **Hardware Channels**:
  - `PA0` -> `ADC1_IN1` (Voltage Sense via ~11:1 Divider)
  - `PC0` -> `ADC1_IN6` (Current Sense via Hall Effect / Shunt Amplifier)
- **Features Implemented in `battery.h` / `battery.c`**:
  - **`Battery_Init()`**: Runs automatic ADC single-ended offset calibration.
  - **`Battery_Read(data, dt_seconds)`**:
    - Converts 12-bit ADC counts ($0..4095$) with $V_{ref} = 3.3V$.
    - Auto-detects LiPo cell count (1S through 6S).
    - Computes average single-cell voltage ($V_{cell} = V_{total} / N_{cells}$).
    - Calculates remaining battery percentage ($0-100\%$) based on LiPo discharge curves.
    - Performs real-time current integration over time ($dt$) to track total consumed capacity in **mAh**.
    - Sets safety flags (`is_low_battery` $< 3.5V/cell$, `is_critical_battery` $< 3.3V/cell$).

---

## 2. Complete Hardware & Peripheral Driver Mapping

| Subsystem | Component | Bus / Interface | Hardware Configuration / Pins | Status |
| :--- | :--- | :--- | :--- | :---: |
| **Primary IMU** | Bosch BMI270 | SPI1 | `PA5` SCK, `PA6` MISO, `PA7` MOSI, `PA4` CS | ✅ Complete |
| **Barometer** | Bosch BMP390 | I2C2 | `PA8` SDA, `PC4` SCL | ✅ Complete |
| **Magnetometer** | ST LIS3MDL | I2C2 | `PA8` SDA, `PC4` SCL | ✅ Complete |
| **Security Element** | Microchip ATECC608B | I2C2 | `PA8` SDA, `PC4` SCL | ✅ Complete |
| **Battery Monitor** | ADC Voltage & Current | ADC1 | `PA0` (V_SENSE), `PC0` (A_SENSE) | ✅ Complete |
| **2.4GHz LoRa Radio** | Semtech SX1280 | SPI2 | `PB13` SCK, `PB14` MISO, `PB15` MOSI, `PB12` CS | ✅ Complete |
| **5.8GHz VTX Transmitter** | RichWave RTC6705 | SPI2 | `PB13` SCK, `PB14` MISO, `PB15` MOSI, `PA1` CS | ✅ Complete |
| **GPS / GNSS Engine** | NMEA / UBX Engine | USART3 | `PB10` TX, `PB11` RX | ✅ Complete |
| **Wi-Fi Telemetry Bridge** | ESP32 Co-Processor | USART2 | `PA2` TX, `PA3` RX | ✅ Complete |
| **Motor PWM Control** | 4x ESC Outputs | TIM8 | `PC6` M1, `PC7` M2, `PC8` M3, `PC9` M4 | ✅ Complete |

---

## 3. Application Execution Loop (`Core/App/app.c`)

- **100Hz Task (10ms)**: Samples BMI270 6-DOF IMU (Accelerometer & Gyroscope).
- **50Hz Task (20ms)**: Samples BMP390 Barometer & LIS3MDL Magnetometer.
- **10Hz Task (100ms)**:
  - Updates GPS location (latitude, longitude, altitude, ground speed, heading).
  - Reads ADC battery voltage, current, and mAh consumption.
  - Transmits live telemetry frame to ESP32 over USART2 with real-time battery millivolts.
  - Updates ESC motor output throttle registers.
