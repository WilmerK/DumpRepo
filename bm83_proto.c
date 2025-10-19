/*
 * bm83_proto.c
 *
 *  Created on: Oct 19, 2025
 *      Author: Wilmer
 */


// bm83_proto.c
#include "bm83_proto.h"
#include <string.h>

#define SOP0 0xAA
#define SOP1 0x00

typedef enum { ST_S0, ST_S1, ST_L0, ST_L1, ST_BODY, ST_CKS } st_t;
static st_t st;
static uint16_t need, got;
static uint8_t body[256];
static uint8_t cksum_in;
static bm83_frame_cb_t s_cb;

static uint8_t cks_calc(uint8_t lenL, uint8_t lenH, const uint8_t* body, uint16_t n) {
    uint32_t s = lenL + lenH;
    for (uint16_t i=0;i<n;i++) s += body[i];
    return (uint8_t)(- (s & 0xFF));
}

void bm83_proto_init(bm83_frame_cb_t cb) {
    s_cb = cb; st = ST_S0; need = got = 0;
}

bm83_status_t bm83_proto_build(uint8_t opcode, const uint8_t *payload, uint16_t plen,
                               uint8_t *out, uint16_t *out_len, uint16_t cap) {
    uint16_t len = 1 + plen;                           // BODY size
    uint16_t total = 2 + 2 + len + 1;                  // SOP(2)+LEN(2)+BODY+CKS
    if (total > cap) return BM83_ERR_BAD_LEN;
    out[0]=SOP0; out[1]=SOP1;
    out[2]=(uint8_t)(len & 0xFF);
    out[3]=(uint8_t)(len >> 8);
    out[4]=opcode;
    if (plen) memcpy(&out[5], payload, plen);
    out[5+plen] = cks_calc(out[2], out[3], &out[4], 1+plen);
    *out_len = total;
    return BM83_OK;
}

void bm83_proto_feed_byte(uint8_t b) {
    switch (st) {
    case ST_S0: st = (b==SOP0)? ST_S1 : ST_S0; break;
    case ST_S1: st = (b==SOP1)? ST_L0 : ST_S0; break;
    case ST_L0: need = b; st = ST_L1; break;
    case ST_L1: need |= ((uint16_t)b)<<8; got = 0; st = ST_BODY; break;
    case ST_BODY:
        if (got < sizeof(body)) body[got++] = b;
        if (got >= need) st = ST_CKS;
        break;
    case ST_CKS: {
        cksum_in = b;
        uint8_t exp = cks_calc((uint8_t)(need & 0xFF), (uint8_t)(need>>8), body, need);
        if (exp == cksum_in && need >= 1 && s_cb) {
            uint8_t opcode = body[0];
            const uint8_t* pl = (need > 1)? &body[1] : NULL;
            uint16_t plen = (need > 1)? (need-1) : 0;
            s_cb(opcode, pl, plen);
        }
        st = ST_S0;
        break; }
    }
}
