/* Provided infrastructure: register layouts from RM0368. No CMSIS, no HAL, no LL.
 * Drivers take these as POINTERS, so host tests can pass a fake struct in RAM. */
#ifndef STM32F401_REGS_H
#define STM32F401_REGS_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
    volatile uint32_t CR, PLLCFGR, CFGR, CIR, AHB1RSTR, AHB2RSTR, RSV0[2],
        APB1RSTR, APB2RSTR, RSV1[2], AHB1ENR, AHB2ENR, RSV2[2], APB1ENR, APB2ENR;
} rcc_regs_t;
typedef struct {
    volatile uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFR[2];
} gpio_regs_t;
typedef struct { volatile uint32_t SR, DR, BRR, CR1, CR2, CR3, GTPR; } usart_regs_t;
typedef struct {
    volatile uint32_t CR1, CR2, OAR1, OAR2, DR, SR1, SR2, CCR, TRISE;
} i2c_regs_t;

_Static_assert(offsetof(rcc_regs_t, AHB1ENR) == 0x30, "RCC layout");
_Static_assert(offsetof(rcc_regs_t, APB2ENR) == 0x44, "RCC layout");

#define RCC          ((rcc_regs_t *)0x40023800u)
#define GPIOA        ((gpio_regs_t *)0x40020000u)
#define GPIOB        ((gpio_regs_t *)0x40020400u)
#define USART1       ((usart_regs_t *)0x40011000u)
#define I2C1         ((i2c_regs_t *)0x40005400u)
#define NVIC_ISER1   (*(volatile uint32_t *)0xE000E104u)   /* IRQ 32..63 */
#define DEMCR        ((volatile uint32_t *)0xE000EDFCu)
#define DWT_CTRL     ((volatile uint32_t *)0xE0001000u)
#define DWT_CYCCNT   ((volatile uint32_t *)0xE0001004u)
#endif
