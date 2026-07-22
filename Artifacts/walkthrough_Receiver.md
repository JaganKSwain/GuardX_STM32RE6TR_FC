# Segment 3: Receiver Integration, Flight Modes & System Safety Walkthrough

Implemented **RC Command Decoding**, **Flight Mode State Machine**, **Arming Safety Protection**, and **Crash / Failsafe Protection**.

---

## 1. Modules Implemented

### A. RC Receiver Decoder & Failsafe (`rc_receiver.h` / `rc_receiver.c`)
- Decodes 6 RC Channels ($1000..2000\mu\text{s}$ PWM): Roll, Pitch, Yaw, Throttle, AUX1 (Arming), AUX2 (Flight Mode).
- Real-time **Failsafe Monitoring**: Triggers signal-loss failsafe if no RC pulse frame is received for $> 500\text{ms}$.

### B. System Safety & Crash Protection (`safety.h` / `safety.c`)
- **Pre-Arming Safety Enforcer**:
  - `Throttle < 5%` check.
  - `Level Surface` tilt angle check ($< 25^\circ$).
  - `Battery Health` check (prevents arming if battery is critically low).
  - `RC Link` health check.
- **In-Flight Crash / Tumble Protection**:
  - Instantly disarms motors if drone tilt exceeds $80^\circ$ (crash flip detection).

### C. Flight Mode State Machine (`flight_mode.h` / `flight_mode.c`)
- **Modes Supported**:
  1. `FLIGHT_MODE_DISARMED`: Motors zeroed and PIDs reset.
  2. `FLIGHT_MODE_ACRO`: Gyro Rate Direct PID Control (Manual Acrobatic Mode).
  3. `FLIGHT_MODE_ANGLE`: Self-leveling AHRS Roll/Pitch angle control ($45^\circ$ max tilt limit).
  4. `FLIGHT_MODE_ALT_HOLD`: Barometer-assisted vertical altitude hold mode.
  5. `FLIGHT_MODE_FAILSAFE`: Automatic motor shutdown on signal loss or crash flip.

---

## 2. Integrated Flight Loop Pipeline (`Core/App/app.c`)

1. **100Hz IMU & Control Loop**:
   - Reads BMI270 $\to$ updates Biquad & PT1 filters $\to$ updates Mahony AHRS quaternions.
   - Evaluates `FlightMode_Update(...)` (Arming state, crash checks, failsafe, setpoints).
   - Executes Cascaded PIDs $\to$ mixes Quad-X motor matrix $\to$ drives `TIM8` ESC outputs.
2. **50Hz Sensor Loop**: Updates BMP390 Baro & LIS3MDL Mag complementary altitude estimation.
3. **10Hz Telemetry Loop**: Broadcasts live Wi-Fi telemetry to ESP32 co-processor.
