<script lang="ts">
  import { serialController, type PIDParams } from '$lib/serial';

  let pid: PIDParams = {
    rollAngleP: 4.5,
    rollAngleI: 0.02,
    rollAngleD: 0.15,
    pitchAngleP: 4.5,
    pitchAngleI: 0.02,
    pitchAngleD: 0.15,
    rollRateP: 0.08,
    rollRateI: 0.15,
    rollRateD: 0.003,
    pitchRateP: 0.08,
    pitchRateI: 0.15,
    pitchRateD: 0.003,
    yawRateP: 0.18,
    yawRateI: 0.20,
    yawRateD: 0.000
  };

  let isSaving = false;
  let statusMessage = '';

  async function applyPID() {
    isSaving = true;
    statusMessage = 'Uploading PID gains to STM32 RAM...';
    await serialController.sendPIDConfig(pid);
    setTimeout(() => {
      isSaving = false;
      statusMessage = 'PID gains successfully written to Flight Controller!';
    }, 500);
  }

  function resetDefaults() {
    pid = {
      rollAngleP: 4.5, rollAngleI: 0.02, rollAngleD: 0.15,
      pitchAngleP: 4.5, pitchAngleI: 0.02, pitchAngleD: 0.15,
      rollRateP: 0.08, rollRateI: 0.15, rollRateD: 0.003,
      pitchRateP: 0.08, pitchRateI: 0.15, pitchRateD: 0.003,
      yawRateP: 0.18, yawRateI: 0.20, yawRateD: 0.000
    };
  }
</script>

<div class="pid-page">
  <div class="page-header">
    <div>
      <h2>CASCADED PID & RATE TUNING</h2>
      <p class="subtitle">Tune Outer Angle (Attitude) and Inner Gyro Rate Loops in Real-Time</p>
    </div>
    <div class="header-actions">
      <button class="btn btn-secondary" on:click={resetDefaults}>RESET DEFAULTS</button>
      <button class="btn btn-primary" on:click={applyPID} disabled={isSaving}>
        {isSaving ? 'UPLOADING...' : 'WRITE TO FLIGHT CONTROLLER'}
      </button>
    </div>
  </div>

  {#if statusMessage}
    <div class="badge badge-cyan status-banner">{statusMessage}</div>
  {/if}

  <div class="pid-grid">
    <!-- Outer Angle Loop -->
    <div class="card">
      <h3 class="card-title">OUTER ANGLE (STABILIZE) LOOP</h3>
      <div class="pid-section">
        <h4>ROLL ANGLE PID</h4>
        <div class="input-group">
          <label class="input-label" for="roll-angle-p">P Gain (Proportional): {pid.rollAngleP}</label>
          <input id="roll-angle-p" type="range" min="1.0" max="10.0" step="0.1" bind:value={pid.rollAngleP} />
        </div>
        <div class="input-group">
          <label class="input-label" for="roll-angle-i">I Gain (Integral): {pid.rollAngleI}</label>
          <input id="roll-angle-i" type="range" min="0.0" max="0.5" step="0.01" bind:value={pid.rollAngleI} />
        </div>
        <div class="input-group">
          <label class="input-label" for="roll-angle-d">D Gain (Derivative): {pid.rollAngleD}</label>
          <input id="roll-angle-d" type="range" min="0.0" max="1.0" step="0.01" bind:value={pid.rollAngleD} />
        </div>
      </div>

      <div class="pid-section mt-4">
        <h4>PITCH ANGLE PID</h4>
        <div class="input-group">
          <label class="input-label" for="pitch-angle-p">P Gain (Proportional): {pid.pitchAngleP}</label>
          <input id="pitch-angle-p" type="range" min="1.0" max="10.0" step="0.1" bind:value={pid.pitchAngleP} />
        </div>
        <div class="input-group">
          <label class="input-label" for="pitch-angle-i">I Gain (Integral): {pid.pitchAngleI}</label>
          <input id="pitch-angle-i" type="range" min="0.0" max="0.5" step="0.01" bind:value={pid.pitchAngleI} />
        </div>
        <div class="input-group">
          <label class="input-label" for="pitch-angle-d">D Gain (Derivative): {pid.pitchAngleD}</label>
          <input id="pitch-angle-d" type="range" min="0.0" max="1.0" step="0.01" bind:value={pid.pitchAngleD} />
        </div>
      </div>
    </div>

    <!-- Inner Gyro Rate Loop -->
    <div class="card">
      <h3 class="card-title">INNER GYRO RATE LOOP</h3>
      <div class="pid-section">
        <h4>ROLL RATE PID</h4>
        <div class="input-group">
          <label class="input-label" for="roll-rate-p">P Gain: {pid.rollRateP}</label>
          <input id="roll-rate-p" type="range" min="0.01" max="0.5" step="0.005" bind:value={pid.rollRateP} />
        </div>
        <div class="input-group">
          <label class="input-label" for="roll-rate-i">I Gain: {pid.rollRateI}</label>
          <input id="roll-rate-i" type="range" min="0.01" max="0.8" step="0.01" bind:value={pid.rollRateI} />
        </div>
        <div class="input-group">
          <label class="input-label" for="roll-rate-d">D Gain: {pid.rollRateD}</label>
          <input id="roll-rate-d" type="range" min="0.000" max="0.020" step="0.001" bind:value={pid.rollRateD} />
        </div>
      </div>

      <div class="pid-section mt-4">
        <h4>PITCH RATE PID</h4>
        <div class="input-group">
          <label class="input-label" for="pitch-rate-p">P Gain: {pid.pitchRateP}</label>
          <input id="pitch-rate-p" type="range" min="0.01" max="0.5" step="0.005" bind:value={pid.pitchRateP} />
        </div>
        <div class="input-group">
          <label class="input-label" for="pitch-rate-i">I Gain: {pid.pitchRateI}</label>
          <input id="pitch-rate-i" type="range" min="0.01" max="0.8" step="0.01" bind:value={pid.pitchRateI} />
        </div>
        <div class="input-group">
          <label class="input-label" for="pitch-rate-d">D Gain: {pid.pitchRateD}</label>
          <input id="pitch-rate-d" type="range" min="0.000" max="0.020" step="0.001" bind:value={pid.pitchRateD} />
        </div>
      </div>
    </div>

    <!-- Yaw Rate Loop -->
    <div class="card">
      <h3 class="card-title">YAW RATE LOOP</h3>
      <div class="pid-section">
        <h4>YAW RATE PID</h4>
        <div class="input-group">
          <label class="input-label" for="yaw-rate-p">P Gain: {pid.yawRateP}</label>
          <input id="yaw-rate-p" type="range" min="0.05" max="0.8" step="0.01" bind:value={pid.yawRateP} />
        </div>
        <div class="input-group">
          <label class="input-label" for="yaw-rate-i">I Gain: {pid.yawRateI}</label>
          <input id="yaw-rate-i" type="range" min="0.05" max="1.0" step="0.01" bind:value={pid.yawRateI} />
        </div>
        <div class="input-group">
          <label class="input-label" for="yaw-rate-d">D Gain: {pid.yawRateD}</label>
          <input id="yaw-rate-d" type="range" min="0.000" max="0.010" step="0.001" bind:value={pid.yawRateD} />
        </div>
      </div>
    </div>
  </div>
</div>

<style>
  .pid-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
  }
  .page-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
  }
  .subtitle {
    font-size: 0.85rem;
    color: var(--text-muted);
  }
  .header-actions {
    display: flex;
    gap: 12px;
  }
  .status-banner {
    padding: 12px 20px;
    font-size: 0.9rem;
    border-radius: var(--radius-sm);
  }
  .pid-grid {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(320px, 1fr));
    gap: 20px;
  }
  .pid-section h4 {
    font-size: 0.85rem;
    color: var(--accent-cyan);
    margin-bottom: 12px;
    letter-spacing: 0.05em;
  }
  .mt-4 {
    margin-top: 20px;
  }
  .input-group {
    margin-bottom: 12px;
  }
</style>
