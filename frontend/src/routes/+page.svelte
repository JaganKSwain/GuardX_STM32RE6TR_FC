<script lang="ts">
  import AttitudeIndicator from '$lib/components/AttitudeIndicator.svelte';
  import { onMount } from 'svelte';
  import { serialController, type TelemetryFrame } from '$lib/serial';

  let telemetry: TelemetryFrame = {
    connected: true,
    roll: 2.4, pitch: -1.2, yaw: 184.5,
    altitude: 14.8, latitude: 12.9716, longitude: 77.5946,
    batteryVoltage: 15.8, batteryCurrent: 12.4, batteryPercent: 88,
    armed: false, flightMode: 'Angle',
    fixQuality: 3, satellites: 14,
    accelX: 0.02, accelY: -0.01, accelZ: 0.99,
    gyroX: 0.1, gyroY: -0.2, gyroZ: 0.0,
    baroPressure: 101280, magHeading: 184.5
  };

  onMount(() => {
    serialController.onTelemetry((data) => {
      telemetry = data;
    });
  });
</script>

<div class="dashboard-grid">
  <!-- Attitude & Navigation -->
  <div class="dash-column left">
    <AttitudeIndicator roll={telemetry.roll} pitch={telemetry.pitch} yaw={telemetry.yaw} />

    <!-- Baro & GPS Summary Card -->
    <div class="card">
      <h3 class="card-title">ALTITUDE & POSITION</h3>
      <div class="grid-stats">
        <div class="stat-box">
          <span class="stat-title">BARO ALTITUDE</span>
          <div class="stat-value">{telemetry.altitude.toFixed(1)} <span class="stat-unit">m</span></div>
        </div>
        <div class="stat-box">
          <span class="stat-title">PRESSURE</span>
          <div class="stat-value font-mono">{(telemetry.baroPressure / 100).toFixed(1)} <span class="stat-unit">hPa</span></div>
        </div>
        <div class="stat-box">
          <span class="stat-title">LATITUDE</span>
          <div class="stat-value font-mono">{telemetry.latitude.toFixed(5)}°</div>
        </div>
        <div class="stat-box">
          <span class="stat-title">LONGITUDE</span>
          <div class="stat-value font-mono">{telemetry.longitude.toFixed(5)}°</div>
        </div>
      </div>
    </div>
  </div>

  <!-- Telemetry & Controls -->
  <div class="dash-column right">
    <!-- Battery & Power HUD -->
    <div class="card card-glowing">
      <h3 class="card-title">POWER & BATTERY HEALTH</h3>
      <div class="grid-stats">
        <div class="stat-box">
          <span class="stat-title">VOLTAGE</span>
          <div class="stat-value text-cyan">{telemetry.batteryVoltage.toFixed(2)} <span class="stat-unit">V</span></div>
        </div>
        <div class="stat-box">
          <span class="stat-title">CURRENT</span>
          <div class="stat-value text-amber">{telemetry.batteryCurrent.toFixed(1)} <span class="stat-unit">A</span></div>
        </div>
        <div class="stat-box">
          <span class="stat-title">POWER CONSUMPTION</span>
          <div class="stat-value font-mono">{(telemetry.batteryVoltage * telemetry.batteryCurrent).toFixed(0)} <span class="stat-unit">W</span></div>
        </div>
        <div class="stat-box">
          <span class="stat-title">ESTIMATED REMAINING</span>
          <div class="stat-value text-emerald">{telemetry.batteryPercent}%</div>
        </div>
      </div>

      <!-- Battery Bar -->
      <div class="progress-bar-bg">
        <div class="progress-bar-fill" style={`width: ${telemetry.batteryPercent}%`}></div>
      </div>
    </div>

    <!-- IMU Raw Sensor Metrics -->
    <div class="card">
      <h3 class="card-title">BMI270 6-DOF IMU REAL-TIME</h3>
      <div class="grid-stats">
        <div class="stat-box">
          <span class="stat-title">ACCEL (X, Y, Z)</span>
          <div class="stat-value font-mono font-sm">
            {telemetry.accelX.toFixed(2)}, {telemetry.accelY.toFixed(2)}, {telemetry.accelZ.toFixed(2)} <span class="stat-unit">g</span>
          </div>
        </div>
        <div class="stat-box">
          <span class="stat-title">GYRO (X, Y, Z)</span>
          <div class="stat-value font-mono font-sm">
            {telemetry.gyroX.toFixed(1)}, {telemetry.gyroY.toFixed(1)}, {telemetry.gyroZ.toFixed(1)} <span class="stat-unit">°/s</span>
          </div>
        </div>
      </div>
    </div>

    <!-- Motor Quad-X Outputs -->
    <div class="card">
      <h3 class="card-title">FAST PWM TIM8 MOTOR OUTPUTS</h3>
      <div class="motor-grid">
        <div class="motor-box">
          <span class="m-label">M1 (Front Right)</span>
          <div class="m-bar"><div class="m-fill" style="width: 45%;"></div></div>
          <span class="m-val">1450 µs</span>
        </div>
        <div class="motor-box">
          <span class="m-label">M2 (Rear Right)</span>
          <div class="m-bar"><div class="m-fill" style="width: 45%;"></div></div>
          <span class="m-val">1450 µs</span>
        </div>
        <div class="motor-box">
          <span class="m-label">M3 (Rear Left)</span>
          <div class="m-bar"><div class="m-fill" style="width: 45%;"></div></div>
          <span class="m-val">1450 µs</span>
        </div>
        <div class="motor-box">
          <span class="m-label">M4 (Front Left)</span>
          <div class="m-bar"><div class="m-fill" style="width: 45%;"></div></div>
          <span class="m-val">1450 µs</span>
        </div>
      </div>
    </div>
  </div>
</div>

<style>
  .dashboard-grid {
    display: grid;
    grid-template-columns: 360px 1fr;
    gap: 24px;
  }
  .dash-column {
    display: flex;
    flex-direction: column;
    gap: 24px;
  }
  .card-title {
    font-size: 0.85rem;
    color: var(--text-muted);
    font-weight: 700;
    letter-spacing: 0.05em;
    margin-bottom: 16px;
  }
  .text-cyan { color: var(--accent-cyan); }
  .text-amber { color: var(--accent-amber); }
  .text-emerald { color: var(--accent-emerald); }
  .font-sm { font-size: 1.1rem; }

  .progress-bar-bg {
    width: 100%;
    height: 8px;
    background: #1e293b;
    border-radius: 4px;
    margin-top: 16px;
    overflow: hidden;
  }
  .progress-bar-fill {
    height: 100%;
    background: linear-gradient(90deg, var(--accent-cyan), var(--accent-emerald));
    transition: width 0.3s ease;
  }

  .motor-grid {
    display: grid;
    grid-template-columns: repeat(2, 1fr);
    gap: 12px;
  }
  .motor-box {
    background: rgba(15, 23, 42, 0.6);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    padding: 12px;
    display: flex;
    flex-direction: column;
    gap: 6px;
  }
  .m-label {
    font-size: 0.75rem;
    color: var(--text-muted);
    font-weight: 600;
  }
  .m-bar {
    height: 6px;
    background: #1e293b;
    border-radius: 3px;
    overflow: hidden;
  }
  .m-fill {
    height: 100%;
    background: var(--accent-cyan);
  }
  .m-val {
    font-size: 0.85rem;
    font-family: var(--font-mono);
    color: var(--text-main);
  }
</style>
