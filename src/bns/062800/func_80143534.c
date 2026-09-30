#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Anim;

extern Game D_800EC410;
s32 func_80143534(Anim *arg0) {
    RoomObj *ent;
    s32 t;
    s32 u;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        break;
    case 1:
        arg0->unk2 = 2;
        arg0->unk6 = 0;
        ent->unk1C = 2;
        ent->unk36 = 0;
        ent->kind |= 0x103;
        ent->flags = (ent->flags & 0xFFF0) | 2;
        t = ent->unkC * 2;
        ent->unkC = t / 360;
        break;
    case 2:
        arg0->unk6++;
        if (arg0->unkA < arg0->unk6) {
            arg0->unk2 = 3;
            arg0->unk6 = arg0->unkA;
        }
        ent->unk2C = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unk8))) / arg0->unkA;
        if (arg0->unk8 < 0) {
            u = ent->unk2C;
            ent->unk2C = -u;
        }
        break;
    }
    return 0;
}
