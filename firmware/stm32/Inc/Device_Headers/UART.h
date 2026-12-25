#ifndef UART_H
#define UART_H

#include <stdint.h>

#define APB1PERIPH_BASE 0x40000000UL

#define USART2_BASE (APB1PERIPH_BASE + 0x4400UL)
#define USART3_BASE (APB1PERIPH_BASE + 0x4800UL)
#define UART4_BASE  (APB1PERIPH_BASE + 0x4C00UL)
#define UART5_BASE  (APB1PERIPH_BASE + 0x5000UL)

typedef struct
{
    volatile uint32_t CR1;        // 0x00
    volatile uint32_t CR2;        // 0x04
    volatile uint32_t CR3;        // 0x08
    volatile uint32_t BRR;        // 0x0C
    volatile uint32_t GTPR;       // 0x10
    volatile uint32_t RTOR;       // 0x14
    volatile uint32_t RQR;        // 0x18
    volatile uint32_t ISR;        // 0x1C
    volatile uint32_t ICR;        // 0x20
    volatile const uint32_t RDR;  // 0x24
    volatile uint32_t TDR;        // 0x28
} UART_TypeDef;

#define USART2 ((UART_TypeDef *)USART2_BASE)
#define USART3 ((UART_TypeDef *)USART3_BASE)
#define UART4  ((UART_TypeDef *)UART4_BASE)
#define UART5  ((UART_TypeDef *)UART5_BASE)

// Initialization and configuration
void UART_Init(UART_TypeDef *uart);
void UART_Enable(UART_TypeDef *uart);
void UART_Disable(UART_TypeDef *uart);

void UART_SetBaudRate(UART_TypeDef *uart, uint32_t uart_clk, uint32_t baud_rate);

// Transmitter and receiver control
void UART_EnableTX(UART_TypeDef *uart);
void UART_DisableTX(UART_TypeDef *uart);
void UART_EnableRX(UART_TypeDef *uart);
void UART_DisableRX(UART_TypeDef *uart);

// Status
uint8_t UART_TXReady(UART_TypeDef *uart);
uint8_t UART_RXReady(UART_TypeDef *uart);
uint8_t UART_TXComplete(UART_TypeDef *uart);

// Data transmission and reception
void UART_WriteByte(UART_TypeDef *uart, uint8_t data);
uint8_t UART_ReadByte(UART_TypeDef *uart);

void UART_WriteString(UART_TypeDef *uart, const char *str);

void UART_WriteBuffer(UART_TypeDef *uart, const uint8_t *data, uint32_t length);

// Error handling
uint8_t UART_Overrun(UART_TypeDef *uart);
void UART_ClearOverrun(UART_TypeDef *uart);

#endif // UART_H
