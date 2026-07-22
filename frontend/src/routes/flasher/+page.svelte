<script lang="ts">
  import { serialController } from '$lib/serial';

  let flashMode: 'WebUSB_DFU' | 'WebSerial_Bootloader' = 'WebUSB_DFU';
  let selectedFile: File | null = null;
  let isFlashing = false;
  let progressPct = 0;
  let flashLog: string[] = [];

  function handleFileSelect(event: Event) {
    const input = event.target as HTMLInputElement;
    if (input.files && input.files[0]) {
      selectedFile = input.files[0];
      flashLog = [...flashLog, `Selected firmware binary: ${selectedFile.name} (${(selectedFile.size / 1024).toFixed(1)} KB)`];
    }
  }

  async function startFlashing() {
    if (!selectedFile) {
      alert('Please select a valid firmware image (.bin / .hex) first.');
      return;
    }

    isFlashing = true;
    progressPct = 0;
    flashLog = [...flashLog, `Initiating ${flashMode} connection to STM32G473 Bootloader...`];

    try {
      const buffer = await selectedFile.arrayBuffer();
      flashLog = [...flashLog, `Erasing target Flash sectors (0x08000000 - 0x08020000)...`];

      await serialController.flashFirmwareBinary(buffer, flashMode, (pct) => {
        progressPct = pct;
        if (pct === 25) flashLog = [...flashLog, 'Flash memory sector erase complete. Uploading pages...'];
        if (pct === 75) flashLog = [...flashLog, 'Verifying firmware CRC32 checksum...'];
        if (pct === 100) flashLog = [...flashLog, 'Firmware flash SUCCESS! Triggering MCU software reset...'];
      });
    } catch (err) {
      flashLog = [...flashLog, `ERROR: Flashing failed - ${err}`];
    } finally {
      isFlashing = false;
    }
  }
</script>

<div class="flasher-page">
  <div class="page-header">
    <div>
      <h2>DUAL-MODE FIRMWARE FLASHER</h2>
      <p class="subtitle">Flash STM32G473 Flight Controller Image via WebUSB DFU or WebSerial UART Failsafe</p>
    </div>
  </div>

  <div class="flasher-grid">
    <!-- Mode Selection & File Dropzone -->
    <div class="card">
      <h3 class="card-title">1. CHOOSE FLASHING PROTOCOL</h3>

      <div class="protocol-selector">
        <label class={`protocol-option ${flashMode === 'WebUSB_DFU' ? 'active' : ''}`}>
          <input type="radio" name="protocol" value="WebUSB_DFU" bind:group={flashMode} />
          <div class="p-info">
            <span class="p-title">⚡ WebUSB DFU (Primary)</span>
            <span class="p-desc">Direct ST DFU bootloader flasher via USB CDC (No drivers required)</span>
          </div>
        </label>

        <label class={`protocol-option ${flashMode === 'WebSerial_Bootloader' ? 'active' : ''}`}>
          <input type="radio" name="protocol" value="WebSerial_Bootloader" bind:group={flashMode} />
          <div class="p-info">
            <span class="p-title">🛡️ WebSerial Bootloader (Failsafe)</span>
            <span class="p-desc">UART / ESP32 passthrough bootloader mode if DFU is unresponsive</span>
          </div>
        </label>
      </div>

      <h3 class="card-title mt-6">2. SELECT FIRMWARE BINARY IMAGE</h3>
      <div class="dropzone">
        <input type="file" accept=".bin,.hex" on:change={handleFileSelect} id="firmware-file" class="file-input" />
        <label for="firmware-file" class="dropzone-label">
          <span class="dz-icon">📂</span>
          <span class="dz-title">{selectedFile ? selectedFile.name : 'Click or Drag & Drop .bin / .hex firmware file here'}</span>
          <span class="dz-sub">{selectedFile ? `${(selectedFile.size / 1024).toFixed(1)} KB` : 'Supports Embassy Rust & C binaries'}</span>
        </label>
      </div>

      <div class="action-bar mt-6">
        <button class="btn btn-primary btn-lg" disabled={!selectedFile || isFlashing} on:click={startFlashing}>
          {isFlashing ? `FLASHING... (${progressPct}%)` : `FLASH FIRMWARE (${flashMode})`}
        </button>
      </div>
    </div>

    <!-- Progress & Console Log -->
    <div class="card">
      <h3 class="card-title">FLASHING STATUS & BOOTLOADER CONSOLE</h3>

      <!-- Progress Bar -->
      <div class="progress-container">
        <div class="progress-header">
          <span class="p-lbl font-mono">FLASH PROGRESS</span>
          <span class="p-val font-mono">{progressPct}%</span>
        </div>
        <div class="progress-bar-bg">
          <div class="progress-bar-fill" style={`width: ${progressPct}%`}></div>
        </div>
      </div>

      <!-- Console Log -->
      <div class="console-log font-mono">
        {#each flashLog as log}
          <div class="log-line">> {log}</div>
        {/each}
        {#if flashLog.length === 0}
          <div class="log-line muted">> Bootloader idle. Select firmware binary and hit Flash.</div>
        {/if}
      </div>
    </div>
  </div>
</div>

<style>
  .flasher-page {
    display: flex;
    flex-direction: column;
    gap: 20px;
  }
  .flasher-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 24px;
  }
  .mt-6 {
    margin-top: 24px;
  }
  .protocol-selector {
    display: flex;
    flex-direction: column;
    gap: 12px;
    margin-bottom: 16px;
  }
  .protocol-option {
    display: flex;
    align-items: center;
    gap: 12px;
    padding: 16px;
    background: rgba(15, 23, 42, 0.6);
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    cursor: pointer;
    transition: all 0.2s ease;
  }
  .protocol-option.active {
    border-color: var(--accent-cyan);
    background: rgba(0, 243, 255, 0.05);
  }
  .p-info {
    display: flex;
    flex-direction: column;
  }
  .p-title {
    font-weight: 700;
    font-size: 0.95rem;
    color: var(--text-main);
  }
  .p-desc {
    font-size: 0.8rem;
    color: var(--text-muted);
  }

  .dropzone {
    position: relative;
    border: 2px dashed var(--border-card);
    border-radius: var(--radius-md);
    padding: 32px 20px;
    text-align: center;
    background: rgba(15, 23, 42, 0.4);
    transition: border-color 0.2s ease;
  }
  .dropzone:hover {
    border-color: var(--accent-cyan);
  }
  .file-input {
    position: absolute;
    top: 0; left: 0; width: 100%; height: 100%;
    opacity: 0;
    cursor: pointer;
  }
  .dropzone-label {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 8px;
    cursor: pointer;
  }
  .dz-icon {
    font-size: 2rem;
  }
  .dz-title {
    font-weight: 600;
    color: var(--text-main);
  }
  .dz-sub {
    font-size: 0.8rem;
    color: var(--text-dim);
  }

  .btn-lg {
    width: 100%;
    padding: 14px 24px;
    font-size: 1rem;
  }

  .progress-container {
    margin-bottom: 20px;
  }
  .progress-header {
    display: flex;
    justify-content: space-between;
    font-size: 0.85rem;
    color: var(--text-muted);
    margin-bottom: 8px;
  }
  .progress-bar-bg {
    width: 100%;
    height: 10px;
    background: #1e293b;
    border-radius: 5px;
    overflow: hidden;
  }
  .progress-bar-fill {
    height: 100%;
    background: linear-gradient(90deg, var(--accent-cyan), var(--accent-blue));
    transition: width 0.2s ease;
  }

  .console-log {
    background: #020617;
    border: 1px solid var(--border-card);
    border-radius: var(--radius-sm);
    padding: 16px;
    height: 280px;
    overflow-y: auto;
    font-size: 0.85rem;
    line-height: 1.6;
    color: var(--accent-emerald);
  }
  .console-log .muted {
    color: var(--text-dim);
  }
</style>
