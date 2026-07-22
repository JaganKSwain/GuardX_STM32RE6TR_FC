# Segment 2: Flight Control Systems & Motor Mixer Walkthrough

Implemented real-time **Cascaded PID Control Loops**, **Anti-Windup Protection**, **D-Term Filtering**, and **Quad-X Motor Mixer Matrix** under `Core/Controls/`.

---

## 1. Control Layer Modules (`Core/Controls/`)

### A. Reusable PID Controller (`pid.h` / `pid.c`)
- **Tuning Parameters**: $K_p, K_i, K_d$, Integrator Anti-Windup Clamping Limit ($I_{max}$).
- **Derivative Low-Pass Filter**: PT1 low-pass filter on measurement derivative ($\frac{-d(PV)}{dt}$) to eliminate high-frequency noise spikes.
- **Output Saturation**: Clamps outputs within safe physical bounds (`out_min` to `out_max`).

### B. Quad-X Motor Mixer (`mixer.h` / `mixer.c`)
- **Motor Output Calculations**:
  $$M_1 = T - R + P + Y \quad (\text{Front Right, CCW})$$
  $$M_2 = T - R - P - Y \quad (\text{Rear Right, CW})$$
  $$M_3 = T + R - P + Y \quad (\text{Rear Left, CCW})$$
  $$M_4 = T + R + P - Y \quad (\text{Front Left, CW})$$
- Normalizes calculated motor commands to $0..1000$ timer PWM duty cycle values.
- Automatically zeroes all motor channels when system is disarmed.

### C. Cascaded Dual-Loop Flight Controller (`flight_control.h` / `flight_control.c`)
- **Outer Angle Loop**: Converts setpoint target Roll/Pitch angles into target angular rates (deg/s).
- **Inner Rate Loop**: High-speed PID rate loop calculating motor torque commands ($U_{\text{roll}}, U_{\text{pitch}}, U_{\text{yaw}}$).
- **Altitude Hold Loop**: Baro-assisted vertical position PID controller.

---

## 2. Integrated Flight Loop Pipeline (`Core/App/app.c`)

1. **100Hz Fast Loop**:
   - Reads BMI270 6-DOF IMU.
   - Filters Gyro & Accel signals.
   - Computes Mahony Quaternion Attitude State.
   - Evaluates Cascaded Angle & Rate PID Controllers.
   - Mixes Motor commands & updates `TIM8` ESC Compare Registers (`ESC_SetMotors`).
2. **50Hz Loop**:
   - Samples Barometer & Magnetometer, updates Altitude Estimator.
3. **10Hz Loop**:
   - Reads GPS data & Battery voltage.
   - Broadcasts Wi-Fi telemetry to ESP32.
