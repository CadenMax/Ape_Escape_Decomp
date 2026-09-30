#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80140864(Arg *arg0) {
    RoomObj *ent;
    s16 idx;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    idx = ent->model;
    if (idx >= 0) {
        *D_800B4E24[idx].model |= 0x2000;
    }
    ent->unk32 = ent->sizeX;
    ent->unk34 = ent->sizeY;
    ent->unk36 = ent->sizeZ;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 2;
        arg0->unk6 = 0x1000;
    }
    return 0;
}
