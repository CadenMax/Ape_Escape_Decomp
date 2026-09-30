#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    s8 unk00[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entity;

typedef struct Arg {
    s8 unk00[4];
    s16 unk04;
    s16 unk06;
    s16 unk08;
} Arg;

extern Game D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32 arg0, Entity *arg1);

s32 func_801410F4(Arg *arg0) {
    Entity *e;

    e = D_800EC410.roomObjs + arg0->unk04;
    if (e->unk32 == arg0->unk08) {
        Sound_PlaySEAt_80087AF8(0xAE, e);
    }
    return 0;
}
