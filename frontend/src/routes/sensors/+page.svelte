<script lang="ts">
  import { onMount } from 'svelte';
  import { serialController, type TelemetryFrame } from '$lib/serial';

  let canvasAccel: HTMLCanvasElement;
  let canvasGyro: HTMLCanvasElement;

  let accelHistory: { x: number; y: number; z: number }[] = [];
  let gyroHistory: { x: number; y: number; z: number }[] = [];

  const maxPoints = 100;

  onMount(() => {
    serialController.onTelemetry((data) => {
      accelHistory.push({ x: data.accelX, y: data.accelY, z: data.accelZ });
      gyroHistory.push({ x: data.gyroX, y: data.gyroY, z: data.gyroZ });

      if (accelHistory.length > maxPoints) accelHistory.shift();
      if (gyroHistory.length > maxPoints) gyroHistory.shift();

      drawGraph(canvasAccel, accelHistory, [-2, 2], ['#ef4444', '#10b981', '#00f3ff']);
      drawGraph(canvasGyro, gyroHistory, [-20, 20], ['#ef4444', '#10b981', '#00f3ff']);
    });
  });

  function drawGraph(canvas: HTMLCanvasElement, data: { x: number; y: number; z: number }[], range: [number, number], colors: [string, string, string]) {
    if (!canvas) return;
    const ctx = canvas.getContext('2d');
    if (!ctx) return;

    const w = canvas.width;
    const h = canvas.height;
    ctx.clearRect(0, 0, w, h);

    // Grid lines
    ctx.strokeStyle = 'rgba(255, 255, 255, 0.05)';
    ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.moveTo(0, h / 2); ctx.lineTo(w, h / 2);
    ctx.stroke();

    if (data.length < 2) return;

    const step = w / maxPoints;

    ['x', 'y', 'z'].forEach((axis, idx) => {
      ctx.strokeStyle = colors[idx];
      ctx.lineWidth = 2;
      ctx.beginPath();

      data.forEach((pt, i) => {
        const val = (pt as any)[axis];
        const norm = (val - range[0]) / (range[1] - range[0]);
        const y = h - norm * h;
        const x = i * step;

        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
      });

      ctx.stroke();
    });
  }
</script>

<div class="sensors-page">
  <div class="page-header">
    <div>
      <h2>REAL-TIME SENSOR OSCILLOSCOPE</h2>
      <p class="subtitle">High-Frequency Live Waveform Inspection for BMI270 IMU, BMP390 Baro, LIS3MDL Mag</p>
    </div>
  </div>

  <div class="sensors-grid">
    <!-- Accelerometer Chart -->
    <div class="card">
      <div class="chart-header">
        <h3 class="card-title">BMI270 ACCELEROMETER (g)</h3>
        <div class="legend">
          <span class="leg red">X</span>
          <span class="leg green">Y</span>
          <span class="leg cyan">Z</span>
        </div>
      </div>
      <canvas bind:this={canvasAccel} width="600" height="200" class="graph-canvas"></canvas>
    </div>

    <!-- Gyroscope Chart -->
    <div class="card">
      <div class="chart-header">
        <h3 class="card-title">BMI270 GYROSCOPE (°/s)</h3>
        <div class="legend">
          <span class="leg red">X</span>
          <span class="leg green">Y</span>
          <span class="leg cyan">Z</span>
        </div>
      </div>
      <canvas bind:this={canvasGyro} width="600" height="200" class="graph-canvas"></canvas>
    </div>
  </div>
</div>

<style>
  .sensors-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
  }
  .sensors-grid {
    display: flex;
    flex-direction: column;
    gap: 24px;
  }
  .chart-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 12px;
  }
  .legend {
    display: flex;
    gap: 12px;
    font-family: var(--font-mono);
    font-size: 0.85rem;
    font-weight: 700;
  }
  .leg.red { color: #ef4444; }
  .leg.green { color: #10b981; }
  .leg.cyan { color: #00f3ff; }

  .graph-canvas {
    width: 100%;
    height: 200px;
    background: #020617;
    border-radius: var(--radius-sm);
    border: 1px solid var(--border-card);
  }
</style>
