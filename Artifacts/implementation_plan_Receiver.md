# Implementation Plan - Segment 3: RC Receiver Integration, Flight Modes & System Safety

Implement **RC Receiver Command Decoding**, **Flight Mode State Machine**, **Arming Safety Checks**, and **Crash Protection / Failsafe** for the STM32G473R6 drone flight controller.

---

## User Review Required

> [!IMPORTANT]
> **Safety & Arming Logic**:
> Arming will strictly enforce 4 safety conditions:
> 1. **Throttle at Zero** ($< 5\%$ throttle input).
> 2. **Tilt Angle Limit** (Drone must be level, $< 25^\circ$ tilt angle).
> 3. **Battery Voltage Safe** (No critical low-voltage condition).
> 4. **RC Signal Present** (No failsafe signal loss).

---

## Proposed Changes

### Communication & Control Layer (`Core/Communication/` & `Core/App/`)

#### [NEW] [rc_receiver.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Communication/rc_receiver.h) / [rc_receiver.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/Communication/rc_receiver.c)
- Decodes 6 RC Channels ($1000..2000\mu\text{s}$ standard pulse width):
  - `roll`, `pitch`, `yaw`, `throttle`
  - `aux1_arm` (Arming Switch)
  - `aux2_mode` (Flight Mode Selection Switch)
- Tracks signal link health and triggers **Failsafe** if no frame is received for $> 500\text{ms}$.

#### [NEW] [flight_mode.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/flight_mode.h) / [flight_mode.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/flight_mode.c)
- **Flight Mode State Machine**:
  - `MODE_DISARMED`: Motors stopped.
  - `MODE_ACRO` (Rate Mode): Direct Gyro Rate PID control.
  - `MODE_ANGLE` (Self-Leveling): Cascaded AHRS Angle + Rate control.
  - `MODE_ALT_HOLD`: Baro-assisted altitude hold control.
  - `MODE_FAILSAFE`: Emergency motor shutoff on signal loss.

#### [NEW] [safety.h](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/safety.h) / [safety.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/safety.c)
- **Arming Safety Checks**: Enforces level tilt, zero throttle, and non-critical battery voltage before arming.
- **Crash / Tumble Protection**: Instantly disarms motors if drone tilt exceeds $80^\circ$ (crash detection).

---

### Application Layer (`Core/App/`)

#### [MODIFY] [app.c](file:///c:/Users/jagan/OneDrive/Documents/STM32/STM32G473R6_FC/Core/App/app.c)
- Integrate RC Receiver parsing, Flight Mode selection, and Safety Checks into the 100Hz loop.

---

## Verification Plan

### Automated Build Verification
- Compile project in STM32CubeIDE (`make -j24 all`).
- Confirm **0 Errors and 0 Warnings**.
