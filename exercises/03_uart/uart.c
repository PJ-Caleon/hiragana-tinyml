/* EXERCISE 03_uart — write your code here.
 * Contract: uart.h. Lessons and hints: README.md in this folder. */
#include "uart.h"

status_t uart_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpioa) {
    /* TODO: implement uart_gpio_init (see uart.h) */
    (void)rcc; (void)gpioa;
    return ST_TODO;
}

status_t uart_init(usart_regs_t *u, uint32_t pclk_hz, uint32_t baud) {
    /* TODO: implement uart_init (see uart.h) */
    (void)u; (void)pclk_hz; (void)baud;
    return ST_TODO;
}

status_t uart_write_byte(usart_regs_t *u, uint8_t b, uint32_t timeout) {
    /* TODO: implement uart_write_byte (see uart.h) */
    (void)u; (void)b; (void)timeout;
    return ST_TODO;
}

status_t uart_write(usart_regs_t *u, const uint8_t *data, size_t n, uint32_t timeout) {
    /* TODO: implement uart_write (see uart.h) */
    (void)u; (void)data; (void)n; (void)timeout;
    return ST_TODO;
}

status_t uart_read_byte(usart_regs_t *u, uint8_t *b) {
    /* TODO: implement uart_read_byte (see uart.h) */
    (void)u; (void)b;
    return ST_TODO;
}
