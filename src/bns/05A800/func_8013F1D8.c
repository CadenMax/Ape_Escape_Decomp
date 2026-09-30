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
    /* 0x0A */ s16 unkA;
} Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8013F1D8(Arg *arg0) {
    RoomObj *ent;
    s16 idx;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        arg0->unkA = 0;
    } else {
        arg0->unk2 = 1;
        idx = ent->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        ent->flags |= 0x8000;
    }
    arg0->unk6 = 0;
    return 0;
}
