#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0xC];
    s16 unk14;
} Arg0;

extern Game D_800EC410;

s32 func_80140CF8(Arg0 *arg0) {
    RoomObj *e = &D_800EC410.roomObjs[arg0->unk4];

    e->flags = (e->flags & 0xFFF0) | 1;
    e->baseY = e->y;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk14 = 0;
    return 0;
}
