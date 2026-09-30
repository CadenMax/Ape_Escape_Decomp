#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Actor;

extern Game D_800EC410;

s32 func_801406A0(Actor *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
    e->flags = (e->flags & 0xFFF0) | 2;
    arg0->unk2 = 1;
    arg0->unk6 = 0;
    arg0->unkE = e->x;
    arg0->unk10 = e->y;
    arg0->unk12 = e->z;
    return 0;
}
