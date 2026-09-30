#include "ctx.h"

void Pad_FixRecv_800130D8(u8 *arg0) {
    s32 temp_v1;

    temp_v1 = arg0[0];
    if (temp_v1 == 0xFF) {
        arg0[2] = temp_v1;
        arg0[3] = temp_v1;
    }
    if ((arg0[1] & 0xF) < 3U) {
        arg0[4] = 0x80;
        arg0[5] = 0x80;
        arg0[6] = 0x80;
        arg0[7] = 0x80;
    }
}
