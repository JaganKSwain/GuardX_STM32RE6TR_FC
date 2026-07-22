# LV Subsystem Integration Walkthrough (SX1280 + RTC6705 on SPI2)

The **LV Subsystem (2.4 GHz LoRa Radio & 5.8 GHz Analog VTX)** has been fully implemented on **SPI2 (`hspi2`)**. Here is a breakdown of what was created and integrated:

---

## 1. Multi-Slave SPI2 Abstraction Layer
- **`Core/Drivers/spi_driver.h`** & **`Core/Drivers/spi_driver.c`**:
  - Added software Chip Select handlers for both SPI2 slave devices:
    - **SX1280 (LoRa)**: `SPI_LoRa_Select()` & `SPI_LoRa_Deselect()` (toggles `PB12` / `LoRa_NSS`).
    - **RTC6705 (VTX)**: `SPI_VTX_Select()` & `SPI_VTX_Deselect()` (toggles `PA1` / `VTX_NSS`).
  - Added SPI2 byte & buffer transfer methods: `SPI2_Transmit`, `SPI2_Receive`, and `SPI2_TransmitReceive` using `hspi2`.

---

## 2. SX1280 2.4 GHz LoRa Driver
- **`Core/Drivers/SX1280/sx1280.h`** & **`Core/Drivers/SX1280/sx1280.c`**:
  - Opcode definitions (`SET_STANDBY`, `SET_PACKET_TYPE`, `SET_RF_FREQUENCY`, `SET_TX_PARAMS`, `WRITE_BUFFER`, `SET_TX`, etc.).
  - `SX1280_Init()`: Switches device to Standby RC mode, sets packet type to LoRa, sets frequency to 2.4 GHz (2400 MHz), and configures output power to +13 dBm.
  - `SX1280_SendPacket(payload, size)`: Writes payload to FIFO and triggers single Tx mode.
  - `SX1280_GetStatus()`: Performs SPI status query.

---

## 3. RTC6705 5.8 GHz VTX Driver
- **`Core/Drivers/VTX/rtc6705.h`** & **`Core/Drivers/VTX/rtc6705.c`**:
  - 5.8 GHz frequency mapping table supporting 5 major FPV bands (Bands A, B, E, F / Fatshark, and R / Raceband, channels 1-8).
  - `RTC6705_SetFrequency(freqMhz)`: Calculates synthesizer registers $N$ and $A$ for 8 MHz reference crystal and formats the 25-bit serial data frame.
  - `RTC6705_SetBandChannel(band, channel)`: Selects band and channel.
  - `RTC6705_SetPowerMute(mute)`: Mutes/enables RF output.

---

## 4. Application Loop Integration (`Core/App/app.c`)
- **`App_Init()`**: Initializes both `SX1280_Init()` and `RTC6705_Init()`.
- **`App_Run()`**: Added periodic 500ms status check for the radio interface.

---

## Summary of Subsystems Completed
1. ✅ **IMU (BMI270)** on SPI1
2. ✅ **BMS (BMP390 Baro + LIS3MDL Mag + ATECC608B Security)** on I2C2
3. ✅ **LV (SX1280 LoRa + RTC6705 VTX)** on SPI2
