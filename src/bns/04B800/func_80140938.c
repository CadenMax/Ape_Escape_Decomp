#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct ArgThing {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} ArgThing;

extern Game D_800EC410;

extern void func_80094C4C(s32 arg0, RoomObj *arg1, s16 *arg2);

s32 func_80140938(ArgThing *arg0) {
    func_80094C4C(arg0->unk8, &D_800EC410.roomObjs[arg0->unk4], &arg0->unkE);
    return 0;
}
