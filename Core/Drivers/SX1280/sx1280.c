#include "sx1280.h"
#include "spi_driver.h"

/* Helper to wait if BUSY pin is present, otherwise simple delay */
static void SX1280_WaitBusy(void)
{
    /* If BUSY pin is high, device is processing command */
    /* Add a small delay for SPI bus readiness */
    HAL_Delay(1);
}

uint8_t SX1280_GetStatus(void)
{
    uint8_t opcode = SX1280_GET_STATUS;
    uint8_t status = 0;

    SPI_LoRa_Select();
    SPI2_Transmit(&opcode, 1);
    SPI2_Receive(&status, 1);
    SPI_LoRa_Deselect();

    return status;
}

SX1280_Status_t SX1280_SetStandby(uint8_t standbyConfig)
{
    uint8_t buffer[2] = { SX1280_SET_STANDBY, standbyConfig };

    SPI_LoRa_Select();
    SPI2_Transmit(buffer, 2);
    SPI_LoRa_Deselect();

    SX1280_WaitBusy();
    return SX1280_OK;
}

SX1280_Status_t SX1280_SetPacketType(uint8_t packetType)
{
    uint8_t buffer[2] = { SX1280_SET_PACKET_TYPE, packetType };

    SPI_LoRa_Select();
    SPI2_Transmit(buffer, 2);
    SPI_LoRa_Deselect();

    SX1280_WaitBusy();
    return SX1280_OK;
}

SX1280_Status_t SX1280_SetFrequency(uint32_t freqHz)
{
    /* FreqSteps = FreqHz / (52MHz / 2^18) */
    uint32_t freqSteps = (uint32_t)((double)freqHz / (52000000.0 / 262144.0));

    uint8_t buffer[4];
    buffer[0] = SX1280_SET_RF_FREQUENCY;
    buffer[1] = (uint8_t)((freqSteps >> 16) & 0xFF);
    buffer[2] = (uint8_t)((freqSteps >> 8) & 0xFF);
    buffer[3] = (uint8_t)(freqSteps & 0xFF);

    SPI_LoRa_Select();
    SPI2_Transmit(buffer, 4);
    SPI_LoRa_Deselect();

    SX1280_WaitBusy();
    return SX1280_OK;
}

SX1280_Status_t SX1280_SetTxParams(int8_t power, uint8_t rampTime)
{
    /* Power range: -18dBm to +13dBm (power parameter: power + 18) */
    uint8_t pwr = (uint8_t)(power + 18);
    if (pwr > 31) pwr = 31;

    uint8_t buffer[3] = { SX1280_SET_TX_PARAMS, pwr, rampTime };

    SPI_LoRa_Select();
    SPI2_Transmit(buffer, 3);
    SPI_LoRa_Deselect();

    SX1280_WaitBusy();
    return SX1280_OK;
}

SX1280_Status_t SX1280_Init(void)
{
    SPI_LoRa_Deselect();
    HAL_Delay(10);

    /* 1. Put into Standby RC mode */
    if (SX1280_SetStandby(SX1280_STANDBY_RC) != SX1280_OK)
    {
        return SX1280_ERROR;
    }

    /* 2. Set Packet Type to LoRa */
    if (SX1280_SetPacketType(SX1280_PACKET_TYPE_LORA) != SX1280_OK)
    {
        return SX1280_ERROR;
    }

    /* 3. Set RF Frequency to 2.4 GHz (2400 MHz) */
    if (SX1280_SetFrequency(2400000000UL) != SX1280_OK)
    {
        return SX1280_ERROR;
    }

    /* 4. Set Tx Power to +13 dBm */
    SX1280_SetTxParams(13, 0x00);

    return SX1280_OK;
}

SX1280_Status_t SX1280_SendPacket(uint8_t *payload, uint8_t size)
{
    if (payload == NULL || size == 0) return SX1280_ERROR;

    /* Write to FIFO Buffer at offset 0x00 */
    uint8_t header[3] = { SX1280_WRITE_BUFFER, 0x00, size };

    SPI_LoRa_Select();
    SPI2_Transmit(header, 3);
    SPI2_Transmit(payload, size);
    SPI_LoRa_Deselect();

    SX1280_WaitBusy();

    /* Trigger Tx (Timeout 0x0000 = single mode) */
    uint8_t txCmd[4] = { SX1280_SET_TX, 0x00, 0x00, 0x00 };
    SPI_LoRa_Select();
    SPI2_Transmit(txCmd, 4);
    SPI_LoRa_Deselect();

    return SX1280_OK;
}
