#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013D000Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk8013D000Arg;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8013D000(Unk8013D000Arg *arg0) {
    RoomObj *temp;
    s16 idx;

    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->flags |= 0x8000;
    idx = arg0->unkC;
    if (idx >= 0) {
        D_800B4E24[idx].areaMask = 0;
    }
    return 0;
}
