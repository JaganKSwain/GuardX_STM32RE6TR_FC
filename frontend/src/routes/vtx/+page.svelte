<script lang="ts">
  import { onMount } from 'svelte';
  import { serialController, type TelemetryFrame } from '$lib/serial';

  let vtxBand = 'Raceband';
  let vtxChannel = 1; // 5658 MHz
  let vtxPower = '25mW'; // 25mW, 200mW, 600mW

  const bands = ['Band A', 'Band B', 'Band E', 'Fatshark', 'Raceband'];
  const frequencies = [5658, 5695, 5732, 5769, 5806, 5843, 5880, 5917];

  let telemetry: TelemetryFrame = {
    connected: true,
    roll: 1.2, pitch: -0.5, yaw: 180.0,
    altitude: 12.4, latitude: 12.9716, longitude: 77.5946,
    batteryVoltage: 15.6, batteryCurrent: 14.2, batteryPercent: 82,
    armed: true, flightMode: 'Angle',
    fixQuality: 3, satellites: 14,
    accelX: 0, accelY: 0, accelZ: 1.0,
    gyroX: 0, gyroY: 0, gyroZ: 0,
    baroPressure: 101300, magHeading: 180.0
  };

  onMount(() => {
    serialController.onTelemetry((data) => {
      telemetry = data;
    });
  });

  function updateVTX() {
    console.log(`Setting RTC6705 VTX to ${vtxBand} Ch${vtxChannel} (${frequencies[vtxChannel-1]} MHz) @ ${vtxPower}`);
  }
</script>

<div class="vtx-page">
  <div class="page-header">
    <div>
      <h2>RTC6705 VTX CONTROL & LIVE FPV CAMERA</h2>
      <p class="subtitle">Configure Analog 5.8GHz VTX Band/Channel/Power & Monitor Live Video OSD Overlay</p>
    </div>
  </div>

  <div class="vtx-grid">
    <!-- FPV Live Video Feed Player with Telemetry OSD -->
    <div class="card video-card">
      <div class="video-container">
        <!-- Live Video Element (Fallback to simulated camera canvas) -->
        <div class="simulated-fpv">
          <div class="osd-overlay">
            <div class="osd-top">
              <span class="osd-item">FPV CAM [RTC6705 {vtxBand} CH{vtxChannel}]</span>
              <span class="osd-item">{frequencies[vtxChannel-1]} MHz</span>
              <span class="osd-item">{vtxPower}</span>
            </div>

            <div class="osd-center">
              <div class="osd-crosshair"></div>
            </div>

            <div class="osd-bottom">
              <span class="osd-item font-mono">BAT: {telemetry.batteryVoltage.toFixed(1)}V</span>
              <span class="osd-item font-mono">ALT: {telemetry.altitude.toFixed(1)}m</span>
              <span class="osd-item font-mono">MODE: {telemetry.flightMode}</span>
              <span class="osd-item font-mono">{telemetry.armed ? 'ARMED ⚠️' : 'DISARMED'}</span>
            </div>
          </div>
        </div>
      </div>
    </div>

    <!-- RTC6705 Hardware Controls -->
    <div class="card">
      <h3 class="card-title">RTC6705 VTX CONFIGURATION</h3>

      <div class="input-group">
        <label class="input-label" for="vtx-band">FREQ BAND</label>
        <select id="vtx-band" class="input-field" bind:value={vtxBand} on:change={updateVTX}>
          {#each bands as band}
            <option value={band}>{band}</option>
          {/each}
        </select>
      </div>

      <div class="input-group mt-4">
        <label class="input-label" for="vtx-ch">CHANNEL ({frequencies[vtxChannel-1]} MHz)</label>
        <div class="ch-grid">
          {#each [1, 2, 3, 4, 5, 6, 7, 8] as ch}
            <button class={`btn ${vtxChannel === ch ? 'btn-primary' : 'btn-secondary'}`} on:click={() => { vtxChannel = ch; updateVTX(); }}>
              CH{ch} ({frequencies[ch-1]})
            </button>
          {/each}
        </div>
      </div>

      <div class="input-group mt-4">
        <label class="input-label" for="vtx-pw">TRANSMIT POWER</label>
        <div class="pw-grid">
          {#each ['25mW', '200mW', '600mW'] as pw}
            <button class={`btn ${vtxPower === pw ? 'btn-primary' : 'btn-secondary'}`} on:click={() => { vtxPower = pw; updateVTX(); }}>
              {pw}
            </button>
          {/each}
        </div>
      </div>
    </div>
  </div>
</div>

<style>
  .vtx-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
  }
  .vtx-grid {
    display: grid;
    grid-template-columns: 1.4fr 1fr;
    gap: 24px;
  }
  .mt-4 {
    margin-top: 16px;
  }
  .video-card {
    padding: 0;
    overflow: hidden;
  }
  .video-container {
    width: 100%;
    aspect-ratio: 16 / 9;
    background: #020617;
    position: relative;
  }
  .simulated-fpv {
    width: 100%;
    height: 100%;
    background: radial-gradient(circle at center, #1e293b 0%, #020617 100%);
    position: relative;
    display: flex;
    align-items: center;
    justify-content: center;
  }

  .osd-overlay {
    position: absolute;
    top: 0; left: 0; right: 0; bottom: 0;
    padding: 20px;
    display: flex;
    flex-direction: column;
    justify-content: space-between;
    pointer-events: none;
  }
  .osd-top, .osd-bottom {
    display: flex;
    justify-content: space-between;
    font-family: var(--font-mono);
    font-size: 0.85rem;
    color: #00f3ff;
    text-shadow: 0 0 8px rgba(0, 243, 255, 0.8);
    font-weight: 700;
  }
  .osd-center {
    display: flex;
    align-items: center;
    justify-content: center;
  }
  .osd-crosshair {
    width: 30px;
    height: 30px;
    border: 2px solid rgba(0, 243, 255, 0.6);
    border-radius: 50%;
    position: relative;
  }

  .ch-grid {
    display: grid;
    grid-template-columns: repeat(2, 1fr);
    gap: 8px;
  }
  .pw-grid {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 8px;
  }
</style>
