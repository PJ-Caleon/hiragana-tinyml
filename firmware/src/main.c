/* YOU WRITE THIS (Phase H). Everything it calls comes from your exercises. */
#include "app.h"
#include "model_data.h"
#include "oled.h"
#include "stm32f401_regs.h"
#include "uart.h"

int main(void) {
    static app_t app;            /* static, not stack: it is several KB */
    (void)app_init(&app, &g_model);

    /* TODO 1: UART pins + USART1 at 115200 (APB2 = 84 MHz). */
    /* TODO 2: I2C1 pins + I2C1 (APB1 = 42 MHz), then oled_init with a tx
     *         function that wraps i2c_write. Address 0x3C. */
    /* TODO 3: perf_dwt_init; write a now_us() using DWT_CYCCNT. */
    /* TODO 4: perf_stack_paint between _sstack and somewhere below the
     *         current stack pointer (never paint the live stack!). */
    /* TODO 5: enable RXNEIE + NVIC (IRQ 37 -> NVIC_ISER1 bit 5) and define
     *         USART1_IRQHandler pushing bytes into a ring_t. */
    for (;;) {
        /* TODO 6: ring_pop -> parser_feed -> app_handle -> proto_encode
         *         -> uart_write. On parser error reply PKT_ERROR.
         * TODO 7: if app_out.has_pred, update the OLED. */
    }
}
