#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Arg;

extern Game D_800EC410_game;

s32 Gimmick_StartOnStepInit_80143B14(Arg *arg0) {
    RoomObj *e;
    s32 t;

    e = D_800EC410_game.roomObjs + arg0->unk4;
    t = arg0->unk14;
    if (t == 1) {
        e->flags = (e->flags & 0xFFF0) | 2;
        arg0->unk2 = t;
    } else {
        e->flags = (e->flags & 0xFFF0) | 1;
        arg0->unk2 = 0;
    }
    return 0;
}
