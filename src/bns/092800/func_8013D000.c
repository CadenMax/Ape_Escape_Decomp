#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct RoomObj {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} RoomObj;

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
    temp->unk18 |= 0x8000;
    idx = arg0->unkC;
    if (idx >= 0) {
        D_800B4E24[idx].areaMask = 0;
    }
    return 0;
}
