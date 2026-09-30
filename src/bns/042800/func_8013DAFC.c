#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Obj;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void func_8013DC70(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 func_8013DAFC(Obj *arg0) {
    RoomObj *ent;
    s32 idx;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unkA == 1 && ent->contact >= 0) {
            ent->flags = (ent->flags & 0xFFF0) | 2;
            if (arg0->unk8 == 0) {
                idx = ent->model;
                if (idx >= 0) {
                    D_800B4E24[idx].areaMask = 0xFFFF;
                }
            }
            arg0->unk2 = 2;
            if (arg0->unkE >= 0) {
                func_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            arg0->unk2 = 2;
            if (arg0->unkE >= 0) {
                func_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 2:
        if (ent->unk32 >= arg0->unk10 * 2) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            if (arg0->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk12, ent);
            }
            arg0->unk2 = 3;
        }
        break;
    }
    return 0;
}
