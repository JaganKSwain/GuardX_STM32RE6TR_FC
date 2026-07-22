# ⚡ GuardX STM32G473 High-Performance Flight Controller & Ground Control Station

Welcome to the **GuardX Flight Controller System** repository. This project is a state-of-the-art flight control architecture built for maximum security, real-time safety, high-frequency sensor fusion, and modern web configurability.

---

## 🚀 Project Overview & Architecture

```
 ┌─────────────────────────────────────────────────────────────────────────────┐
 │                 SVELTEKIT GROUND CONTROL STATION (FRONTEND)                 │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │  3D Attitude HUD  │ │ Live Oscilloscope │ │ PID & Flight Mode Config   │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │ Dual-Mode Flasher │ │ FPV Camera + OSD  │ │ Battery & GPS Monitoring    │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 └──────────────────────────────────┬──────────────────────────────────────────┘
                                    │ WebSerial / WebUSB / Wi-Fi WebSocket
 ┌──────────────────────────────────▼──────────────────────────────────────────┐
 │                  STM32G473 FIRMWARE ENGINES (BACKEND)                        │
 │ ┌───────────────────────────────────────┐ ┌───────────────────────────────┐ │
 │ │ Embedded Rust (Embassy Async)         │ │ C Driver Engine (STM32 HAL)   │ │
 │ │ • 100Hz Mahony AHRS Fusion            │ │ • 100Hz IMU & Cascaded PIDs   │ │
 │ │ • 50Hz Baro Altitude & Mag            │ │ • 50Hz Altitude Estimator     │ │
 │ │ • TIM8 400Hz Fast PWM ESC Engine      │ │ • Non-blocking DMA UART GPS   │ │
 │ └───────────────────────────────────────┘ └───────────────────────────────┘ │
 └─────────────────────────────────────────────────────────────────────────────┘
```

The system consists of two major sub-systems:
1. **Frontend Application**: **SvelteKit Ground Control Station (GCS)** for real-time telemetry streaming, interactive 3D attitude visualization, live PID & rate tuning, FPV video OSD, and in-browser firmware flashing via WebUSB DFU and WebSerial.
2. **Backend Firmware**:
   - **Embedded Rust (Embassy Framework)**: Async multi-task executor providing memory-safe, concurrency-guaranteed flight control.
   - **C STM32 HAL Firmware**: Production C driver stack with non-blocking timeouts, hardware watchdog integration, and low-latency cascaded PIDs.

---

## 🛠️ Hardware & Pinout Mapping

| Component / Subsystem | Interface | STM32 Pins / Peripherals | Configured Parameters |
| :--- | :--- | :--- | :--- |
| **BMI270 6-DOF IMU** | SPI1 | PA4 (CS Output), PA5 (SCK), PA6 (MISO), PA7 (MOSI) | ±4g Accel, ±2000°/s Gyro, 200Hz ODR |
| **BMP390 Barometer** | I2C2 | PA8 (SDA), PC4 (SCL) | 8x Press OS, 2x Temp OS, 25Hz ODR |
| **LIS3MDL Magnetometer** | I2C2 | PA8 (SDA), PC4 (SCL) | ±4 Gauss, 40Hz ODR, Ultra-High Performance |
| **TIM8 ESC Motor PWM** | TIM8 PWM | PC6 (M1), PC7 (M2), PC8 (M3), PC9 (M4) | Prescaler 169, Period 2499 (400Hz Fast PWM, 1000–2000µs) |
| **GPS Module** | USART3 DMA | PC10 (TX), PC11 (RX), DMA2 Ch3 | `HAL_UARTEx_ReceiveToIdle_DMA` background parsing |
| **LoRa & RTC6705 VTX** | SPI2 | PB12 (LoRa CS), PB15 (MOSI), PB14 (MISO), PB13 (SCK), PC0 (VTX CS) | Analog 5.8GHz VTX & SPI2 Telemetry |
| **ATECC608B Crypto** | I2C2 | PA8 (SDA), PC4 (SCL) | Hardware Serial & Cryptographic Authentication |
| **Watchdog** | IWDG | Internal LSI Oscillator | ~512ms timeout window, refreshed in `App_Run()` |

---

## 📋 System Guidelines & Best Practices

1. **Watchdog Safety Rule**:
   - `MX_IWDG_Init()` is called **after** sensor initialization (`App_Init()`).
   - Every peripheral transaction enforces a bounded timeout (20ms–50ms) to prevent I2C/SPI bus lockups from triggering watchdog resets.
2. **ESC Pulse Width Contract**:
   - Quad-X motor signals run at **400Hz Fast PWM** with 1.0ms (1000µs = 0% throttle) to 2.0ms (2000µs = 100% throttle) pulse widths.
3. **Attitude-Projected Altitude Estimation**:
   - Body-frame IMU acceleration is rotated into the Earth-frame vertical axis ($a_{z,\text{earth}}$) using AHRS quaternions $q_0, q_1, q_2, q_3$ before being fed to the altitude complementary filter:
     $$a_{z,\text{earth}} = (R_{31} \cdot a_x + R_{32} \cdot a_y + R_{33} \cdot a_z) \cdot 9.81 - 9.81$$
4. **Dual Flasher Safety**:
   - **WebUSB DFU** connects directly to the ST DFU ROM bootloader.
   - **WebSerial Bootloader** provides a UART/ESP32 passthrough failsafe.

---

## 🚀 Step-by-Step Execution Guide

### Prerequisites
Make sure you have the following installed on your machine:
- **Node.js** v18+ and **npm**: [nodejs.org](https://nodejs.org)
- **Rust**: [rustup.rs](https://rustup.rs)
- **Cortex-M Target**:
  ```powershell
  rustup target add thumbv7em-none-eabihf
  ```
- **ARM GCC Toolchain** & **STM32CubeIDE** (for C firmware compilation).

---

### Step 1: Running the SvelteKit Ground Control Station (Frontend)

1. Open a terminal and navigate to the `frontend/` directory:
   ```powershell
   cd frontend
   ```

2. Install Node dependencies (if not already installed):
   ```powershell
   npm install
   ```

3. Launch the development server:
   ```powershell
   npm run dev
   ```

4. Open your browser to **`http://localhost:5173`**.
   - Click **"CONNECT SERIAL / USB"** at the top right to start WebSerial telemetry or interactive simulation mode.
   - Explore Dashboard views:
     - 📊 **Dashboard (`/`)**: 3D Canvas Attitude Horizon, Battery HUD, Baro Altitude, GPS Position, and TIM8 Motor compare bars.
     - 📈 **Live Sensors (`/sensors`)**: Real-time oscilloscope for Accel, Gyro, Barometer, and Magnetometer.
     - ⚙️ **PID Tuning (`/pid`)**: Real-time sliders for Roll/Pitch/Yaw Angle & Rate gains.
     - 🛡️ **Modes & Safety (`/modes`)**: Flight mode selection, tilt bounds, failsafe timeout, and Emergency Disarm.
     - 📹 **VTX & Camera (`/vtx`)**: RTC6705 VTX Band/Channel/Power configuration with live camera OSD.
     - 💾 **Firmware Flasher (`/flasher`)**: WebUSB DFU and WebSerial drag-and-drop firmware image flasher.

---

### Step 2: Compiling & Flashing Embedded Rust (Embassy) Firmware

1. Open a terminal and navigate to the `firmware_rust/` directory:
   ```powershell
   cd firmware_rust
   ```

2. Compile the release binary:
   ```powershell
   cargo build --release
   ```

3. Flash onto the STM32G473 board:
   - **In-Browser Web Flasher**:
     1. Go to `http://localhost:5173/flasher`
     2. Drag and drop `firmware_rust/target/thumbv7em-none-eabihf/release/guardx-firmware-rust.bin`
     3. Select **WebUSB DFU** or **WebSerial Bootloader** and click **FLASH FIRMWARE**.
   - **CLI Flash (via ST-Link / probe-rs)**:
     ```powershell
     cargo run --release
     ```

---

### Step 3: Compiling C STM32 HAL Firmware (Alternative C Backend)

1. Open a terminal in the project root or use STM32CubeIDE:
   ```powershell
   make -j24 all
   ```
2. The generated ELF/HEX/BIN files will be created in the `Debug/` folder.

---

## 📁 Repository Directory Structure

```
STM32G473R6_FC/
├── README.md                      # Complete System Documentation & Guide
├── STM32G473R6_FC.ioc             # CubeMX Pinout & Hardware Source of Truth
├── Core/                          # C STM32 HAL Firmware Engine
│   ├── App/                       # High-level Application Task Loop & Health
│   ├── Algorithms/                # Filters, AHRS Mahony Fusion, PIDs, Alt Estimator
│   ├── Controls/                  # Flight Control State Machine & Motor Mixer
│   ├── Drivers/                   # BMI270, BMP390, LIS3MDL, RTC6705, SX1280, ATECC608B
│   └── Src/                       # STM32 Peripheral Initialization & IT Handlers
├── firmware_rust/                 # Embedded Rust (Embassy Async) Backend
│   ├── Cargo.toml                 # Rust Package Dependencies
│   ├── memory.x                   # Memory Linker Layout (Flash 128KB, RAM 32KB)
│   ├── .cargo/config.toml         # Cortex-M Target Linker Flags
│   └── src/main.rs                # Async Embassy Tasks (IMU, Baro, Control, Telemetry)
└── frontend/                      # SvelteKit Ground Control Station Web App
    ├── package.json               # Node Package Dependencies
    ├── vite.config.js             # Vite Build Configuration
    ├── svelte.config.js           # SvelteKit Adapter Config
    └── src/
        ├── app.css                # Glassmorphism & Dark Design System Tokens
        ├── lib/
        │   ├── serial.ts          # WebSerial & WebUSB Telemetry & Flasher Driver
        │   └── components/
        │       └── AttitudeIndicator.svelte # HTML5 3D Canvas Horizon HUD
        └── routes/                # Dashboard, Sensors, PID, Modes, VTX, Flasher Pages
```

---

## 🛡️ License & Acknowledgments

Built for the **GuardX High-Performance Flight Control Platform**. Designed with utmost care to security and performance.
"# GuardX_FC" 
