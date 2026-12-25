#include "Device_Headers/I2C.h"

#define I2C_TIMEOUT 100000U

void I2C_Init(I2C_TypeDef *i2c)
{
    // Control Register 1
    i2c->CR1 &= ~(1U << 0);  // PE       - Disable peripheral
    i2c->CR1 &= ~(15U << 3); // Disable selected interrupts
    i2c->CR1 &= ~(3U << 14); // TXDMAEN, RXDMAEN - Disable DMA
    i2c->CR1 &= ~(1U << 20); // SMBHEN   - Disable SMBus host address
    i2c->CR1 &= ~(15U << 8); // DNF      - Disable digital filter
    i2c->CR1 &= ~(1U << 12); // ANFOFF   - Enable analog filter

    // Control Register 2
    i2c->CR2 &= ~(1U << 11); // ADD10    - 7-bit addressing
    i2c->CR2 &= ~(1U << 24); // RELOAD   - Disable reload mode
    i2c->CR2 |=  (1U << 25); // AUTOEND  - Automatic STOP generation
}

// Initialization and configuration

void I2C_Enable(I2C_TypeDef *i2c)
{
    i2c->CR1 |= (1U << 0); // PE
}

void I2C_Disable(I2C_TypeDef *i2c)
{
    i2c->CR1 &= ~(1U << 0); // PE
}

void I2C_SetTiming(I2C_TypeDef *i2c, uint32_t timing)
{
    // TIMINGR must be configured while PE is cleared
    i2c->TIMINGR = timing;
}

void I2C_SetAddress(I2C_TypeDef *i2c, uint8_t address)
{
    if (address > 127U)
        return;

    i2c->CR2 &= ~(0x3FFU << 0);           // SADD - Clear address
    i2c->CR2 |= ((uint32_t)address << 1); // 7-bit address
}

void I2C_SetDirection(I2C_TypeDef *i2c, uint8_t direction)
{
    if (direction > 1U)
        return;

    i2c->CR2 &= ~(1U << 10);                 // RD_WRN
    i2c->CR2 |= ((uint32_t)direction << 10);
}

void I2C_SetByteCount(I2C_TypeDef *i2c, uint8_t length)
{
    i2c->CR2 &= ~(0xFFU << 16);           // NBYTES
    i2c->CR2 |= ((uint32_t)length << 16);
}

// Transfer control

void I2C_Start(I2C_TypeDef *i2c)
{
    i2c->CR2 |= (1U << 13); // START
}

void I2C_Stop(I2C_TypeDef *i2c)
{
    i2c->CR2 |= (1U << 14); // STOP
}

void I2C_ClearStop(I2C_TypeDef *i2c)
{
    i2c->ICR = (1U << 5); // STOPCF
}

// Status

uint8_t I2C_TXReady(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 1) & 1U; // TXIS
}

uint8_t I2C_RXReady(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 2) & 1U; // RXNE
}

uint8_t I2C_Busy(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 15) & 1U; // BUSY
}

uint8_t I2C_TransferComplete(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 6) & 1U; // TC
}

uint8_t I2C_StopDetected(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 5) & 1U; // STOPF
}

// Error handling

uint8_t I2C_NACK(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 4) & 1U; // NACKF
}

void I2C_ClearNACK(I2C_TypeDef *i2c)
{
    i2c->ICR = (1U << 4); // NACKCF
}

uint8_t I2C_BusError(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 8) & 1U; // BERR
}

void I2C_ClearBusError(I2C_TypeDef *i2c)
{
    i2c->ICR = (1U << 8); // BERRCF
}

uint8_t I2C_ArbitrationLost(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 9) & 1U; // ARLO
}

void I2C_ClearArbitrationLost(I2C_TypeDef *i2c)
{
    i2c->ICR = (1U << 9); // ARLOCF
}

uint8_t I2C_Overrun(I2C_TypeDef *i2c)
{
    return (i2c->ISR >> 10) & 1U; // OVR
}

void I2C_ClearOverrun(I2C_TypeDef *i2c)
{
    i2c->ICR = (1U << 10); // OVRCF
}

// Internal polling helpers

static uint8_t I2C_WaitFlag(I2C_TypeDef *i2c, uint32_t mask)
{
    uint32_t timeout = I2C_TIMEOUT;

    while (timeout--)
    {
        uint32_t status = i2c->ISR;

        // NACKF, BERR, ARLO, OVR
        if (status & ((1U << 4) | (7U << 8)))
            return 0;

        if (status & mask)
            return 1;
    }

    return 0;
}

static uint8_t I2C_WaitIdle(I2C_TypeDef *i2c)
{
    uint32_t timeout = I2C_TIMEOUT;

    while (I2C_Busy(i2c))
    {
        if (!timeout--)
            return 0;
    }

    return 1;
}

// Single-byte transmission and reception

void I2C_WriteByte(I2C_TypeDef *i2c, uint8_t data)
{
    if (!I2C_WaitFlag(i2c, 1U << 1))
        return;

    i2c->TXDR = data;
}

uint8_t I2C_ReadByte(I2C_TypeDef *i2c)
{
    if (!I2C_WaitFlag(i2c, 1U << 2))
        return 0;

    return (uint8_t)i2c->RXDR;
}

// Buffer transmission and reception

void I2C_WriteBuffer(I2C_TypeDef *i2c, uint8_t address,
                     const uint8_t *data, uint8_t length)
{
    if (address > 127U || length == 0U || !data)
        return;

    if (!I2C_WaitIdle(i2c))
        return;

    I2C_ClearStop(i2c);
    I2C_ClearNACK(i2c);

    I2C_SetAddress(i2c, address);
    I2C_SetDirection(i2c, I2C_WRITE);
    I2C_SetByteCount(i2c, length);

    i2c->CR2 |= (1U << 25); // AUTOEND

    I2C_Start(i2c);

    for (uint32_t i = 0; i < length; i++)
    {
        if (!I2C_WaitFlag(i2c, 1U << 1))
            return;

        i2c->TXDR = data[i];
    }

    if (I2C_WaitFlag(i2c, 1U << 5))
        I2C_ClearStop(i2c);
}

void I2C_ReadBuffer(I2C_TypeDef *i2c, uint8_t address,
                    uint8_t *data, uint8_t length)
{
    if (address > 127U || length == 0U || !data)
        return;

    if (!I2C_WaitIdle(i2c))
        return;

    I2C_ClearStop(i2c);
    I2C_ClearNACK(i2c);

    I2C_SetAddress(i2c, address);
    I2C_SetDirection(i2c, I2C_READ);
    I2C_SetByteCount(i2c, length);

    i2c->CR2 |= (1U << 25); // AUTOEND

    I2C_Start(i2c);

    for (uint32_t i = 0; i < length; i++)
    {
        if (!I2C_WaitFlag(i2c, 1U << 2))
            return;

        data[i] = (uint8_t)i2c->RXDR;
    }

    if (I2C_WaitFlag(i2c, 1U << 5))
        I2C_ClearStop(i2c);
}

// Device register access

void I2C_WriteRegister(I2C_TypeDef *i2c, uint8_t address,
                       uint8_t reg, uint8_t data)
{
    uint8_t buffer[2] = {reg, data};

    I2C_WriteBuffer(i2c, address, buffer, 2);
}

uint8_t I2C_ReadRegister(I2C_TypeDef *i2c, uint8_t address,
                         uint8_t reg)
{
    uint8_t data = 0;

    I2C_ReadRegisters(i2c, address, reg, &data, 1);

    return data;
}

void I2C_ReadRegisters(I2C_TypeDef *i2c, uint8_t address,
                       uint8_t reg, uint8_t *data, uint8_t length)
{
    if (address > 127U || length == 0U || !data)
        return;

    if (!I2C_WaitIdle(i2c))
        return;

    I2C_ClearStop(i2c);
    I2C_ClearNACK(i2c);

    // Write register address without generating STOP
    I2C_SetAddress(i2c, address);
    I2C_SetDirection(i2c, I2C_WRITE);
    I2C_SetByteCount(i2c, 1);

    i2c->CR2 &= ~(1U << 25); // AUTOEND

    I2C_Start(i2c);

    if (!I2C_WaitFlag(i2c, 1U << 1))
        return;

    i2c->TXDR = reg;

    if (!I2C_WaitFlag(i2c, 1U << 6))
        return;

    // Repeated START followed by read
    I2C_SetDirection(i2c, I2C_READ);
    I2C_SetByteCount(i2c, length);

    i2c->CR2 |= (1U << 25); // AUTOEND

    I2C_Start(i2c);

    for (uint32_t i = 0; i < length; i++)
    {
        if (!I2C_WaitFlag(i2c, 1U << 2))
            return;

        data[i] = (uint8_t)i2c->RXDR;
    }

    if (I2C_WaitFlag(i2c, 1U << 5))
        I2C_ClearStop(i2c);
}
