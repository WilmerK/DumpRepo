/*
 * bm83_link.h
 *
 *  Created on: Oct 19, 2025
 *      Author: Wilmer
 */

#ifndef INC_BM83_LINK_H_
#define INC_BM83_LINK_H_



#endif /* INC_BM83_LINK_H_ */

#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "main.h"

typedef void (*bm83_rx_byte_cb_t)(uint8_t b);

void bm83_link_init(UART_HandleTypeDef *huart);
void bm83_link_register_rx_cb(bm83_rx_byte_cb_t cb);
bool bm83_link_tx(const uint8_t *data, uint16_t len);
void bm83_link_kick_rx_idle_isr(UART_HandleTypeDef *huart);

void bm83_link_bind_dma(uint8_t *buf, uint16_t sz);
