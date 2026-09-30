#include "ctx.h"
#include "zako.h"

void Zako_NextPathPoint_800584E8(Zako *arg0, s8 arg1) {
    u32 temp_v1;
    u8 temp_v0;

    if (arg1 == 0) {
        if ((arg0->flags.w >> 6) & 1) {
            arg0->pathIdx = ((arg0->pathIdx + arg0->pathLen) - 1) % (s32) arg0->pathLen;
        } else {
            arg0->pathIdx = (arg0->pathIdx + 1) % (s32) arg0->pathLen;
        }
        return;
    }
    temp_v1 = arg0->flags.w;
    if ((temp_v1 >> 6) & 1) {
        temp_v0 = arg0->pathIdx;
        if (temp_v0 == 0) {
            arg0->flags.w = temp_v1 & ~0x40;
            arg0->pathIdx = 1;
            return;
        }
        arg0->pathIdx = temp_v0 - 1;
        return;
    }
    arg0->pathIdx++;
    if (arg0->pathIdx == arg0->pathLen) {
        arg0->flags.w |= 0x40;
        arg0->pathIdx = (u8) arg0->pathLen - 2;
    }
}
