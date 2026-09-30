#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ char padC[8];
    /* 0x14 */ s16 unk14;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8013E424(Arg *arg0) {
    RoomObj *p1;
    RoomObj *p2;
    s16 idx;

    p1 = &D_800EC410.roomObjs[arg0->unk4];
    p1->baseY = p1->sizeY;
    p2 = &D_800EC410.roomObjs[arg0->unkA];
    p2->baseY = p2->sizeY;
    idx = p1->model;
    if (idx >= 0) {
        *D_800B4E24[idx].model |= 0x2000;
    }
    if (arg0->unk14 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
        idx = p1->model;
        if (idx >= 0) {
            D_800B4E24[idx].unk18 = 0x2000;
        }
        p1->sizeY = 0;
        p1->flags |= 0x8000;
        p2->sizeY = 0;
        p2->flags |= 0x8000;
    }
    return 0;
}
