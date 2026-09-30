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
    /* 0x0C */ s16 pad0C[5];
    /* 0x16 */ s16 unk16;
} Actor;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(Actor *, RoomObj *);

s32 Gimmick_CycleTiltInit_801406D4(Actor *arg0) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + arg0->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = arg0->unkA;
    obj->shape = TiltPanel_UpdateBox_80092404(arg0, obj);
    return 0;
}
