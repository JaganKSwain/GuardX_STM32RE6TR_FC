# Implementation Plan - Segment 2: Flight Control Systems & Motor Mixing

Implement real-time **Cascaded PID Control Loops**, **Anti-Windup Protection**, **D-Term Low-Pass Filtering**, and **Quad-X Motor Mixer Matrix** under `Core/Controls/` for the STM32G473R6 flight controller.

---

## User Review Required

> [!IMPORTANT]
> **Cascaded Dual-Loop PID Control Loop Architecture**:
> Flight control operates via a dual-loop architecture:
> 1. **Outer Angle (Attitude) Loop**: Calculates target angular rates ($\omega_{target}$) from setpoint roll/pitch angles.
> 2. **Inner Gyro Rate Loop**: Operates directly on high-speed angular rate errors ($\omega_{measured} - \omega_{target}$) to compute motor torque outputs ($U_{roll}, U_{pitch}, U_{yaw}$).
> 3. **Quad-X Motor Mixer**: Converts $U_{\text{throttle}}, U_{\text{roll}}, U_{\text{pitch}}, U_{\text{yaw}}$ into 4 individual ESC PWM duty cycles (0..1000) for `TIM8_CCR1..CCR4`.

---

## Proposed Changes

### Controls Layer (`Core/Controls/`)

#### [NEW] [pid.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/pid.h) / [pid.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/pid.c)
- Reusable `PID_t` controller structure with:
  - $K_p, K_i, K_d$ tuning parameters.
  - Integrator Anti-Windup clamping.
  - Derivative Low-Pass Filter (PT1 D-term LPF) to eliminate high-frequency derivative noise spikes.
  - Output saturation limits.

#### [NEW] [flight_control.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/flight_control.h) / [flight_control.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/flight_control.c)
- **Cascaded Flight Controller**:
  - `FlightControl_Init()`: Sets default PID gains tuned for standard 5" quadcopter dynamics.
  - `FlightControl_Update()`: Accepts target setpoints (Roll, Pitch, Yaw, Throttle), reads AHRS state and gyro rates, computes target control commands ($U_{roll}, U_{pitch}, U_{yaw}$).

#### [NEW] [mixer.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/mixer.h) / [mixer.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Controls/mixer.c)
- **Quad-X Motor Mixer**:
  - Implements Quad-X geometry matrix:
    $$M_1 = T - R + P + Y \quad (\text{Front Right, CCW})$$
    $$M_2 = T - R - P - Y \quad (\text{Rear Right, CW})$$
    $$M_3 = T + R - P + Y \quad (\text{Rear Left, CCW})$$
    $$M_4 = T + R + P - Y \quad (\text{Front Left, CW})$$
  - Normalizes outputs to $0..1000$ range for ESC timer driver.

---

### Application Layer (`Core/App/`)

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Initialize flight controllers and mixer in `App_Init()`.
- Update control loops and dispatch motor commands to `ESC_SetMotors(...)` when armed.

---

### Project Settings (`.cproject`)

#### [MODIFY] [.cproject](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/.cproject)
- Register `${workspace_loc:/${ProjName}/Core/Controls}` in compiler include paths.

---

## Verification Plan

### Automated Build Verification
- Compile project in STM32CubeIDE (`make -j24 all`).
- Confirm **0 Errors and 0 Warnings**.
