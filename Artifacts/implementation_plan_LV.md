# LV Subsystem Implementation Plan (SX1280 LoRa + RTC6705 VTX on SPI2)

## Goal Description
Implement the firmware drivers and application integration for the **LV (Radio & Video Transmission)** subsystem operating on the shared **SPI2 (`hspi2`)** bus:
1. **SX1280**: 2.4 GHz LoRa Transceiver (Software Chip Select on `PB12` / `LoRa_NSS`, EXTI on `PB0` / `LoRa_INT`).
2. **RTC6705**: 5.8 GHz Analog VTX Synthesizer/Modulator (Software Chip Select on `PA1` / `VTX_NSS`).

---

## User Review Required

> [!IMPORTANT]
> **Shared SPI2 Bus Isolation**:
> Both the SX1280 and RTC6705 share SPI2 (`PB13` SCK, `PB14` MISO, `PB15` MOSI). To prevent bus contention:
> - Software Chip Selects (`PB12` for LoRa, `PA1` for VTX) will be pulled `HIGH` (inactive) by default during initialization.
> - Only one Chip Select pin will be pulled `LOW` (active) during any single SPI transaction.

---

## Proposed Changes

### 1. Core SPI Driver Extension
Expand the hardware abstraction layer to support SPI2 and separate chip-select lines.

#### [MODIFY] [spi_driver.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/spi_driver.h)
#### [MODIFY] [spi_driver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/spi_driver.c)
- Add chip-select control macros/functions:
  - `SPI_LoRa_Select()`, `SPI_LoRa_Deselect()` (drives `PB12`)
  - `SPI_VTX_Select()`, `SPI_VTX_Deselect()` (drives `PA1`)
- Add SPI2 buffer read/write helper functions (`SPI2_WriteBuffer`, `SPI2_ReadBuffer`, `SPI2_Transfer`).

---

### 2. SX1280 2.4 GHz LoRa Driver

#### [NEW] [sx1280.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/SX1280/sx1280.h)
#### [NEW] [sx1280.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/SX1280/sx1280.c)
- Define SX1280 command opcodes (`SET_STANDBY`, `SET_PACKET_TYPE`, `SET_RF_FREQUENCY`, `SET_BUFFER_BASE_ADDRESS`, `READ_BUFFER`, `WRITE_BUFFER`, `GET_STATUS`).
- Implement initialization function `SX1280_Init()`:
  - Put module in Standby RC mode.
  - Set Packet Type to LoRa.
  - Set default frequency (2400 MHz / 2.4 GHz band).
  - Set default modulation parameters (Spreading Factor, Bandwidth, Coding Rate).
- Implement status check `SX1280_ReadStatus()` and packet transmit/receive functions `SX1280_SendPacket()` and `SX1280_ReceivePacket()`.

---

### 3. RTC6705 5.8 GHz VTX Driver

#### [NEW] [rtc6705.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/VTX/rtc6705.h)
#### [NEW] [rtc6705.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Drivers/VTX/rtc6705.c)
- Define 5.8 GHz Band & Channel frequency lookup tables (Bands A, B, E, F, Raceband, channels 1-8).
- Implement 25-bit SPI register formatting for RTC6705 Synthesizer registers:
  - Synthesizer Register A & B calculations for N and R dividers.
  - RF Power amplifier & Mute controls.
- Implement API functions:
  - `RTC6705_Init()`
  - `RTC6705_SetChannel(uint8_t band, uint8_t channel)`
  - `RTC6705_SetFrequency(uint16_t freq_mhz)`

---

### 4. Application Loop Integration

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Initialize SX1280 and RTC6705 drivers inside `App_Init()`.
- Add periodic state check in `App_Run()` for radio heartbeat / status check.

---

## Verification Plan

### Automated Build Verification
- Compile the project to verify clean builds without warning/error on SPI2 hardware definitions or driver headers.

### Manual Verification
- In debugging / hardware validation, verify SPI2 lines with scope/logic analyzer:
  - `PB12` (`LoRa_NSS`) toggles low ONLY during SX1280 transactions.
  - `PA1` (`VTX_NSS`) toggles low ONLY during RTC6705 register writes.
  - Confirm `SX1280_ReadStatus()` returns valid status (e.g., Standby mode `0x02` or `0x03`).
  - Confirm RTC6705 frequency register writes update the VTX channel correctly.
