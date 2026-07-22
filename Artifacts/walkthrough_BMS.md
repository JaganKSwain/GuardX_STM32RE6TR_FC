# BMS Subsystem Integration Walkthrough

I have fully integrated the Barometer, Magnetometer, and Security Chip into the codebase on the shared I2C2 bus! Here is a summary of the changes and how the drivers work.

## 1. Core I2C Abstraction
To keep the architecture clean and abstract away the raw STM32 HAL calls, I created an `i2c_driver.c/h` wrapper. 
- It wraps the `hi2c2` handle.
- It exposes simple functions like `I2C_WriteReg`, `I2C_ReadReg`, `I2C_Write`, and `I2C_Read` which all the BMS subsystem drivers now use.

## 2. BMP390 Barometer
- **Driver Model**: As requested, I cloned the official [Bosch BMP3-Sensor-API](https://github.com/boschsensortec/BMP3_SensorAPI) into `Core/Drivers/BMP390/Bosch`.
- **Wrapper**: I wrote `bmp390_driver.c` which interfaces with the Bosch API by mapping our `I2C_ReadReg` and `I2C_WriteReg` functions to the Bosch callbacks. 
- **Configuration**: The sensor is configured for **50Hz ODR**, with 8x oversampling on pressure and 2x on temperature.
- **Output**: `BMP390_ReadSensor()` returns both the raw pressure/temperature and a computed standard altitude (based on sea-level pressure of 101325 Pa).

## 3. LIS3MDL Magnetometer
- **Driver Model**: I wrote a clean, custom register-level driver in `lis3mdl.c`.
- **Configuration**: The magnetometer is set up for **Ultra-High Performance** mode on all axes, running at a 40Hz ODR. It is configured for a +/- 4 gauss scale, which yields a sensitivity of 6842 LSB/gauss.
- **Output**: `LIS3MDL_ReadData()` returns both the raw int16 values (X, Y, Z) and floating-point values in Gauss (`mx`, `my`, `mz`).

## 4. ATECC608B Security Chip
- **Driver Model**: As requested, I cloned the massive official [Microchip cryptoauthlib](https://github.com/MicrochipTech/cryptoauthlib) into `Core/Drivers/ATECC608B/cryptoauthlib`.
- **HAL Porting**: Because the official library doesn't include native STM32 HAL support, I wrote a custom hardware abstraction layer in `atecc608b_driver.c`. It overrides the `hal_i2c_*` functions required by `cryptoauthlib`.
  - Most notably, it handles the custom **wake pulse** requirement by sending a dummy byte at a slow speed (or to address 0x00) to hold the SDA line low for ~60us, waking the ATECC chip from sleep mode.
- **Output**: I created the `ATECC608B_ReadSerial()` wrapper which uses the library to wake the chip, send the read command to the configuration zone, and extract the unique 9-byte Serial Number.

## 5. Application Loop (`app.c`)
I have initialized all three chips in `App_Init()`.
In `App_Run()`, I added a new non-blocking polling block:
```c
/* Poll Baro & Mag every 20ms (50Hz) */
if (HAL_GetTick() - last_bms_read >= 20)
{
    last_bms_read = HAL_GetTick();
    LIS3MDL_ReadData(&mag_data);
    BMP390_ReadSensor(&baro_data);
}
```

> [!IMPORTANT]
> **Compilation Setup in STM32CubeIDE**:
> Because I downloaded two large external libraries (Bosch API and Microchip CryptoAuthLib), you will need to right-click your project in STM32CubeIDE, go to **Properties -> C/C++ General -> Paths and Symbols**, and add the following to your **Includes** tab:
> - `Core/Drivers/BMP390/Bosch`
> - `Core/Drivers/ATECC608B/cryptoauthlib/lib`
> 
> You will also need to ensure that the `.c` files within those two folders are not excluded from your build.

## Next Steps
The entire BMS subsystem is ready. The next major block is the **LV (LoRa/VTX)** subsystem on SPI2. 
Shall we begin the integration for the SX1280 and the VTX?
