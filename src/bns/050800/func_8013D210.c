#include "ctx.h"

typedef struct ActorD210 {
    u8 pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
} ActorD210;

extern s32 Player_WithinXZ_80057114(s16, s16, s16);

s32 func_8013D210(ActorD210 *arg0) {
    return Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6);
}
