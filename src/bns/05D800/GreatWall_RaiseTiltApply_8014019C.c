#include "ctx.h"
#include "roommodel.h"

typedef struct Unk8014019C_Arg {
    u8 pad0[6];
    u16 unk6;
    u16 unk8;
    u8 padA[2];
    s16 unkC;
} Unk8014019C_Arg;

typedef struct Unk8014019C_Vec {
    s16 x;
    s16 y;
    s16 z;
} Unk8014019C_Vec;

extern RoomModel *D_800B4E24_roomModels;
extern void func_8002FCE0(Unk8014019C_Vec *, s32);

s32 GreatWall_RaiseTiltApply_8014019C(Unk8014019C_Arg *arg0) {
    Unk8014019C_Vec sp10;

    if ((*D_800B4E24_roomModels[arg0->unkC].model & 0xF) == 3) {
        sp10.y = 0;
        sp10.x = 0;
        sp10.z = arg0->unk6 * arg0->unk8;
        func_8002FCE0(&sp10, D_800B4E24_roomModels[arg0->unkC].mtx);
        return 0;
    }
    return 0;
}
