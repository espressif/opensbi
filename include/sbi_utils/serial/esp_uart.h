// SPDX-License-Identifier: BSD-2-Clause

#ifndef __SERIAL_ESPRESSIF_H__
#define __SERIAL_ESPRESSIF_H__

#define UART_FIFO_OFF     0
#define UART_STATUS_OFF   0x1C
#define UART_STATUS_RX_CNT_M 0xFF
#define UART_STATUS_RX_CNT_S 0
#define UART_STATUS_TX_CNT_M 0xFF
#define UART_STATUS_TX_CNT_S 16

#define UART_FIFO_FULL_CNT 128

void esp_uart_putc(char ch);

int esp_uart_getc(void);

int esp_uart_init(unsigned long base);

#endif
