# Segment 1: Sensor Fusion & Estimation Algorithms Walkthrough

Implemented high-performance **Filtering**, **Mahony AHRS Attitude Estimation**, and **Baro-Accel Altitude Estimation** algorithms in `Core/Algorithms/`.

---

## 1. Implemented Algorithms (`Core/Algorithms/`)

### A. Digital Signal Filtering (`filter.h` / `filter.c`)
- **PT1 Low-Pass Filter**: 1st order exponential filter for accelerometer signals (`30Hz` cutoff).
- **Biquad Butterworth LPF**: 2nd order IIR filter for gyroscope signals (`80Hz` cutoff) to eliminate prop-wash motor vibrations.
- **`invSqrt(x)`**: Optimized inverse square-root for 3D vector normalization using standard single-precision hardware FPU instructions.

### B. Mahony AHRS Quaternion Attitude Filter (`ahrs.h` / `ahrs.c`)
- **State Vector**: 4D Quaternion ($q_0, q_1, q_2, q_3$), Euler Angles (Roll $\phi$, Pitch $\theta$, Yaw $\psi$), and Gyro Bias Integrator ($\mathbf{b}_g$).
- **Features**:
  - `AHRS_UpdateIMU(...)`: 6-DOF high-speed orientation estimation at 100Hz.
  - `AHRS_UpdateMARG(...)`: 9-DOF magnetometer-assisted orientation estimation at 50Hz.
  - Real-time automatic gyro bias feedback compensation ($K_p = 1.0$, $K_i = 0.05$).

### C. Altitude & Climb Rate Estimator (`altitude_estimator.h` / `altitude_estimator.c`)
- 2-State Complementary Filter combining BMP390 barometric height with vertical acceleration ($a_z - 9.81\text{m/s}^2$).
- Computes smooth estimated altitude ($z$) and climb rate ($v_z$) for altitude-hold control.

---

## 2. Application Layer Pipeline (`Core/App/app.c`)

- **100Hz Loop**: Reads BMI270 raw sensors $\to$ filters signals via Biquad & PT1 LPFs $\to$ computes Mahony Quaternion orientation $\to$ updates Roll, Pitch, Yaw.
- **50Hz Loop**: Reads BMP390 & LIS3MDL $\to$ updates 2-state Altitude Complementary Filter.
- **10Hz Telemetry**: Dispatches live filtered Roll, Pitch, Yaw, estimated altitude, GPS location, battery millivolts, and arming state to the ESP32 Wi-Fi module.
