/*
 * bm83_proto.h
 *
 *  Created on: Oct 19, 2025
 *      Author: Wilmer
 */

#ifndef INC_BM83_PROTO_H_
#define INC_BM83_PROTO_H_



#endif /* INC_BM83_PROTO_H_ */

// bm83_proto.h
#pragma once
#include <stdint.h>

typedef enum { BM83_OK=0, BM83_ERR_BAD_LEN, BM83_ERR_BAD_CKSUM } bm83_status_t;
typedef void (*bm83_frame_cb_t)(uint8_t opcode, const uint8_t* payload, uint16_t plen);

void bm83_proto_init(bm83_frame_cb_t cb);
bm83_status_t bm83_proto_build(uint8_t opcode, const uint8_t *payload, uint16_t plen,
                               uint8_t *out, uint16_t *out_len, uint16_t cap);
void bm83_proto_feed_byte(uint8_t b);
