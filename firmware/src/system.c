/* Provided infrastructure: HSI 16 MHz -> PLL -> 84 MHz (RM0368 ch. 3 and 6).
 * AHB = 84 MHz, APB1 = 42 MHz (I2C1), APB2 = 84 MHz (USART1). */
#include "stm32f401_regs.h"
#define FLASH_ACR (*(volatile uint32_t *)0x40023C00u)
void clock_init(void) {
    FLASH_ACR = 2u | (1u << 8) | (1u << 9) | (1u << 10);     /* 2 wait states, caches */
    RCC->PLLCFGR = 16u | (336u << 6) | (1u << 16) | (7u << 24); /* M16 N336 P4 Q7, HSI */
    RCC->CR |= (1u << 24);
    while (!(RCC->CR & (1u << 25))) { }
    RCC->CFGR = (RCC->CFGR & ~(7u << 10)) | (4u << 10);      /* APB1 = AHB/2 */
    RCC->CFGR = (RCC->CFGR & ~3u) | 2u;                      /* SYSCLK = PLL */
    while ((RCC->CFGR & (3u << 2)) != (2u << 2)) { }
}
