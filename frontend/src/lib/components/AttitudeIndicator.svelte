<script lang="ts">
  import { onMount } from 'svelte';

  export let roll = 0;   // deg (-180 to 180)
  export let pitch = 0;  // deg (-90 to 90)
  export let yaw = 0;    // deg (0 to 360)

  let canvas: HTMLCanvasElement;
  let ctx: CanvasRenderingContext2D | null = null;

  $: if (ctx && canvas) {
    drawHorizon();
  }

  onMount(() => {
    ctx = canvas.getContext('2d');
    drawHorizon();
  });

  function drawHorizon() {
    if (!ctx || !canvas) return;
    const w = canvas.width;
    const h = canvas.height;
    const cx = w / 2;
    const cy = h / 2;
    const radius = Math.min(w, h) / 2 - 10;

    ctx.clearRect(0, 0, w, h);

    // Save context for circular clipping
    ctx.save();
    ctx.beginPath();
    ctx.arc(cx, cy, radius, 0, Math.PI * 2);
    ctx.clip();

    // Rotate and translate for Pitch and Roll
    ctx.save();
    ctx.translate(cx, cy);
    ctx.rotate((roll * Math.PI) / 180);

    // Pitch displacement (pixel offset)
    const pitchOffset = (pitch / 90) * (radius * 0.9);
    ctx.translate(0, pitchOffset);

    // Sky gradient (Top half)
    const skyGrad = ctx.createLinearGradient(0, -radius * 2, 0, 0);
    skyGrad.addColorStop(0, '#0284c7');
    skyGrad.addColorStop(1, '#38bdf8');
    ctx.fillStyle = skyGrad;
    ctx.fillRect(-radius * 2, -radius * 2, radius * 4, radius * 2);

    // Ground gradient (Bottom half)
    const groundGrad = ctx.createLinearGradient(0, 0, 0, radius * 2);
    groundGrad.addColorStop(0, '#78350f');
    groundGrad.addColorStop(1, '#451a03');
    ctx.fillStyle = groundGrad;
    ctx.fillRect(-radius * 2, 0, radius * 4, radius * 2);

    // Horizon division line
    ctx.strokeStyle = '#ffffff';
    ctx.lineWidth = 3;
    ctx.beginPath();
    ctx.moveTo(-radius * 2, 0);
    ctx.lineTo(radius * 2, 0);
    ctx.stroke();

    // Pitch ladder lines
    ctx.strokeStyle = 'rgba(255, 255, 255, 0.7)';
    ctx.lineWidth = 2;
    ctx.fillStyle = '#ffffff';
    ctx.font = '12px "JetBrains Mono"';
    ctx.textAlign = 'center';

    for (let p = -80; p <= 80; p += 10) {
      if (p === 0) continue;
      const y = (-p / 90) * (radius * 0.9);
      const lineW = p % 20 === 0 ? 45 : 25;

      ctx.beginPath();
      ctx.moveTo(-lineW, y);
      ctx.lineTo(lineW, y);
      ctx.stroke();

      if (p % 20 === 0) {
        ctx.fillText(`${Math.abs(p)}°`, -lineW - 16, y + 4);
        ctx.fillText(`${Math.abs(p)}°`, lineW + 16, y + 4);
      }
    }

    ctx.restore(); // Restore roll/pitch transform

    // Fixed Aircraft Crosshair Reference (Reticle)
    ctx.strokeStyle = '#00f3ff';
    ctx.lineWidth = 4;
    ctx.shadowColor = '#00f3ff';
    ctx.shadowBlur = 10;

    // Center dot
    ctx.fillStyle = '#00f3ff';
    ctx.beginPath();
    ctx.arc(cx, cy, 4, 0, Math.PI * 2);
    ctx.fill();

    // Left wing
    ctx.beginPath();
    ctx.moveTo(cx - 50, cy);
    ctx.lineTo(cx - 15, cy);
    ctx.lineTo(cx - 15, cy + 10);
    ctx.stroke();

    // Right wing
    ctx.beginPath();
    ctx.moveTo(cx + 15, cy);
    ctx.lineTo(cx + 50, cy);
    ctx.moveTo(cx + 15, cy);
    ctx.lineTo(cx + 15, cy + 10);
    ctx.stroke();

    ctx.restore(); // Restore clip

    // Outer Bezel Ring
    ctx.strokeStyle = 'rgba(255, 255, 255, 0.2)';
    ctx.lineWidth = 4;
    ctx.beginPath();
    ctx.arc(cx, cy, radius, 0, Math.PI * 2);
    ctx.stroke();

    // Roll indicator top marker
    ctx.save();
    ctx.translate(cx, cy);
    ctx.rotate((roll * Math.PI) / 180);
    ctx.fillStyle = '#00f3ff';
    ctx.beginPath();
    ctx.moveTo(0, -radius + 4);
    ctx.lineTo(-8, -radius + 18);
    ctx.lineTo(8, -radius + 18);
    ctx.closePath();
    ctx.fill();
    ctx.restore();
  }
</script>

<div class="attitude-card">
  <div class="attitude-header">
    <div class="attitude-title">ATTITUDE INDICATOR</div>
    <div class="attitude-badge">{yaw.toFixed(1)}° HDG</div>
  </div>

  <div class="canvas-wrapper">
    <canvas bind:this={canvas} width="320" height="320"></canvas>
  </div>

  <div class="attitude-footer grid-stats">
    <div class="stat-mini">
      <span class="lbl">ROLL</span>
      <span class="val font-mono">{roll > 0 ? '+' : ''}{roll.toFixed(1)}°</span>
    </div>
    <div class="stat-mini">
      <span class="lbl">PITCH</span>
      <span class="val font-mono">{pitch > 0 ? '+' : ''}{pitch.toFixed(1)}°</span>
    </div>
    <div class="stat-mini">
      <span class="lbl">YAW</span>
      <span class="val font-mono">{yaw.toFixed(1)}°</span>
    </div>
  </div>
</div>

<style>
  .attitude-card {
    background: var(--bg-card);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-md);
    padding: 20px;
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 16px;
  }
  .attitude-header {
    width: 100%;
    display: flex;
    justify-content: space-between;
    align-items: center;
  }
  .attitude-title {
    font-size: 0.85rem;
    font-weight: 700;
    letter-spacing: 0.05em;
    color: var(--text-muted);
  }
  .attitude-badge {
    background: rgba(0, 243, 255, 0.15);
    color: var(--accent-cyan);
    border: 1px solid rgba(0, 243, 255, 0.3);
    padding: 4px 10px;
    border-radius: 9999px;
    font-family: var(--font-mono);
    font-size: 0.8rem;
    font-weight: 700;
  }
  .canvas-wrapper {
    position: relative;
    border-radius: 50%;
    box-shadow: 0 0 30px rgba(0, 0, 0, 0.7);
  }
  .attitude-footer {
    width: 100%;
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 8px;
  }
  .stat-mini {
    background: rgba(15, 23, 42, 0.6);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    padding: 8px;
    display: flex;
    flex-direction: column;
    align-items: center;
  }
  .stat-mini .lbl {
    font-size: 0.7rem;
    color: var(--text-dim);
    font-weight: 600;
  }
  .stat-mini .val {
    font-size: 0.95rem;
    font-weight: 700;
    color: var(--accent-cyan);
  }
</style>
