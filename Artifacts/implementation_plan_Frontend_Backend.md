# SvelteKit GCS Frontend & Embedded Rust (Embassy) Flight Controller Plan

This implementation plan outlines the architecture and step-by-step roadmap for building the **Ground Control Station (GCS) Frontend in SvelteKit** and the **Embedded Rust (Embassy) Firmware Backend** for the STM32G473 Flight Controller.

---

## Architecture Overview

```
 ┌─────────────────────────────────────────────────────────────────────────────┐
 │                      SVELTEKIT GCS FRONTEND (WEB / TAURI)                   │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │  3D Attitude/HUD  │ │ Sensor Plotter    │ │ PID & Flight Mode Config   │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │ WebUSB/DFU Flasher│ │ Camera Feed (FPV) │ │ Battery & GPS Monitor       │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 └──────────────────────────────────┬──────────────────────────────────────────┘
                                    │ WebSerial / WebUSB / Wi-Fi WebSocket / UDP
 ┌──────────────────────────────────▼──────────────────────────────────────────┐
 │                      EMBEDDED RUST (EMBASSY) FIRMWARE                        │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │ embassy-stm32 (G4)│ │ Async Task Exec   │ │ Binary Protocol Telemetry   │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 │ ┌───────────────────┐ ┌───────────────────┐ ┌─────────────────────────────┐ │
 │ │ Sensor Drivers    │ │ Cascaded PIDs     │ │ PWM ESC Engine (TIM8)       │ │
 │ │ (BMI270, BMP390..)│ │ (Angle + Rate)    │ │                             │ │
 │ └───────────────────┘ └───────────────────┘ └─────────────────────────────┘ │
 └─────────────────────────────────────────────────────────────────────────────┘
```

---

## User Review Required

> [!IMPORTANT]
> **SvelteKit Project Location**:
> We will generate the SvelteKit frontend in `frontend/` within the repository root `c:\Users\jagan\OneDrive\Documents\STM32\STM32G473R6_FC\frontend`.

> [!NOTE]
> **Embedded Rust (Embassy) Setup**:
> We will create an `firmware_rust/` directory containing the `Cargo.toml`, `memory.x`, and Embassy async task codebase targeting `thumbv7em-none-eabihf` for STM32G473.

---

## Open Questions

> [!NOTE]
> 1. **Camera Feed Source**: Will the camera video stream originate from the ESP32 (MJPEG/RTSP stream over Wi-Fi) or a local USB/UVC frame grabber connected to the GCS machine?
> 2. **Flashing Method**: Should the Web UI support direct browser flashing using **WebUSB DFU** (ST DFU Bootloader) or **WebSerial bootloader protocol** over UART/ESP32?

---

## Proposed Changes

---

### Component 1: SvelteKit Ground Control Station (GCS) Frontend

#### [NEW] [frontend/](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend)
Initialize SvelteKit project with Vanilla CSS, TypeScript, and modern telemetry components.

#### [NEW] [frontend/src/lib/components/AttitudeIndicator.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/AttitudeIndicator.svelte)
- 3D Canvas / Horizon gauge rendering real-time Roll, Pitch, and Yaw orientation from AHRS telemetry.

#### [NEW] [frontend/src/lib/components/SensorPlotter.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/SensorPlotter.svelte)
- Real-time multi-axis oscilloscope charts for IMU (Accel X/Y/Z, Gyro X/Y/Z), Barometer altitude, and Magnetometer heading.

#### [NEW] [frontend/src/lib/components/PIDConfigurator.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/PIDConfigurator.svelte)
- Interactive tuning controls for Roll, Pitch, Yaw (Angle P/I/D and Rate P/I/D gains) with live parameter write & flash saving.

#### [NEW] [frontend/src/lib/components/BatteryMonitor.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/BatteryMonitor.svelte)
- Battery voltage (V), current (A), power (W), cell count, and percentage HUD with low-voltage alert warnings.

#### [NEW] [frontend/src/lib/components/FlightModes.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/FlightModes.svelte)
- Flight mode status badges (Acro, Angle, AltHold), arming state, failsafe indicators, and emergency disarm trigger.

#### [NEW] [frontend/src/lib/components/CameraStream.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/CameraStream.svelte)
- Video player component supporting live FPV video stream (MJPEG/WebRTC) with overlaid telemetry OSD.

#### [NEW] [frontend/src/lib/components/FirmwareFlasher.svelte](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/frontend/src/lib/components/FirmwareFlasher.svelte)
- WebSerial / WebUSB DFU image flashing tool with binary dropzone, flash memory progress bar, and reboot trigger.

---

### Component 2: Embedded Rust (Embassy) Firmware Backend

#### [NEW] [firmware_rust/Cargo.toml](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/Cargo.toml)
- Cargo manifest configuring `embassy-stm32` (with feature `stm32g473rb`), `embassy-executor`, `embassy-time`, `cortex-m`, `cortex-m-rt`.

#### [NEW] [firmware_rust/memory.x](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/memory.x)
- STM32G473RBT6 memory map layout (128KB Flash, 32KB SRAM1, 16KB SRAM2, 32KB CCMRAM).

#### [NEW] [firmware_rust/src/main.rs](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/firmware_rust/src/main.rs)
- Async Embassy tasks for:
  - IMU sampling & Mahony AHRS filter task (100Hz)
  - Barometer & Magnetometer task (50Hz)
  - Cascaded PID control loop task (100Hz)
  - Fast PWM ESC motor task (TIM8 CH1-4)
  - WebSerial / Telemetry bridge task

---

## Verification Plan

### Automated Tests & Builds
- Run `npm run build` inside `frontend/` to ensure zero SvelteKit/TypeScript errors.
- Run `cargo check --target thumbv7em-none-eabihf` inside `firmware_rust/` to verify Embedded Rust clean build.

### Manual Verification
- Test SvelteKit frontend in browser (Chrome/Edge with WebSerial enabled) to verify real-time dashboard rendering, PID sliders, 3D attitude indicator, and firmware flashing interface.
