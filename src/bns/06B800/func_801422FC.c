#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
} Ctrl;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_801422FC(Ctrl *arg0) {
    RoomObj *sp;
    s16 idx;

    sp = &D_800EC410.roomObjs[arg0->unk04];
    sp->baseX = sp->x;
    sp->baseY = sp->y;
    sp->baseZ = sp->z;
    if (arg0->unk0A == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
        arg0->unk08 = 0;
        idx = sp->model;
        if (idx >= 0) {
            *D_800B4E24[idx].model |= 0x2000;
        }
        arg0->unk0E = sp->sizeX * 2;
        arg0->unk10 = sp->sizeZ + 0x200;
    } else {
        arg0->unk02 = 6;
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        sp->flags |= 0x8000;
    }
    return 0;
}
