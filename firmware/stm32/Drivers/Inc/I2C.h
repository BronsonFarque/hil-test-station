#ifndef I2C_H
#define I2C_H

#include <stdint.h>

#define APB1PERIPH_BASE 0x40000000UL

#define I2C1_BASE (APB1PERIPH_BASE + 0x5400UL)
#define I2C2_BASE (APB1PERIPH_BASE + 0x5800UL)
#define I2C3_BASE (APB1PERIPH_BASE + 0x5C00UL)

typedef struct
{
    volatile uint32_t CR1;         // 0x00
    volatile uint32_t CR2;         // 0x04
    volatile uint32_t OAR1;        // 0x08
    volatile uint32_t OAR2;        // 0x0C
    volatile uint32_t TIMINGR;     // 0x10
    volatile uint32_t TIMEOUTR;    // 0x14
    volatile uint32_t ISR;         // 0x18
    volatile uint32_t ICR;         // 0x1C
    volatile const uint32_t PECR;  // 0x20
    volatile const uint32_t RXDR;  // 0x24
    volatile uint32_t TXDR;        // 0x28

} I2C_TypeDef;

#define I2C1 ((I2C_TypeDef *)I2C1_BASE)
#define I2C2 ((I2C_TypeDef *)I2C2_BASE)
#define I2C3 ((I2C_TypeDef *)I2C3_BASE)

// Transfer direction
#define I2C_WRITE 0U
#define I2C_READ  1U

// Initialization and configuration
void I2C_Init(I2C_TypeDef *i2c);
void I2C_Enable(I2C_TypeDef *i2c);
void I2C_Disable(I2C_TypeDef *i2c);

void I2C_SetTiming(I2C_TypeDef *i2c, uint32_t timing);
void I2C_SetAddress(I2C_TypeDef *i2c, uint8_t address);
void I2C_SetDirection(I2C_TypeDef *i2c, uint8_t direction);
void I2C_SetByteCount(I2C_TypeDef *i2c, uint8_t length);

// Transfer control
void I2C_Start(I2C_TypeDef *i2c);
void I2C_Stop(I2C_TypeDef *i2c);
void I2C_ClearStop(I2C_TypeDef *i2c);

// Status
uint8_t I2C_TXReady(I2C_TypeDef *i2c);
uint8_t I2C_RXReady(I2C_TypeDef *i2c);
uint8_t I2C_Busy(I2C_TypeDef *i2c);
uint8_t I2C_TransferComplete(I2C_TypeDef *i2c);
uint8_t I2C_StopDetected(I2C_TypeDef *i2c);

// Data transmission and reception
void I2C_WriteByte(I2C_TypeDef *i2c, uint8_t data);
uint8_t I2C_ReadByte(I2C_TypeDef *i2c);

void I2C_WriteBuffer(I2C_TypeDef *i2c, uint8_t address, const uint8_t *data, uint8_t length);
void I2C_ReadBuffer(I2C_TypeDef *i2c, uint8_t address, uint8_t *data, uint8_t length);

// Device register access
void I2C_WriteRegister(I2C_TypeDef *i2c, uint8_t address, uint8_t reg, uint8_t data);
uint8_t I2C_ReadRegister(I2C_TypeDef *i2c, uint8_t address, uint8_t reg);

void I2C_ReadRegisters(I2C_TypeDef *i2c, uint8_t address, uint8_t reg, uint8_t *data, uint8_t length);

// Error handling
uint8_t I2C_NACK(I2C_TypeDef *i2c);
void I2C_ClearNACK(I2C_TypeDef *i2c);

uint8_t I2C_BusError(I2C_TypeDef *i2c);
void I2C_ClearBusError(I2C_TypeDef *i2c);

uint8_t I2C_ArbitrationLost(I2C_TypeDef *i2c);
void I2C_ClearArbitrationLost(I2C_TypeDef *i2c);

uint8_t I2C_Overrun(I2C_TypeDef *i2c);
void I2C_ClearOverrun(I2C_TypeDef *i2c);

#endif // I2C_H
