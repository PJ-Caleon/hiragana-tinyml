/* UART in -> app -> UART out, result on the OLED. */
#include "app.h"
#include "i2c.h"
#include "model_data.h"
#include "oled.h"
#include "perf.h"
#include "ring.h"
#include "stm32f401_regs.h"
#include "uart.h"

#define APB2_HZ   84000000u
#define APB1_HZ   42000000u
#define CPU_MHZ   84u
#define TIMEOUT   100000u

static ring_t rx;
static oled_t oled;
static uint8_t oled_addr;
extern uint32_t _sstack;

void USART1_IRQHandler(void) {
    uint8_t b;
    if (uart_read_byte(USART1, &b) == ST_OK) (void)ring_push(&rx, b);
}

static status_t oled_tx(void *ctx, uint8_t control, const uint8_t *d, size_t n) {
    return i2c_write(I2C1, *(const uint8_t *)ctx, control, d, n, TIMEOUT);
}

/* Only differences are used: two calls less than 51 s apart measure correctly. */
static uint32_t now_us(void) {
    static uint32_t last, total;
    uint32_t now = *DWT_CYCCNT, us = 0;
    (void)perf_cycles_to_us(last, now, CPU_MHZ * 1000000u, &us);
    last = now;
    total += us;
    return total;
}

static void delay_ms(uint32_t ms) {
    uint32_t start = *DWT_CYCCNT;
    while (*DWT_CYCCNT - start < ms * CPU_MHZ * 1000u) { }
}

/* Most modules use 0x3C, some 0x3D. SH1106 screens: change the offset to 2. */
static void screen_start(void) {
    static const uint8_t addresses[] = {0x3C, 0x3D};
    delay_ms(100);
    for (unsigned i = 0; i < 2; i++) {
        oled_addr = addresses[i];
        (void)i2c_init(I2C1, APB1_HZ);
        if (oled_init(&oled, oled_tx, &oled_addr, 0) == ST_OK) break;
    }
    (void)oled_text(&oled, 0, 0, "Hiragana TinyML");
    (void)oled_text(&oled, 0, 24, "Draw on PC");
    (void)oled_flush(&oled);
}

static void send(const packet_t *p) {
    uint8_t frame[PROTO_MAX_FRAME];
    size_t n = 0;
    if (proto_encode(p, frame, sizeof frame, &n) == ST_OK)
        (void)uart_write(USART1, frame, n, TIMEOUT);
}

int main(void) {
    static app_t app;            /* static, not stack: it is several KB */
    static parser_t parser;
    static app_out_t out;
    packet_t in;

    /* paint the unused stack so GDB can read the high-water mark */
    uint32_t sp;
    __asm volatile("mov %0, sp" : "=r"(sp));
    (void)perf_stack_paint(&_sstack, (uint32_t *)(sp - 64u));

    (void)perf_dwt_init(DEMCR, DWT_CTRL, DWT_CYCCNT);
    (void)app_init(&app, &g_model);      /* bad model: SUBMIT replies with an error */
    (void)parser_init(&parser);
    (void)ring_init(&rx);

    (void)i2c_gpio_init(RCC, GPIOB);
    screen_start();

    (void)uart_gpio_init(RCC, GPIOA);
    (void)uart_init(USART1, APB2_HZ, 115200u);
    USART1->CR1 |= 1u << 5;                  /* RXNEIE */
    NVIC_ISER1 = 1u << 5;                    /* IRQ 37 */

    for (;;) {
        uint8_t byte;
        if (ring_pop(&rx, &byte) != ST_OK) continue;

        status_t s = parser_feed(&parser, byte, &in);
        if (s == ST_PENDING) continue;
        if (s != ST_OK) {
            packet_t err = {.type = PKT_ERROR, .seq = 0, .len = 1,
                            .payload = {s == ST_ERR_CRC ? PROTO_E_CRC : PROTO_E_OVERFLOW}};
            send(&err);
            continue;
        }
        if (app_handle(&app, &in, now_us, &out) != ST_OK) continue;
        send(&out.reply);
        if (out.has_scores) send(&out.scores);

        if (out.has_pred) {
            char line[16];
            if (decode_format(&out.pred, line, sizeof line) == ST_OK)
                (void)oled_show_result(&oled, out.pred.class_id, line, out.pred.confident);
        }
    }
}
