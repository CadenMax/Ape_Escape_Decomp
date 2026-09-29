#include "ctx.h"

typedef struct Actor {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Actor;

extern s32 D_800EC2C8;
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 func_8013D8C0(Actor *arg0) {
    s16 count;
    s32 limit;
    s32 ret;

    count = func_80056C78(arg0, 0, 0, 0);
    limit = D_800EC2C8;
    ret = 0;
    if (count >= limit) {
        if (arg0->unk28 < limit) {
            ret = Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x600) != 0;
        }
    }
    return ret;
}
