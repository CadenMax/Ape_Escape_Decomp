#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} EntA;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 Gimmick_PathChainInit_8013DA34(EntA *arg0) {
    RoomObj *sp;
    s16 t;

    sp = D_800EC410.roomObjs + arg0->unk4;
    sp->flags = (sp->flags & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        t = sp->model;
        if (t >= 0) {
            D_800B4E24[t].areaMask = 0;
        }
    }
    if (arg0->unk14 == 1) {
        t = sp->model;
        if (t >= 0) {
            D_800B4E24[t].areaMask = 0xFFFF;
        }
        sp->flags = (sp->flags & 0xFFF0) | 2;
    }
    return 0;
}
