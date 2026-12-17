#ifndef UART_H
#define UART_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#include "stm32f401_regs.h"
/* PA9 = TX, PA10 = RX, alternate function 7. Also enables both clocks. */
status_t uart_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpioa);
/* 8N1, oversampling by 16. Enables UE, TE, RE. */
status_t uart_init(usart_regs_t *u, uint32_t pclk_hz, uint32_t baud);
status_t uart_write_byte(usart_regs_t *u, uint8_t b, uint32_t timeout);
status_t uart_write(usart_regs_t *u, const uint8_t *data, size_t n, uint32_t timeout);
/* ST_OK: *b valid. ST_PENDING: nothing received.
 * ST_ERR_BUS: overrun/framing/noise flag set (read DR to clear it). */
status_t uart_read_byte(usart_regs_t *u, uint8_t *b);
#endif
