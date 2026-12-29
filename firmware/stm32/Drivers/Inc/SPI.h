#ifndef SPI_H
#define SPI_H

#include <stdint.h>

#define APB1PERIPH_BASE 0x40000000UL
#define APB2PERIPH_BASE 0x40010000UL

#define SPI1_BASE (APB2PERIPH_BASE + 0x3000UL)
#define SPI2_BASE (APB1PERIPH_BASE + 0x3800UL)
#define SPI3_BASE (APB1PERIPH_BASE + 0x3C00UL)

typedef struct
{
    volatile uint32_t CR1;          // 0x00
    volatile uint32_t CR2;          // 0x04
    volatile uint32_t SR;           // 0x08
    volatile uint32_t DR;           // 0x0C
    volatile uint32_t CRCPR;        // 0x10
    volatile const uint32_t RXCRCR; // 0x14
    volatile const uint32_t TXCRCR; // 0x18

} SPI_TypeDef;

#define SPI1 ((SPI_TypeDef *)SPI1_BASE)
#define SPI2 ((SPI_TypeDef *)SPI2_BASE)
#define SPI3 ((SPI_TypeDef *)SPI3_BASE)

// Operating modes
#define SPI_MASTER 1U
#define SPI_SLAVE  0U

// Clock modes
#define SPI_MODE_0 0U
#define SPI_MODE_1 1U
#define SPI_MODE_2 2U
#define SPI_MODE_3 3U

// Baud rate prescalers
#define SPI_DIV_2   0U
#define SPI_DIV_4   1U
#define SPI_DIV_8   2U
#define SPI_DIV_16  3U
#define SPI_DIV_32  4U
#define SPI_DIV_64  5U
#define SPI_DIV_128 6U
#define SPI_DIV_256 7U


#define SPI_MSB_FIRST 0U
#define SPI_LSB_FIRST 1U


// Initialization and configuration
void SPI_Init(SPI_TypeDef *spi);
void SPI_Enable(SPI_TypeDef *spi);
void SPI_Disable(SPI_TypeDef *spi);

void SPI_SetMode(SPI_TypeDef *spi, uint8_t mode);
void SPI_SetClockMode(SPI_TypeDef *spi, uint8_t mode);
void SPI_SetPrescaler(SPI_TypeDef *spi, uint8_t prescaler);
void SPI_SetDataSize(SPI_TypeDef *spi, uint8_t bits);
void SPI_SetBitOrder(SPI_TypeDef *spi, uint8_t lsb_first);

// Status
uint8_t SPI_TXReady(SPI_TypeDef *spi);
uint8_t SPI_RXReady(SPI_TypeDef *spi);
uint8_t SPI_Busy(SPI_TypeDef *spi);

// Data transmission and reception
void SPI_WriteByte(SPI_TypeDef *spi, uint8_t data);
uint8_t SPI_ReadByte(SPI_TypeDef *spi);
uint8_t SPI_TransferByte(SPI_TypeDef *spi, uint8_t data);

void SPI_WriteBuffer(SPI_TypeDef *spi, const uint8_t *data, uint32_t length);
void SPI_ReadBuffer(SPI_TypeDef *spi, uint8_t *data, uint32_t length);
void SPI_TransferBuffer(SPI_TypeDef *spi, const uint8_t *tx, uint8_t *rx, uint32_t length);

// Error handling
uint8_t SPI_Overrun(SPI_TypeDef *spi);
void SPI_ClearOverrun(SPI_TypeDef *spi);

uint8_t SPI_ModeFault(SPI_TypeDef *spi);
void SPI_ClearModeFault(SPI_TypeDef *spi);

#endif // SPI_H
