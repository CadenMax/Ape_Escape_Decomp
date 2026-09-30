#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80143BE4(Arg *arg0) {
    RoomObj *sp;
    int state;
    int idx;
    int idx2;

    sp = &D_800EC410.roomObjs[arg0->unk4];
    sp->baseX = sp->x;
    sp->baseY = sp->y;
    sp->baseZ = sp->z;
    state = arg0->unkA;
    if (state == 4) {
        arg0->unk2 = state;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        arg0->unk6 = sp->sizeY;
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24[idx].posY -= sp->sizeY;
        }
        idx2 = sp->model;
        sp->y -= sp->sizeY;
        if (idx2 >= 0) {
            D_800B4E24[idx2].areaMask = 0;
        }
    }
    return 0;
}
