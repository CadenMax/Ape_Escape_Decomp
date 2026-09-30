#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Sub;

extern RoomModel *D_800B4E24;
extern Game D_800EC410;

s32 func_80141240(Sub *arg0) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410.roomObjs[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
    } else {
        arg0->unk2 = 1;
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        e->flags |= 0x8000;
    }
    return 0;
}
