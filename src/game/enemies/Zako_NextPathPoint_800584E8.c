#include "ctx.h"
#include "zako.h"

void Zako_NextPathPoint_800584E8(Zako *z, s8 pingPong) {
    u32 flags;
    u8 idx;

    if (pingPong == 0) {
        if ((z->flags.w >> 6) & 1) {
            z->pathIdx = ((z->pathIdx + z->pathLen) - 1) % (s32) z->pathLen;
        } else {
            z->pathIdx = (z->pathIdx + 1) % (s32) z->pathLen;
        }

        return;
    }

    flags = z->flags.w;
    if ((flags >> 6) & 1) {
        idx = z->pathIdx;
        if (idx == 0) {
            z->flags.w = flags & ~0x40;
            z->pathIdx = 1;
            return;
        }

        z->pathIdx = idx - 1;
        return;
    }

    z->pathIdx++;
    if (z->pathIdx == z->pathLen) {
        z->flags.w |= 0x40;
        z->pathIdx = (u8) z->pathLen - 2;
    }
}
