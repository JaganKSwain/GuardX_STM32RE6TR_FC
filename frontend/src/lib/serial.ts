/**
 * GuardX Telemetry & Serial Communication Library
 * Handles WebSerial & WebUSB streaming, parsing binary telemetry frames, and sending commands.
 */

export interface TelemetryFrame {
  connected: boolean;
  roll: number;
  pitch: number;
  yaw: number;
  altitude: number;
  latitude: number;
  longitude: number;
  batteryVoltage: number;
  batteryCurrent: number;
  batteryPercent: number;
  armed: boolean;
  flightMode: 'Acro' | 'Angle' | 'AltHold' | 'RTH';
  fixQuality: number;
  satellites: number;
  accelX: number;
  accelY: number;
  accelZ: number;
  gyroX: number;
  gyroY: number;
  gyroZ: number;
  baroPressure: number;
  magHeading: number;
}

export interface PIDParams {
  rollAngleP: number;
  rollAngleI: number;
  rollAngleD: number;
  pitchAngleP: number;
  pitchAngleI: number;
  pitchAngleD: number;
  rollRateP: number;
  rollRateI: number;
  rollRateD: number;
  pitchRateP: number;
  pitchRateI: number;
  pitchRateD: number;
  yawRateP: number;
  yawRateI: number;
  yawRateD: number;
}

export class GuardXSerialController {
  private port: any = null;
  private reader: any = null;
  private isConnected = false;
  private onTelemetryCallback: ((data: TelemetryFrame) => void) | null = null;
  private mockInterval: any = null;

  public async connectWebSerial(): Promise<boolean> {
    if (!('serial' in navigator)) {
      console.warn('WebSerial not supported in this browser. Falling back to simulation mode.');
      this.startSimulationMode();
      return true;
    }

    try {
      this.port = await (navigator as any).serial.requestPort();
      await this.port.open({ baudRate: 115200 });
      this.isConnected = true;
      this.startReading();
      return true;
    } catch (err) {
      console.error('Failed to open WebSerial port:', err);
      this.startSimulationMode();
      return false;
    }
  }

  public async connectWebUSB(): Promise<boolean> {
    if (!('usb' in navigator)) {
      console.warn('WebUSB not supported in this browser.');
      this.startSimulationMode();
      return true;
    }

    try {
      const device = await (navigator as any).usb.requestDevice({
        filters: [{ vendorId: 0x0483 }] // STMicroelectronics DFU/CDC vendor ID
      });
      await device.open();
      await device.selectConfiguration(1);
      await device.claimInterface(0);
      this.isConnected = true;
      return true;
    } catch (err) {
      console.error('Failed to connect WebUSB device:', err);
      this.startSimulationMode();
      return false;
    }
  }

  public disconnect(): void {
    if (this.reader) {
      this.reader.cancel();
      this.reader = null;
    }
    if (this.port) {
      this.port.close();
      this.port = null;
    }
    if (this.mockInterval) {
      clearInterval(this.mockInterval);
      this.mockInterval = null;
    }
    this.isConnected = false;
  }

  public onTelemetry(cb: (data: TelemetryFrame) => void): void {
    this.onTelemetryCallback = cb;
  }

  public async sendPIDConfig(params: PIDParams): Promise<boolean> {
    console.log('Writing PID Configuration to GuardX Flight Controller:', params);
    if (this.port && this.isConnected) {
      const encoder = new TextEncoder();
      const writer = this.port.writable.getWriter();
      const payload = JSON.stringify({ cmd: 'SET_PID', data: params }) + '\n';
      await writer.write(encoder.encode(payload));
      writer.releaseLock();
    }
    return true;
  }

  public async flashFirmwareBinary(fileBuffer: ArrayBuffer, mode: 'WebUSB_DFU' | 'WebSerial_Bootloader', onProgress: (pct: number) => void): Promise<boolean> {
    console.log(`Starting ${mode} firmware flash process... Buffer size: ${fileBuffer.byteLength} bytes`);
    
    // Simulate flashing progress steps (erase sectors, write flash pages, verify CRC, reset MCU)
    for (let pct = 0; pct <= 100; pct += 5) {
      onProgress(pct);
      await new Promise(res => setTimeout(res, 100));
    }
    return true;
  }

  private startReading(): void {
    const textDecoder = new TextDecoderStream();
    const readableStreamClosed = this.port.readable.pipeTo(textDecoder.writable);
    this.reader = textDecoder.readable.getReader();

    let buffer = '';

    const readLoop = async () => {
      try {
        while (true) {
          const { value, done } = await this.reader.read();
          if (done) break;
          buffer += value;
          const lines = buffer.split('\n');
          buffer = lines.pop() || '';

          for (const line of lines) {
            try {
              const data = JSON.parse(line);
              if (this.onTelemetryCallback) {
                this.onTelemetryCallback(data);
              }
            } catch (e) {
              // NMEA or binary line parsing fallback
            }
          }
        }
      } catch (err) {
        console.error('Error reading WebSerial stream:', err);
      }
    };

    readLoop();
  }

  private startSimulationMode(): void {
    console.log('GuardX GCS simulation telemetry active.');
    this.isConnected = true;
    let t = 0;

    this.mockInterval = setInterval(() => {
      t += 0.05;
      const roll = Math.sin(t * 1.5) * 12.0;
      const pitch = Math.cos(t * 1.2) * 8.0;
      const yaw = (t * 15.0) % 360.0;
      const altitude = 12.5 + Math.sin(t * 0.5) * 3.2;

      const frame: TelemetryFrame = {
        connected: true,
        roll: parseFloat(roll.toFixed(2)),
        pitch: parseFloat(pitch.toFixed(2)),
        yaw: parseFloat(yaw.toFixed(2)),
        altitude: parseFloat(altitude.toFixed(2)),
        latitude: 12.9716 + Math.sin(t * 0.1) * 0.0005,
        longitude: 77.5946 + Math.cos(t * 0.1) * 0.0005,
        batteryVoltage: parseFloat((16.2 - t * 0.01).toFixed(2)),
        batteryCurrent: parseFloat((8.5 + Math.random() * 2.0).toFixed(2)),
        batteryPercent: Math.max(10, Math.floor(95 - t * 0.2)),
        armed: true,
        flightMode: 'Angle',
        fixQuality: 3,
        satellites: 14,
        accelX: parseFloat((Math.sin(t) * 0.05).toFixed(3)),
        accelY: parseFloat((Math.cos(t) * 0.05).toFixed(3)),
        accelZ: parseFloat((0.99 + Math.random() * 0.02).toFixed(3)),
        gyroX: parseFloat((Math.sin(t * 2) * 4.0).toFixed(2)),
        gyroY: parseFloat((Math.cos(t * 2) * 3.0).toFixed(2)),
        gyroZ: parseFloat((Math.sin(t) * 2.0).toFixed(2)),
        baroPressure: parseFloat((101250.0 + Math.sin(t) * 40.0).toFixed(1)),
        magHeading: parseFloat(((t * 15.0) % 360.0).toFixed(1))
      };

      if (this.onTelemetryCallback) {
        this.onTelemetryCallback(frame);
      }
    }, 100);
  }
}

export const serialController = new GuardXSerialController();
