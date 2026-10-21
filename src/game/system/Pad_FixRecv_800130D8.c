#include "ctx.h"

void Pad_FixRecv_800130D8(u8 *buf) {
    s32 status;

    status = buf[0];
    if (status == 0xFF) {
        buf[2] = status;
        buf[3] = status;
    }

    if ((buf[1] & 0xF) < 3U) {
        buf[4] = 0x80;
        buf[5] = 0x80;
        buf[6] = 0x80;
        buf[7] = 0x80;
    }
}
