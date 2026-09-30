#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg0;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void func_80141090(Arg0 *);
extern void func_80141134(RoomObj *);

s32 func_80140F9C(Arg0 *arg0) {
    RoomObj *ent;
    s32 i;
    s16 temp;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    ent->flags = (ent->flags & 0xFFF0) | 1;
    temp = arg0->unkC;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    ent->model = temp;
    if (temp >= 0) {
        D_800B4E24[temp].areaMask = 0;
    }
    for (i = 0; i < arg0->unkA; i++) {
        func_80141090(arg0);
        if ((ent->flags & 0xF) != 1) {
            func_80141134(ent);
        }
    }
    return 0;
}
