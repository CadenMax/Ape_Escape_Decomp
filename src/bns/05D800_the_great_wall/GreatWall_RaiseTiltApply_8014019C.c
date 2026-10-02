#include "ctx.h"
#include "roommodel.h"

typedef struct Unk8014019C_Arg {
    u8 pad0[6];
    u16 angle;                          // tilt, 0 .. 0x4AA
    u16 angleScale;                     // multiplier: rot.z = angle * angleScale
    u8 padA[2];
    s16 model;                          // room model it rotates
} Unk8014019C_Arg;

typedef struct Unk8014019C_Vec {
    s16 x;
    s16 y;
    s16 z;
} Unk8014019C_Vec;

extern RoomModel *D_800B4E24_roomModels;
extern void func_8002FCE0(Unk8014019C_Vec *, s32);

s32 GreatWall_RaiseTiltApply_8014019C(Unk8014019C_Arg *self) {
    Unk8014019C_Vec rot;

    if ((*D_800B4E24_roomModels[self->model].model & 0xF) == 3) {
        rot.y = 0;
        rot.x = 0;
        rot.z = self->angle * self->angleScale;
        func_8002FCE0(&rot, D_800B4E24_roomModels[self->model].rotOrMtx);
        return 0;
    }
    return 0;
}
