#include "../Inc/GPIO.h"
#include "../Inc/SPI.h"

#include "../Inc/GPIO.h"

// Initialization and configuration

void SPI_Init(SPI_TypeDef *spi)
{
    // Control Register 1
    spi->CR1 &= ~(1U << 6);  // SPE      - Disable SPI during configuration
    spi->CR1 &= ~(1U << 0);  // CPHA     - Sample on first clock edge
    spi->CR1 &= ~(1U << 1);  // CPOL     - Clock idle LOW
    spi->CR1 |=  (1U << 2);  // MSTR     - Master mode
    spi->CR1 &= ~(7U << 3);  // BR       - Clear baud rate prescaler
    spi->CR1 |=  (1U << 3);  // BR       - Divide peripheral clock by 4
    spi->CR1 &= ~(1U << 7);  // LSBFIRST - MSB first
    spi->CR1 |=  (1U << 8);  // SSI      - Internal NSS HIGH
    spi->CR1 |=  (1U << 9);  // SSM      - Software slave management
    spi->CR1 &= ~(1U << 10); // RXONLY   - Full-duplex communication
    spi->CR1 &= ~(1U << 15); // BIDIMODE - Two-line communication

    // Control Register 2
    spi->CR2 &= ~(15U << 8); // DS       - Clear data size
    spi->CR2 |=  (7U << 8);  // DS       - 8-bit data frames
    spi->CR2 |=  (1U << 12); // FRXTH    - 8-bit receive FIFO threshold
}

void SPI_Enable(SPI_TypeDef *spi)
{
    spi->CR1 |= (1U << 6); // SPE
}

void SPI_Disable(SPI_TypeDef *spi)
{
    spi->CR1 &= ~(1U << 6); // SPE
}

// Status

uint8_t SPI_TXReady(SPI_TypeDef *spi)
{
    return (spi->SR >> 1) & 1U; // TXE - Transmit FIFO ready
}

uint8_t SPI_RXReady(SPI_TypeDef *spi)
{
    return spi->SR & 1U; // RXNE - Receive FIFO not empty
}

uint8_t SPI_Busy(SPI_TypeDef *spi)
{
    return (spi->SR >> 7) & 1U; // BSY - Communication in progress
}

// Single-byte transmission and reception

void SPI_WriteByte(SPI_TypeDef *spi, uint8_t data)
{
    while (!SPI_TXReady(spi)) {}

    // Use 8-bit access to prevent data packing
    *(volatile uint8_t *)&spi->DR = data;

    while (!SPI_RXReady(spi)) {}

    // Discard received byte to prevent overrun
    (void)*(volatile uint8_t *)&spi->DR;
}

uint8_t SPI_ReadByte(SPI_TypeDef *spi)
{
    while (!SPI_TXReady(spi)) {}

    // Transmit dummy byte to generate clock pulses in master mode
    *(volatile uint8_t *)&spi->DR = 0xFF;

    while (!SPI_RXReady(spi)) {}

    return *(volatile uint8_t *)&spi->DR;
}

uint8_t SPI_TransferByte(SPI_TypeDef *spi, uint8_t data)
{
    while (!SPI_TXReady(spi)) {}

    // Simultaneously transmit and receive one byte
    *(volatile uint8_t *)&spi->DR = data;

    while (!SPI_RXReady(spi)) {}

    return *(volatile uint8_t *)&spi->DR;
}

// Software chip select (active LOW)

void SPI_Select(GPIO_TypeDef *port, uint8_t pin)
{
    GPIO_Write(port, pin, GPIO_LOW);
}

void SPI_Deselect(GPIO_TypeDef *port, uint8_t pin)
{
    GPIO_Write(port, pin, GPIO_HIGH);
}

// Set master or slave mode

void SPI_SetMode(SPI_TypeDef *spi, uint8_t mode)
{
    if (mode > 1U)
        return;

    if (mode == SPI_MASTER)
    {
        spi->CR1 |= (1U << 2); // MSTR - Master mode
        spi->CR1 |= (1U << 8); // SSI  - Internal NSS HIGH
        spi->CR1 |= (1U << 9); // SSM  - Software NSS management
    }
    else
    {
        spi->CR1 &= ~(1U << 2); // MSTR - Slave mode
        spi->CR1 &= ~(1U << 8); // SSI  - Clear internal NSS
        spi->CR1 &= ~(1U << 9); // SSM  - Hardware NSS management
    }
}

// Set clock polarity and phase

void SPI_SetClockMode(SPI_TypeDef *spi, uint8_t mode)
{
    if (mode > 3U)
        return;

    spi->CR1 &= ~(3U << 0); // CPOL, CPHA - Clear clock mode
    spi->CR1 |= mode;       // CPOL, CPHA - Set clock mode
}

// Set clock prescaler

void SPI_SetPrescaler(SPI_TypeDef *spi, uint8_t prescaler)
{
    if (prescaler > 7U)
        return;

    spi->CR1 &= ~(7U << 3);                // BR - Clear prescaler
    spi->CR1 |= ((uint32_t)prescaler << 3); // BR - Set prescaler
}

// Set data frame size (4-16 bits)

void SPI_SetDataSize(SPI_TypeDef *spi, uint8_t bits)
{
    if (bits < 4U || bits > 16U)
        return;

    spi->CR2 &= ~(15U << 8);       // DS - Clear data size
    spi->CR2 |= ((bits - 1U) << 8); // DS - Encode frame size as bits minus 1

    if (bits <= 8U)
    {
        spi->CR2 |= (1U << 12);  // FRXTH - 8-bit FIFO threshold
    }
    else
    {
        spi->CR2 &= ~(1U << 12); // FRXTH - 16-bit FIFO threshold
    }
}

// Set transmission bit order

void SPI_SetBitOrder(SPI_TypeDef *spi, uint8_t lsb_first)
{
    if (lsb_first > 1U)
        return;

    spi->CR1 &= ~(1U << 7);                // LSBFIRST - Clear bit order
    spi->CR1 |= ((uint32_t)lsb_first << 7); // LSBFIRST - Set bit order
}

// Buffer transmission and reception

void SPI_WriteBuffer(SPI_TypeDef *spi, const uint8_t *data, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++)
    {
        SPI_WriteByte(spi, data[i]);
    }
}

void SPI_ReadBuffer(SPI_TypeDef *spi, uint8_t *data, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++)
    {
        data[i] = SPI_ReadByte(spi);
    }
}

void SPI_TransferBuffer(SPI_TypeDef *spi, const uint8_t *tx,
                        uint8_t *rx, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++)
    {
        rx[i] = SPI_TransferByte(spi, tx[i]);
    }
}

// Error handling

uint8_t SPI_Overrun(SPI_TypeDef *spi)
{
    return (spi->SR >> 6) & 1U; // OVR - Receive FIFO overrun
}

void SPI_ClearOverrun(SPI_TypeDef *spi)
{
    // OVR clearing sequence: read DR followed by SR
    (void)*(volatile uint8_t *)&spi->DR;
    (void)spi->SR;
}

uint8_t SPI_ModeFault(SPI_TypeDef *spi)
{
    return (spi->SR >> 5) & 1U; // MODF - Master mode fault
}

void SPI_ClearModeFault(SPI_TypeDef *spi)
{
    // MODF clearing sequence: read SR followed by writing CR1
    (void)spi->SR;
    spi->CR1 &= ~(1U << 6); // SPE - Keep SPI disabled
}





