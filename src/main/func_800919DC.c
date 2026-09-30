#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Struct80091AF8 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Struct80091AF8;

extern Game D_800EC410;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void func_80091BD0(RoomObj *, Struct80091AF8 *);

s32 func_800919DC(Struct80091AF8 *arg0) {
    RoomObj *item;
    s16 state;

    item = &D_800EC410.roomObjs[arg0->unk4];
    state = arg0->unk2;
    switch (state) {
    case 0:
        break;
    case 1:
        if (arg0->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0x9B, item);
        }
        arg0->unk6 += arg0->unkA;
        if (arg0->unk6 > 0x1000) {
            arg0->unk6 = 0x1000;
            arg0->unk2 = 2;
            Sound_PlaySEAt_80087AF8(0x9B, item);
        }
        break;
    case 2:
        arg0->unk6 -= arg0->unkE;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            arg0->unk2 = 0;
        }
        break;
    }
    if (arg0->unk2 != 0) {
        func_80091BD0(item, arg0);
    }
    return 0;
}
