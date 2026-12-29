#ifndef APP_INC_PINMAP_H_
#define APP_INC_PINMAP_H_

#include "GPIO.h"
#include "RCC.h"

// Pin numbers are GPIO bit indices, not masks.
// Active demo: NUCLEO-L476RG LD2 (PA5).
#define BOARD_LED_PORT GPIOA
#define BOARD_LED_PIN 5
#define BOARD_LED_CLOCK RCC_GPIOAEN

// Proposed STM32-to-ESP32-S3 wiring: HIL-Bench.pdf, Rev A, sheet 03.
// These assignments do not configure hardware. Verify wiring before use.
// PA5 is also LD2; the proposed DAC2 route requires the board modification in the drawing.

// Reset and boot (open-drain)
#define HIL_RESET_PORT GPIOC
#define HIL_RESET_PIN 8
#define HIL_BOOT_PORT GPIOC
#define HIL_BOOT_PIN 9

// DAC outputs to DUT analog inputs
#define HIL_ANALOG1_PORT GPIOA
#define HIL_ANALOG1_PIN 4
#define HIL_ANALOG2_PORT GPIOA
#define HIL_ANALOG2_PIN 5

// Interrupt stimulus outputs
#define HIL_IRQ1_PORT GPIOA
#define HIL_IRQ1_PIN 1
#define HIL_IRQ1_AF 1
#define HIL_IRQ2_PORT GPIOA
#define HIL_IRQ2_PIN 8
#define HIL_IRQ2_AF 1

// Timer capture inputs
#define HIL_PWM1_PORT GPIOC
#define HIL_PWM1_PIN 6
#define HIL_PWM1_AF 2
#define HIL_PWM2_PORT GPIOC
#define HIL_PWM2_PIN 7
#define HIL_PWM2_AF 2
#define HIL_RESPONSE_PORT GPIOA
#define HIL_RESPONSE_PIN 0
#define HIL_RESPONSE_AF 1

// STM32 USART3 to DUT UART1
#define HIL_UART1_RX_PORT GPIOC
#define HIL_UART1_RX_PIN 11
#define HIL_UART1_RX_AF 7
#define HIL_UART1_TX_PORT GPIOC
#define HIL_UART1_TX_PIN 10
#define HIL_UART1_TX_AF 7

// STM32 I2C1 (open-drain)
#define HIL_I2C_SDA_PORT GPIOB
#define HIL_I2C_SDA_PIN 9
#define HIL_I2C_SDA_AF 4
#define HIL_I2C_SCL_PORT GPIOB
#define HIL_I2C_SCL_PIN 8
#define HIL_I2C_SCL_AF 4

// STM32 SPI1: chip select is GPIO, idle high
#define HIL_SPI_CS_PORT GPIOC
#define HIL_SPI_CS_PIN 4
#define HIL_SPI_MOSI_PORT GPIOA
#define HIL_SPI_MOSI_PIN 7
#define HIL_SPI_MOSI_AF 5
#define HIL_SPI_SCK_PORT GPIOB
#define HIL_SPI_SCK_PIN 3
#define HIL_SPI_SCK_AF 5
#define HIL_SPI_MISO_PORT GPIOA
#define HIL_SPI_MISO_PIN 6
#define HIL_SPI_MISO_AF 5

// STM32 USART1 to DUT UART0
#define HIL_UART0_RX_PORT GPIOB
#define HIL_UART0_RX_PIN 7
#define HIL_UART0_RX_AF 7
#define HIL_UART0_TX_PORT GPIOB
#define HIL_UART0_TX_PIN 6
#define HIL_UART0_TX_AF 7

#endif // APP_INC_PINMAP_H_
