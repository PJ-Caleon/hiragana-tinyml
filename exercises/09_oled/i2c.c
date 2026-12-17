/* EXERCISE 09_oled — write your code here.
 * Contract: i2c.h. Lessons and hints: README.md in this folder. */
#include "i2c.h"

status_t i2c_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpiob) {
    /* TODO: implement i2c_gpio_init (see i2c.h) */
    (void)rcc; (void)gpiob;
    return ST_TODO;
}

status_t i2c_init(i2c_regs_t *i2c, uint32_t pclk1_hz) {
    /* TODO: implement i2c_init (see i2c.h) */
    (void)i2c; (void)pclk1_hz;
    return ST_TODO;
}

status_t i2c_write(i2c_regs_t *i2c, uint8_t addr7, uint8_t control,
                   const uint8_t *data, size_t n, uint32_t timeout) {
    /* TODO: implement i2c_write (see i2c.h) */
    (void)i2c; (void)addr7; (void)control; (void)data; (void)n; (void)timeout;
    return ST_TODO;
}
