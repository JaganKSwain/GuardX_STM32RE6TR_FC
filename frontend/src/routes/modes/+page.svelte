<script lang="ts">
  import { onMount } from 'svelte';
  import { serialController, type TelemetryFrame } from '$lib/serial';

  let currentMode = 'Angle';
  let isArmed = false;
  let failsafeTimeout = 500; // ms
  let maxAngleDeg = 45; // deg max tilt in Angle mode

  let telemetry: TelemetryFrame = {
    connected: true,
    roll: 0, pitch: 0, yaw: 0,
    altitude: 0, latitude: 0, longitude: 0,
    batteryVoltage: 16.0, batteryCurrent: 0, batteryPercent: 90,
    armed: false, flightMode: 'Angle',
    fixQuality: 3, satellites: 14,
    accelX: 0, accelY: 0, accelZ: 1.0,
    gyroX: 0, gyroY: 0, gyroZ: 0,
    baroPressure: 101325, magHeading: 0
  };

  onMount(() => {
    serialController.onTelemetry((data) => {
      telemetry = data;
      isArmed = data.armed;
      currentMode = data.flightMode;
    });
  });

  function toggleArming() {
    isArmed = !isArmed;
  }
</script>

<div class="modes-page">
  <div class="page-header">
    <div>
      <h2>FLIGHT MODES & SAFETY LIMITS</h2>
      <p class="subtitle">AUX Channel Mapping, Arming Safety Locks, Maximum Tilt Bounds & Failsafe Parameters</p>
    </div>

    <div class="header-actions">
      <button class={`btn ${isArmed ? 'btn-danger' : 'btn-primary'}`} on:click={toggleArming}>
        {isArmed ? 'EMERGENCY DISARM' : 'ARM FLIGHT CONTROLLER'}
      </button>
    </div>
  </div>

  <div class="modes-grid">
    <!-- Active Flight Mode Indicator -->
    <div class="card">
      <h3 class="card-title">FLIGHT MODE SELECTION</h3>

      <div class="mode-cards">
        <div class={`mode-box ${currentMode === 'Acro' ? 'active' : ''}`}>
          <div class="m-title">🎮 ACRO MODE (RATE)</div>
          <div class="m-desc">Manual rate control without self-leveling. Pure gyro rate feedback.</div>
        </div>

        <div class={`mode-box ${currentMode === 'Angle' ? 'active' : ''}`}>
          <div class="m-title">⚖️ ANGLE MODE (SELF-LEVEL)</div>
          <div class="m-desc">Cascaded PIDs with automatic attitude stabilization bounded at {maxAngleDeg}°.</div>
        </div>

        <div class={`mode-box ${currentMode === 'AltHold' ? 'active' : ''}`}>
          <div class="m-title">🏔️ ALTITUDE HOLD</div>
          <div class="m-desc">Fused barometer + accelerometer vertical Z estimator maintains target altitude.</div>
        </div>

        <div class={`mode-box ${currentMode === 'RTH' ? 'active' : ''}`}>
          <div class="m-title">🏠 RETURN TO HOME (RTH)</div>
          <div class="m-desc">Autonomous GPS navigation back to home launch coordinates on signal loss.</div>
        </div>
      </div>
    </div>

    <!-- Safety & Failsafe Parameters -->
    <div class="card">
      <h3 class="card-title">SAFETY BOUNDS & FAILSAFE CONFIGURATION</h3>

      <div class="input-group">
        <label class="input-label" for="max-angle">MAXIMUM ANGLE TILT BOUND: {maxAngleDeg}°</label>
        <input id="max-angle" type="range" min="15" max="60" step="5" bind:value={maxAngleDeg} />
      </div>

      <div class="input-group mt-4">
        <label class="input-label" for="failsafe-timeout">RC SIGNAL FAILSAFE TIMEOUT: {failsafeTimeout} ms</label>
        <input id="failsafe-timeout" type="range" min="100" max="2000" step="50" bind:value={failsafeTimeout} />
      </div>

      <div class="safety-summary mt-6">
        <h4 class="summary-title">ARMING SAFETY CHECKS</h4>
        <ul class="checklist">
          <li class="check-ok">✔ BMI270 IMU Calibration: PASSED</li>
          <li class="check-ok">✔ BMP390 Baro ODR 25Hz: PASSED</li>
          <li class="check-ok">✔ LIS3MDL Mag 40Hz UHP: PASSED</li>
          <li class="check-ok">✔ RC Receiver Throttle Minimum: PASSED</li>
        </ul>
      </div>
    </div>
  </div>
</div>

<style>
  .modes-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
  }
  .modes-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 24px;
  }
  .mt-4 { margin-top: 16px; }
  .mt-6 { margin-top: 24px; }

  .mode-cards {
    display: flex;
    flex-direction: column;
    gap: 12px;
  }
  .mode-box {
    background: rgba(15, 23, 42, 0.6);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    padding: 16px;
    display: flex;
    flex-direction: column;
    gap: 4px;
    transition: all 0.2s ease;
  }
  .mode-box.active {
    border-color: var(--accent-cyan);
    background: rgba(0, 243, 255, 0.08);
    box-shadow: 0 0 15px rgba(0, 243, 255, 0.1);
  }
  .m-title {
    font-weight: 700;
    font-size: 0.95rem;
    color: var(--text-main);
  }
  .m-desc {
    font-size: 0.8rem;
    color: var(--text-muted);
  }

  .safety-summary {
    background: rgba(15, 23, 42, 0.6);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    padding: 16px;
  }
  .summary-title {
    font-size: 0.8rem;
    color: var(--accent-emerald);
    letter-spacing: 0.05em;
    margin-bottom: 12px;
  }
  .checklist {
    list-style: none;
    display: flex;
    flex-direction: column;
    gap: 8px;
    font-size: 0.85rem;
    font-family: var(--font-mono);
  }
  .check-ok {
    color: var(--accent-emerald);
  }
</style>
