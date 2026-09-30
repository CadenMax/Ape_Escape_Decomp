#include "ctx.h"
#include "zako.h"

extern s16 Zako_MoveToPathPoint_80058420(Zako *, u8, s8, s16);
extern void Zako_NextPathPoint_800584E8(Zako *, s8);

s32 Zako_FollowPath_800585F0(Zako *z, s16 speed, s8 arg2, s8 use3D) {
    if (Zako_MoveToPathPoint_80058420(z, z->pathIdx, use3D, speed) != 0) {
        Zako_NextPathPoint_800584E8(z, arg2);
        return 1;
    }
    return 0;
}
