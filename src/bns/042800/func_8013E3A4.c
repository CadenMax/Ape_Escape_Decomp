#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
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
} Ent;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void func_8013E54C(RoomObj *);

s32 func_8013E3A4(Ent *arg0) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
    }
    if (arg0->unk14 == 1) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0xFFFF;
        }
        arg0->unk2 = 2;
        while (obj->unk32 < arg0->unkC * 2 + 1) {
            func_8013E54C(obj);
        }
    }
    return 0;
}
