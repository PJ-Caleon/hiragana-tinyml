#ifndef I2C_H
#define I2C_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#include "stm32f401_regs.h"
/* PB6 = SCL, PB7 = SDA: AF4, open-drain, pull-up. Enables both clocks. */
status_t i2c_gpio_init(rcc_regs_t *rcc, gpio_regs_t *gpiob);
status_t i2c_init(i2c_regs_t *i2c, uint32_t pclk1_hz);     /* 100 kHz standard mode */
/* START, addr+W, control byte, data[n], STOP. Every wait is bounded.
 * ST_ERR_BUS on NACK (AF), ST_ERR_TIMEOUT on stuck flag; always STOP. */
status_t i2c_write(i2c_regs_t *i2c, uint8_t addr7, uint8_t control,
                   const uint8_t *data, size_t n, uint32_t timeout);
#endif
