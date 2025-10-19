/*
 * bm83_cmds.c
 *
 *  Created on: Oct 19, 2025
 *      Author: Wilmer
 */


// bm83_cmds.c (quick inline or separate file)
#include "bm83_proto.h"
#include "bm83_link.h"
#include <string.h>

static void send_simple(uint8_t op, const uint8_t* p, uint16_t n) {
    uint8_t f[64]; uint16_t fl=0;
    if (bm83_proto_build(op, p, n, f, &fl, sizeof f) == BM83_OK) bm83_link_tx(f, fl);
}

// ===== Known opcodes from your log =====
#define OP_ACK_EVENT   0x14      // payload: [event_code]
#define OP_MISC_39     0x39      // payload: [00]  (sent when opening connection)
#define OP_SET_44      0x44      // payload: [04]  (sets app mode: Tx mode in your log)
#define OP_INFO_32     0x32      // payload: [00]  (reads info; device name came as event 0x38)
#define OP_POWER_KEY   0x02      // payload: [00, code] where code=0x51 then 0x52 for power-on

// Public helpers you can call:
void bm83_open_connection(void)           { uint8_t p[]={0x00}; send_simple(OP_MISC_39, p, 1); }
void bm83_set_tx_mode(void)               { uint8_t p[]={0x04}; send_simple(OP_SET_44,  p, 1); }
void bm83_read_info(void)                 { uint8_t p[]={0x00}; send_simple(OP_INFO_32, p, 1); }
void bm83_power_on_sequence(void)         { uint8_t p1[]={0x00,0x51}; uint8_t p2[]={0x00,0x52};
                                            send_simple(OP_POWER_KEY,p1,2); HAL_Delay(20);
                                            send_simple(OP_POWER_KEY,p2,2); }

void bm83_ack(uint8_t event_code)         { uint8_t p[]={event_code}; send_simple(OP_ACK_EVENT,p,1); }

// Frame handler: auto-ACK any event with first payload byte != 0x00 (0x00 frames are “Command Complete”)
void on_bm83_frame(uint8_t opcode, const uint8_t* p, uint16_t n) {
    // Example logging (use your CDC/UART printf):
    // printf("<BM83> op=%02X, len=%u\r\n", opcode, n);

    if (opcode == 0x00) {
        // Command Complete: payload = [cmd_opcode, status]
        // e.g., 00 39 00
        return;
    }
    // Regular event: first byte is the event code we must ACK (from your log: 0x40, 0x5A, 0x38, 0x18, 0x01, 0x24, 0x2D, ...)
    if (n >= 1) bm83_ack(opcode);   // ACK event "<opcode>"
}
