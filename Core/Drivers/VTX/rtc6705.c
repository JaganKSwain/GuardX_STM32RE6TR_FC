#include "rtc6705.h"
#include "spi_driver.h"

/* 5.8 GHz FPV Band Frequency Table (in MHz) */
static const uint16_t vtx_frequencies[VTX_BAND_MAX][8] = {
    /* Band A */ { 5865, 5845, 5825, 5805, 5785, 5765, 5745, 5725 },
    /* Band B */ { 5733, 5752, 5771, 5790, 5809, 5828, 5847, 5866 },
    /* Band E */ { 5705, 5685, 5665, 5645, 5885, 5905, 5925, 5945 },
    /* Band F */ { 5740, 5760, 5780, 5800, 5820, 5840, 5860, 5880 },
    /* Band R */ { 5658, 5695, 5732, 5769, 5806, 5843, 5880, 5917 }
};

/* Internal function to write 25-bit raw register to RTC6705 */
static void RTC6705_WriteRegister(uint32_t data)
{
    /* RTC6705 expects 25-bit LSB-first transmission */
    uint8_t buffer[4];
    buffer[0] = (uint8_t)(data & 0xFF);
    buffer[1] = (uint8_t)((data >> 8) & 0xFF);
    buffer[2] = (uint8_t)((data >> 16) & 0xFF);
    buffer[3] = (uint8_t)((data >> 24) & 0x01); // 25th bit

    SPI_VTX_Select();
    SPI2_Transmit(buffer, 4);
    SPI_VTX_Deselect();
}

RTC6705_Status_t RTC6705_Init(void)
{
    SPI_VTX_Deselect();
    HAL_Delay(10);

    /* Default to Band F, Channel 1 (5740 MHz) */
    return RTC6705_SetBandChannel(VTX_BAND_F, 1);
}

RTC6705_Status_t RTC6705_SetFrequency(uint16_t freqMhz)
{
    if (freqMhz < 5600 || freqMhz > 5950)
    {
        return RTC6705_ERROR;
    }

    /* RTC6705 Synthesizer register 0x01 computation */
    /* f_VCO = 2 * (N * 32 + A) * f_REF */
    /* For 8 MHz reference crystal: RF_freq = (N*32 + A) * 2 MHz */
    uint32_t val = (freqMhz - 479) / 2;
    uint32_t N = val / 32;
    uint32_t A = val % 32;

    /* Register 0x01 format: 4-bit addr (0x01), 7-bit A, 11-bit N, 3-bit control */
    uint32_t regData = 0x01 | (A << 4) | (N << 11) | (0x00 << 22);

    RTC6705_WriteRegister(regData);
    return RTC6705_OK;
}

RTC6705_Status_t RTC6705_SetBandChannel(VTX_Band_t band, uint8_t channel)
{
    if (band >= VTX_BAND_MAX || channel < 1 || channel > 8)
    {
        return RTC6705_ERROR;
    }

    uint16_t freq = vtx_frequencies[band][channel - 1];
    return RTC6705_SetFrequency(freq);
}

RTC6705_Status_t RTC6705_SetPowerMute(uint8_t mute)
{
    /* Register 0x00: Power Control & Mute */
    /* Addr = 0x00, Bit 0 = Mute RF */
    uint32_t regData = 0x00 | ((mute ? 0x01 : 0x00) << 4);

    RTC6705_WriteRegister(regData);
    return RTC6705_OK;
}
