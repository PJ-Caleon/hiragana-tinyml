/* EXERCISE 03_uart — implementation.
 * Contract: uart.h. Lessons and hints: README.md in this folder. */
#include "uart.h"

#define SR_ERRORS ((1u << 1) | (1u << 2) | (1u << 3))  /* FE, NF, ORE */
#define SR_RXNE   (1u << 5)
#define SR_TXE    (1u << 7)

status_t uart_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpioa) {
    if (!rcc || !gpioa) return ST_ERR_ARG;
    rcc->AHB1ENR |= 1u << 0;                      /* GPIOA clock */
    rcc->APB2ENR |= 1u << 4;                      /* USART1 clock */
    gpioa->MODER = (gpioa->MODER & ~((3u << 18) | (3u << 20)))
                   | (2u << 18) | (2u << 20);     /* PA9, PA10 alternate */
    gpioa->AFR[1] = (gpioa->AFR[1] & ~0xFF0u) | 0x770u;   /* AF7 */
    gpioa->PUPDR = (gpioa->PUPDR & ~(3u << 20)) | (1u << 20);  /* RX pull-up */
    return ST_OK;
}

status_t uart_init(usart_regs_t *u, uint32_t pclk_hz, uint32_t baud) {
    if (!u || !pclk_hz || !baud) return ST_ERR_ARG;
    u->CR1 = 0;
    u->CR2 = 0;
    u->CR3 = 0;
    u->BRR = (pclk_hz + baud / 2) / baud;
    u->CR1 = (1u << 13) | (1u << 3) | (1u << 2);  /* UE, TE, RE */
    return ST_OK;
}

status_t uart_write_byte(usart_regs_t *u, uint8_t b, uint32_t timeout) {
    if (!u) return ST_ERR_ARG;
    while (!(u->SR & SR_TXE)) {
        if (timeout-- == 0) return ST_ERR_TIMEOUT;
    }
    u->DR = b;
    return ST_OK;
}

status_t uart_write(usart_regs_t *u, const uint8_t *data, size_t n, uint32_t timeout) {
    if (!u || (!data && n)) return ST_ERR_ARG;
    for (size_t i = 0; i < n; i++) {
        status_t s = uart_write_byte(u, data[i], timeout);
        if (s != ST_OK) return s;
    }
    return ST_OK;
}

status_t uart_read_byte(usart_regs_t *u, uint8_t *b) {
    if (!u || !b) return ST_ERR_ARG;
    uint32_t sr = u->SR;
    if (sr & SR_ERRORS) {
        (void)u->DR;                              /* SR then DR clears the flag */
        return ST_ERR_BUS;
    }
    if (!(sr & SR_RXNE)) return ST_PENDING;
    *b = (uint8_t)u->DR;
    return ST_OK;
}
