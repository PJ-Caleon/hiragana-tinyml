/* EXERCISE 09_oled — implementation.
 * Contract: i2c.h. Lessons and hints: README.md in this folder. */
#include "i2c.h"

#define CR1_PE     (1u << 0)
#define CR1_START  (1u << 8)
#define CR1_STOP   (1u << 9)
#define CR1_SWRST  (1u << 15)
#define SR1_SB     (1u << 0)
#define SR1_ADDR   (1u << 1)
#define SR1_BTF    (1u << 2)
#define SR1_TXE    (1u << 7)
#define SR1_AF     (1u << 10)
#define SR2_BUSY   (1u << 1)

status_t i2c_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpiob) {
    if (!rcc || !gpiob) return ST_ERR_ARG;
    rcc->AHB1ENR |= 1u << 1;                      /* GPIOB clock */
    rcc->APB1ENR |= 1u << 21;                     /* I2C1 clock */
    gpiob->AFR[0] = (gpiob->AFR[0] & ~0xFF000000u) | 0x44000000u;  /* AF4 */
    gpiob->OTYPER |= 3u << 6;                     /* open drain */
    gpiob->PUPDR = (gpiob->PUPDR & ~((3u << 12) | (3u << 14)))
                   | (1u << 12) | (1u << 14);     /* pull-ups */
    gpiob->MODER = (gpiob->MODER & ~((3u << 12) | (3u << 14)))
                   | (2u << 12) | (2u << 14);     /* PB6, PB7 alternate */
    return ST_OK;
}

status_t i2c_init(i2c_regs_t *i2c, uint32_t pclk1_hz) {
    if (!i2c || pclk1_hz < 2000000u) return ST_ERR_ARG;
    uint32_t mhz = pclk1_hz / 1000000u;
    i2c->CR1 = CR1_SWRST;
    i2c->CR1 = 0;
    i2c->CR2 = mhz;
    i2c->CCR = pclk1_hz / (2u * 100000u);         /* 100 kHz */
    i2c->TRISE = mhz + 1u;                        /* 1000 ns max rise */
    i2c->CR1 = CR1_PE;
    return ST_OK;
}

static status_t wait_flag(i2c_regs_t *i2c, uint32_t flag, uint32_t timeout) {
    for (;;) {
        uint32_t sr1 = i2c->SR1;
        if (sr1 & SR1_AF) {
            i2c->SR1 = sr1 & ~SR1_AF;
            return ST_ERR_BUS;
        }
        if (sr1 & flag) return ST_OK;
        if (timeout-- == 0) return ST_ERR_TIMEOUT;
    }
}

status_t i2c_write(i2c_regs_t *i2c, uint8_t addr7, uint8_t control,
                   const uint8_t *data, size_t n, uint32_t timeout) {
    if (!i2c || (!data && n)) return ST_ERR_ARG;

    for (uint32_t t = timeout; i2c->SR2 & SR2_BUSY; )   /* previous STOP done? */
        if (t-- == 0) { i2c->CR1 |= CR1_STOP; return ST_ERR_TIMEOUT; }

    i2c->CR1 |= CR1_START;
    status_t s = wait_flag(i2c, SR1_SB, timeout);
    if (s == ST_OK) {
        i2c->DR = (uint32_t)addr7 << 1;
        s = wait_flag(i2c, SR1_ADDR, timeout);
    }
    if (s == ST_OK) {
        (void)i2c->SR1;                           /* SR1 then SR2 clears ADDR */
        (void)i2c->SR2;
        s = wait_flag(i2c, SR1_TXE, timeout);
    }
    if (s == ST_OK) i2c->DR = control;
    for (size_t i = 0; s == ST_OK && i < n; i++) {
        s = wait_flag(i2c, SR1_TXE, timeout);
        if (s == ST_OK) i2c->DR = data[i];
    }
    if (s == ST_OK) s = wait_flag(i2c, SR1_BTF, timeout);
    i2c->CR1 |= CR1_STOP;
    return s;
}
