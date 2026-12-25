#include <stdint.h>
#include "Device_Headers/UART.h"

void UART_Init(UART_TypeDef *uart)
{

	UART_Disable(uart);
	uart->CR1 &= ~(1U << 28); //M1
	uart->CR1 &= ~(1U << 12); //M0
	uart->CR1 &= ~(1U << 15); //OVER8
	uart->CR1 &= ~(1U << 10); //PCE

	uart->CR1 |= (1U << 3); //TE

	uart->CR1 |= (1U << 2); //RE

	uart->CR2 &= ~(1U << 11); //CLKEN
	uart->CR2 &= ~(3U << 12); //STOP

}

void UART_Enable(UART_TypeDef *uart)
{
	uart->CR1 |= (1U << 0); //UE
}

void UART_Disable(UART_TypeDef *uart)
{
	uart->CR1 &= ~(1U << 0); //UE
}

void UART_SetBaudRate(UART_TypeDef *uart, uint32_t uart_clk, uint32_t baud_rate)
{
	uart->BRR = (uart_clk + baud_rate / 2U) / baud_rate;
}

// Transmitter and receiver control

void UART_EnableTX(UART_TypeDef *uart)
{
    uart->CR1 |= (1U << 3);  // Set TE
}

void UART_DisableTX(UART_TypeDef *uart)
{
    uart->CR1 &= ~(1U << 3); // Clear TE
}

void UART_EnableRX(UART_TypeDef *uart)
{
    uart->CR1 |= (1U << 2);  // Set RE
}

void UART_DisableRX(UART_TypeDef *uart)
{
    uart->CR1 &= ~(1U << 2); // Clear RE
}

uint8_t UART_TXReady(UART_TypeDef *uart)
{
	return ((uart->ISR >> 7) & 1U);
}

uint8_t UART_RXReady(UART_TypeDef *uart)
{
	return ((uart->ISR >> 5) & 1U);
}

uint8_t UART_TXComplete(UART_TypeDef *uart)
{
	return ((uart->ISR >> 6) & 1U);
}

void UART_WriteByte(UART_TypeDef *uart, uint8_t data)
{
	while (!UART_TXReady(uart)) {
		continue;
	}

	uart->TDR = data;
}

uint8_t UART_ReadByte(UART_TypeDef *uart)
{
	while (!UART_RXReady(uart)) {
			continue;
		}
	return uart->RDR;
}

void UART_WriteString(UART_TypeDef *uart, const char *str)
{
	uint32_t i = 0;

	while (str[i] != '\0') {
		UART_WriteByte(uart, str[i]);
		i++;
	}
}

void UART_WriteBuffer(UART_TypeDef *uart, const uint8_t *data, uint32_t length)
{
	for (uint32_t i = 0; i < length; i++) {
		UART_WriteByte(uart, data[i]);
	}
}

uint8_t UART_Overrun(UART_TypeDef *uart)
{
    return ((uart->ISR >> 3) & 1U);
}

void UART_ClearOverrun(UART_TypeDef *uart)
{
    uart->ICR = (1U << 3);
}



