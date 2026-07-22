# Implementation Plan - Segment 1: Sensor Fusion & State Estimation Algorithms

Implement real-time high-performance **Sensor Fusion**, **Signal Filtering**, and **Attitude/Altitude Estimation** algorithms under `Core/Algorithms/` for the STM32G473R6 flight controller.

---

## User Review Required

> [!IMPORTANT]
> **Math Precision & Execution Speed**:
> The STM32G473 MCU includes a Hardware Single-Precision FPU (Cortex-M4F) running at up to 170MHz. All trigonometric and vector normalization calculations are optimized to use single-precision floating point (`float`, `arm_math.h` / fast `invSqrt`) to guarantee real-time execution in $<50\mu\text{s}$ per 1kHz loop tick.

---

## Proposed Changes

### Core Algorithms Layer (`Core/Algorithms/`)

#### [NEW] [filter.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/filter.h) / [filter.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/filter.c)
- Implement **1st-Order Low-Pass Filter (PT1)** and **Biquad 2nd-Order Low-Pass Filter**.
- Used to suppress frame motor vibration noise on IMU gyro & accel channels.
- Includes fast inverse square-root (`invSqrt`) utility.

#### [NEW] [ahrs.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/ahrs.h) / [ahrs.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/ahrs.c)
- **Mahony AHRS Quaternion Estimation Engine**:
  - Fuses 3-axis Accelerometer, 3-axis Gyroscope, and 3-axis Magnetometer.
  - Dynamically updates 4D Quaternion $q = [q_0, q_1, q_2, q_3]^T$.
  - Computes Euler angles: **Roll ($\phi$)**, **Pitch ($\theta$)**, and **Yaw ($\psi$)** in degrees.
  - Automatic integral feedback ($K_p, K_i$) to eliminate gyro zero-rate bias drift.

#### [NEW] [altitude_estimator.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/altitude_estimator.h) / [altitude_estimator.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Algorithms/altitude_estimator.c)
- **Barometer + Accelerometer Complementary Altitude Estimator**:
  - Fuses BMP390 pressure altitude with earth-frame vertical acceleration ($a_z$).
  - Outputs estimated altitude ($z$ in meters) and vertical climb speed ($v_z$ in m/s).

---

### Application Layer (`Core/App/`)

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Initialize AHRS and Filters in `App_Init()`.
- Process IMU readings through Biquad filters and Mahony AHRS in 100Hz loop (`App_Run()`).
- Update live estimated Roll, Pitch, Yaw in the ESP32 telemetry packet.

---

### Project Settings (`.cproject`)

#### [MODIFY] [.cproject](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/.cproject)
- Ensure `${workspace_loc:/${ProjName}/Core/Algorithms}` is registered in the C compiler include path.

---

## Verification Plan

### Automated Build Verification
- Compile the project using arm-none-eabi-gcc in STM32CubeIDE (`make -j24 all`).
- Verify **0 Errors and 0 Warnings**.

### Manual / System Verification
- Inspect generated object sizes (`arm-none-eabi-size`) to ensure low memory footprint.
