#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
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
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 pad1A[15];
} RoomObj;

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} Actor;

extern Game D_800EC410;

s32 func_8014119C(Actor *arg0) {
    RoomObj *obj;

    obj = D_800EC410.roomObjs + arg0->unk4;
    arg0->unk6 = 0;
    obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    return 0;
}
