#include "bm83_link.h"
#include "stm32f4xx_hal.h"

#ifndef BM83_RX_BUF_SZ
#define BM83_RX_BUF_SZ 2048
#endif

static UART_HandleTypeDef *s_huart;
static uint8_t *s_dma_buf;          // set to your u2_rx
static uint16_t s_dma_sz;           // set to U2_RX_SZ
static uint16_t s_app_pos = 0;
static bm83_rx_byte_cb_t s_rx_cb = 0;

void bm83_link_init(UART_HandleTypeDef *huart) { s_huart = huart; }
void bm83_link_register_rx_cb(bm83_rx_byte_cb_t cb) { s_rx_cb = cb; }
void bm83_link_bind_dma(uint8_t *buf, uint16_t sz) { s_dma_buf = buf; s_dma_sz = sz; }

bool bm83_link_tx(const uint8_t *data, uint16_t len) {
    return HAL_UART_Transmit(s_huart, (uint8_t*)data, len, 100) == HAL_OK;
}

void bm83_link_kick_rx_idle_isr(UART_HandleTypeDef *huart) {
    if (huart != s_huart) return;
    __HAL_UART_CLEAR_IDLEFLAG(huart);
    uint16_t dma_pos = s_dma_sz - __HAL_DMA_GET_COUNTER(huart->hdmarx);
    while (s_app_pos != dma_pos) {
        uint8_t b = s_dma_buf[s_app_pos++];
        if (s_app_pos >= s_dma_sz) s_app_pos = 0;
        if (s_rx_cb) s_rx_cb(b);
    }
}
