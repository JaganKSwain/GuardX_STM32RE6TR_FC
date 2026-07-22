<script lang="ts">
  import '../app.css';
  import { page } from '$app/stores';
  import { onMount } from 'svelte';
  import { serialController, type TelemetryFrame } from '$lib/serial';

  let connected = false;
  let telemetry: TelemetryFrame = {
    connected: false,
    roll: 0, pitch: 0, yaw: 0,
    altitude: 0, latitude: 0, longitude: 0,
    batteryVoltage: 16.2, batteryCurrent: 0, batteryPercent: 95,
    armed: false, flightMode: 'Angle',
    fixQuality: 3, satellites: 12,
    accelX: 0, accelY: 0, accelZ: 1.0,
    gyroX: 0, gyroY: 0, gyroZ: 0,
    baroPressure: 101325, magHeading: 0
  };

  onMount(() => {
    serialController.onTelemetry((data) => {
      telemetry = data;
      connected = data.connected;
    });
  });

  async function toggleConnect() {
    if (!connected) {
      connected = await serialController.connectWebSerial();
    } else {
      serialController.disconnect();
      connected = false;
    }
  }
</script>

<div class="app-container">
  <!-- Top Bar -->
  <header class="top-bar">
    <div class="brand">
      <span class="logo-icon">⚡</span>
      <span class="brand-title">GUARDX <span class="sub">GCS</span></span>
    </div>

    <!-- Status Strip -->
    <div class="status-strip">
      <div class="status-item">
        <span class="label">MODE</span>
        <span class="badge badge-cyan">{telemetry.flightMode}</span>
      </div>

      <div class="status-item">
        <span class="label">ARM STATE</span>
        <span class={`badge ${telemetry.armed ? 'badge-red' : 'badge-emerald'}`}>
          {telemetry.armed ? 'ARMED ⚠️' : 'DISARMED'}
        </span>
      </div>

      <div class="status-item">
        <span class="label">BATTERY</span>
        <span class="badge badge-amber font-mono">
          {telemetry.batteryVoltage.toFixed(1)}V ({telemetry.batteryPercent}%)
        </span>
      </div>

      <div class="status-item">
        <span class="label">GPS</span>
        <span class="badge badge-emerald font-mono">
          {telemetry.satellites} SATS (FIX {telemetry.fixQuality})
        </span>
      </div>
    </div>

    <!-- Connection Trigger -->
    <div class="connect-action">
      <button class={`btn ${connected ? 'btn-danger' : 'btn-primary'}`} on:click={toggleConnect}>
        {connected ? 'DISCONNECT' : 'CONNECT SERIAL / USB'}
      </button>
    </div>
  </header>

  <!-- Sidebar -->
  <aside class="sidebar">
    <a href="/" class={`nav-link ${$page.url.pathname === '/' ? 'active' : ''}`}>
      <span class="icon">📊</span> Dashboard
    </a>
    <a href="/sensors" class={`nav-link ${$page.url.pathname === '/sensors' ? 'active' : ''}`}>
      <span class="icon">📈</span> Live Sensors
    </a>
    <a href="/pid" class={`nav-link ${$page.url.pathname === '/pid' ? 'active' : ''}`}>
      <span class="icon">⚙️</span> PID Tuning
    </a>
    <a href="/modes" class={`nav-link ${$page.url.pathname === '/modes' ? 'active' : ''}`}>
      <span class="icon">🛡️</span> Modes & Safety
    </a>
    <a href="/vtx" class={`nav-link ${$page.url.pathname === '/vtx' ? 'active' : ''}`}>
      <span class="icon">📹</span> VTX & Camera
    </a>
    <a href="/flasher" class={`nav-link ${$page.url.pathname === '/flasher' ? 'active' : ''}`}>
      <span class="icon">💾</span> Firmware Flasher
    </a>
  </aside>

  <!-- Main View -->
  <main class="main-content">
    <slot />
  </main>
</div>

<style>
  .brand {
    display: flex;
    align-items: center;
    gap: 10px;
    font-size: 1.25rem;
    font-weight: 700;
    letter-spacing: -0.03em;
  }
  .brand-title .sub {
    color: var(--accent-cyan);
    font-weight: 400;
    font-size: 0.85rem;
    margin-left: 4px;
  }
  .status-strip {
    display: flex;
    align-items: center;
    gap: 20px;
  }
  .status-item {
    display: flex;
    align-items: center;
    gap: 8px;
  }
  .status-item .label {
    font-size: 0.75rem;
    color: var(--text-dim);
    font-weight: 600;
    letter-spacing: 0.05em;
  }
</style>
