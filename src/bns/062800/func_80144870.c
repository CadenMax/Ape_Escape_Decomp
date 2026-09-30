#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    char pad0[4];
    s16 unk4;
    char pad6[2];
    s16 unk8;
} Arg;

extern Game D_800EC410;

extern s32 func_80087C0C(s32, s32, s32, RoomObj *);

s32 func_80144870(Arg *arg0) {
    func_80087C0C(0xB1, arg0->unk8, 0x1000, &D_800EC410.roomObjs[arg0->unk4]);
    return 0;
}
