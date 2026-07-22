# SvelteKit GCS Frontend & Embedded Rust (Embassy) Architecture Walkthrough

We have created the **Ground Control Station (GCS) Web Application in SvelteKit** and the **Embedded Rust (Embassy) Firmware Framework** for the STM32G473 Flight Controller.

---

## 1. SvelteKit Ground Control Station Frontend (`frontend/`)

Located at: [`frontend/`](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend)

### Features & Pages Built:
1. **[Main Dashboard (`+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/+page.svelte)**:
   - **HTML5 Canvas 3D Attitude Horizon**: Renders live Roll, Pitch, and Yaw orientation from AHRS quaternions with sky/ground gradient and aircraft reticle.
   - **Battery & Power HUD**: Live display of Voltage (V), Current (A), Wattage (W), and percentage remaining progress bar.
   - **Barometer & GPS Summary**: Barometric altitude (m), atmospheric pressure (hPa), and GPS coordinates (° Lat / ° Lon).
   - **TIM8 Motor Bar Charts**: Real-time 400Hz PWM pulse width meters for Quad-X motors M1–M4.

2. **[Live Sensor Oscilloscope (`sensors/+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/sensors/+page.svelte)**:
   - High-frequency 100-point oscilloscope waveform plots for BMI270 3-axis Accelerometer ($g$), Gyroscope ($^\circ/\text{s}$), Barometer, and Magnetometer.

3. **[Interactive PID & Rate Tuning (`pid/+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/pid/+page.svelte)**:
   - Real-time sliders for Roll/Pitch Outer Angle P/I/D and Inner Gyro Rate P/I/D gains with instant flight controller parameter upload.

4. **[Modes & Safety Dashboard (`modes/+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/modes/+page.svelte)**:
   - Flight mode selection (Acro, Angle, AltHold, RTH), maximum angle tilt bounds, RC failsafe timeout slider, and one-click Emergency Disarm.

5. **[RTC6705 VTX & FPV Camera (`vtx/+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/vtx/+page.svelte)**:
   - Analog 5.8GHz VTX Band/Channel/Power configuration with simulated FPV camera live view and telemetry Heads-Up Display (OSD) overlay.

6. **[Dual-Mode Firmware Flasher (`flasher/+page.svelte`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/routes/flasher/+page.svelte)**:
   - **WebUSB DFU (Primary)**: Direct browser flashing via ST DFU bootloader.
   - **WebSerial Bootloader (Failsafe)**: Bootloader flashing over UART/ESP32 passthrough.
   - Drag-and-drop file upload, progress bar, sector erase logs, CRC check, and MCU reboot.

7. **[Serial & Protocol Parser (`lib/serial.ts`)](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/serial.ts)**:
   - WebSerial and WebUSB API connection manager with automatic telemetry stream decoder and fallback simulation mode.

---

## 2. Embedded Rust (Embassy) Firmware Backend (`firmware_rust/`)

Located at: [`firmware_rust/`](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust)

### Codebase Structure:
- **[Cargo.toml](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/Cargo.toml)**: Configured dependencies including `embassy-stm32` (with feature `stm32g473rb`), `embassy-executor`, `embassy-time`, `micromath`, and `defmt`.
- **[memory.x](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/memory.x)**: Memory layout definition for STM32G473RBT6 (128KB Flash, 32KB SRAM1, 16KB SRAM2, 32KB CCMRAM).
- **[src/main.rs](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/src/main.rs)**: Async Embassy tasks:
  1. `imu_ahrs_task`: Async 100Hz SPI1 read (BMI270) and 6-DOF Mahony quaternion orientation fusion.
  2. `baro_mag_task`: Async 50Hz I2C2 read (BMP390 25Hz ODR, LIS3MDL 40Hz UHP) and vertical Z altitude estimation.
  3. `flight_control_task`: Async 100Hz cascaded PID angle & rate loop with TIM8 400Hz Fast PWM motor updates.
  4. `telemetry_bridge_task`: Async WebSerial / WebUSB / ESP32 binary JSON telemetry streaming.
