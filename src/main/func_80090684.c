#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg;

extern Game D_800EC410;

extern void func_8008FD10(s16, Arg *);
extern void func_80090F34(s16, s16, s16, s32);

s32 func_80090684(Arg *arg0) {
    RoomObj *temp;
    s16 val;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        temp->flags |= 0x8000;
        val = arg0->unkE;
        func_80090F34(temp->model, val, val, arg0->unk10);
    } else {
        func_8008FD10(arg0->unkC, arg0);
        arg0->unk2 = 1;
        temp->flags |= 0x8000;
        val = arg0->unk10;
        func_80090F34(temp->model, val, arg0->unkE, val);
    }
    return 0;
}
