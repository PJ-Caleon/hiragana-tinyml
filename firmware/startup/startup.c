/* Provided infrastructure: vector table and reset handler. */
#include <stdint.h>
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);
void clock_init(void);
void Reset_Handler(void);
void Default_Handler(void) { for (;;) { } }
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

#pragma GCC diagnostic ignored "-Woverride-init"
__attribute__((section(".isr_vector"), used))
static void (*const vectors[16 + 85])(void) = {
    [0 ... 100] = Default_Handler,
    [0] = (void (*)(void))&_estack,
    [1] = Reset_Handler,
    [16 + 37] = USART1_IRQHandler,
};

void Reset_Handler(void) {
    *(volatile uint32_t *)0xE000ED88u |= (0xFu << 20);       /* enable FPU */
    __asm volatile("dsb\n isb");
    uint32_t *src = &_sidata, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; dst++) *dst = 0;
    clock_init();
    main();
    for (;;) { }
}
