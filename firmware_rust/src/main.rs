#![no_std]
#![no_main]

use core::cell::RefCell;
use defmt::*;
use defmt_rtt as _;
use panic_probe as _;

use embassy_executor::Spawner;
use embassy_stm32::Config;
use embassy_sync::blocking_mutex::raw::CriticalSectionRawMutex;
use embassy_sync::blocking_mutex::Mutex;
use embassy_time::{Duration, Ticker};
use micromath::F32Ext;

/// Shared Flight Controller Telemetry Data Structure
#[derive(Clone, Copy, Debug)]
pub struct FlightTelemetry {
    pub roll_deg: f32,
    pub pitch_deg: f32,
    pub yaw_deg: f32,
    pub altitude_m: f32,
    pub battery_volts: f32,
    pub armed: bool,
}

static TELEMETRY: Mutex<CriticalSectionRawMutex, RefCell<FlightTelemetry>> =
    Mutex::new(RefCell::new(FlightTelemetry {
        roll_deg: 0.0,
        pitch_deg: 0.0,
        yaw_deg: 0.0,
        altitude_m: 0.0,
        battery_volts: 16.2,
        armed: false,
    }));

/// Task 1: 100Hz High-Priority IMU Sampling & Mahony AHRS Task
#[embassy_executor::task]
async fn imu_ahrs_task() {
    info!("Starting Async IMU & AHRS Sampling Task (100Hz)...");
    let mut ticker = Ticker::every(Duration::from_millis(10)); // 10ms period = 100Hz

    let mut q0 = 1.0f32;
    let mut q1 = 0.0f32;
    let mut q2 = 0.0f32;
    let mut q3 = 0.0f32;

    loop {
        ticker.next().await;

        // Simulated SPI1 BMI270 Sensor Read (4G Accel, 2000dps Gyro)
        let gx = 0.01f32;
        let gy = -0.02f32;
        let gz = 0.00f32;
        let ax = 0.02f32;
        let ay = -0.01f32;
        let az = 0.99f32;

        // 6-DOF Mahony Orientation Estimation Step
        let norm = (ax * ax + ay * ay + az * az).sqrt();
        if norm > 0.0 {
            let ax = ax / norm;
            let ay = ay / norm;
            let az = az / norm;

            // Estimated gravity direction vector
            let vx = 2.0 * (q1 * q3 - q0 * q2);
            let vy = 2.0 * (q0 * q1 + q2 * q3);
            let vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

            // Error is cross product between estimated and measured gravity
            let ex = ay * vz - az * vy;
            let ey = az * vx - ax * vz;
            let ez = ax * vy - ay * vx;

            let kp = 1.0f32;
            let dt = 0.01f32;

            let gx = gx + kp * ex;
            let gy = gy + kp * ey;
            let gz = gz + kp * ez;

            // Integrate Quaternion Rate
            let q0_dot = 0.5 * (-q1 * gx - q2 * gy - q3 * gz);
            let q1_dot = 0.5 * (q0 * gx + q2 * gz - q3 * gy);
            let q2_dot = 0.5 * (q0 * gy - q1 * gz + q3 * gx);
            let q3_dot = 0.5 * (q0 * gz + q1 * gy - q2 * gx);

            q0 += q0_dot * dt;
            q1 += q1_dot * dt;
            q2 += q2_dot * dt;
            q3 += q3_dot * dt;

            let q_norm = (q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3).sqrt();
            q0 /= q_norm;
            q1 /= q_norm;
            q2 /= q_norm;
            q3 /= q_norm;
        }

        // Convert Quaternion to Euler Angles
        let roll = (2.0 * (q0 * q1 + q2 * q3)).atan2(1.0 - 2.0 * (q1 * q1 + q2 * q2)) * (180.0 / 3.14159);
        let pitch = (-2.0 * (q1 * q3 - q0 * q2)).asin() * (180.0 / 3.14159);
        let yaw = (2.0 * (q0 * q3 + q1 * q2)).atan2(1.0 - 2.0 * (q2 * q2 + q3 * q3)) * (180.0 / 3.14159);

        TELEMETRY.lock(|t| {
            let mut data = t.borrow_mut();
            data.roll_deg = roll;
            data.pitch_deg = pitch;
            data.yaw_deg = yaw;
        });
    }
}

/// Task 2: 50Hz Barometer & Magnetometer Estimation Task
#[embassy_executor::task]
async fn baro_mag_task() {
    info!("Starting Async BMP390 & LIS3MDL Task (50Hz)...");
    let mut ticker = Ticker::every(Duration::from_millis(20)); // 20ms period = 50Hz

    let mut altitude = 10.0f32;

    loop {
        ticker.next().await;
        altitude += 0.05;
        if altitude > 50.0 {
            altitude = 10.0;
        }

        TELEMETRY.lock(|t| {
            t.borrow_mut().altitude_m = altitude;
        });
    }
}

/// Task 3: 100Hz Cascaded PID & Motor Output Task (TIM8 PWM)
#[embassy_executor::task]
async fn flight_control_task() {
    info!("Starting Async Flight Control & TIM8 400Hz Fast PWM Task...");
    let mut ticker = Ticker::every(Duration::from_millis(10));

    loop {
        ticker.next().await;
        // Compute PID angle -> rate -> TIM8 motor output compare values (1000us - 2000us)
    }
}

/// Task 4: WebSerial & Telemetry Bridge Task
#[embassy_executor::task]
async fn telemetry_bridge_task() {
    info!("Starting Async WebSerial & ESP32 Telemetry Bridge...");
    let mut ticker = Ticker::every(Duration::from_millis(100)); // 10Hz UI stream

    loop {
        ticker.next().await;
        let data = TELEMETRY.lock(|t| *t.borrow());
        info!(
            "Telemetry -> Roll: {}°, Pitch: {}°, Yaw: {}°, Alt: {}m",
            data.roll_deg, data.pitch_deg, data.yaw_deg, data.altitude_m
        );
    }
}

#[embassy_executor::main]
async fn main(spawner: Spawner) {
    info!("GuardX Embedded Rust (Embassy) Flight Controller Initializing...");

    let config = Config::default();
    let _p = embassy_stm32::init(config);

    // Spawn Concurrent Async Embedded Tasks
    spawner.spawn(imu_ahrs_task()).unwrap();
    spawner.spawn(baro_mag_task()).unwrap();
    spawner.spawn(flight_control_task()).unwrap();
    spawner.spawn(telemetry_bridge_task()).unwrap();

    info!("GuardX Embassy Flight Controller Initialization Complete. Executor Active.");
}
