#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    char unk0[0x2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    char unk8[0xC];
    s16 unk14;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80142154(Arg *arg0) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410.roomObjs[arg0->unk4];
    e->unk34 = e->sizeY;
    arg0->unk6 = 0;
    if (arg0->unk14 != 0) {
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        e->flags |= 0x8000;
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
