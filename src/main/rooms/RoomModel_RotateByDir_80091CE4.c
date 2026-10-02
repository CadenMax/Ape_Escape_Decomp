#include "ctx.h"
#include "roommodel.h"

extern RoomModel *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *, s32);

s32 RoomModel_RotateByDir_80091CE4(s16 dir, s16 idx, s16 angle) {
    SVECTOR rot;
    s32 amount;

    if (idx < 0) {
        return 0;
    }
    if ((*D_800B4E24_roomModels[idx].model & 0xF) != 3) {
        return 0;
    }

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;

    switch (dir) {
    case 5:
    case 6:
        amount = angle;
        rot.vx = -amount;
        break;
    case 4:
    case 7:
        rot.vx = angle;
        break;
    case 1:
    case 2:
        amount = angle;
        rot.vz = -amount;
        break;
    case 0:
    case 3:
        rot.vz = angle;
        break;
    case 8:
        rot.vy = angle;
        break;
    }

    func_8002FCE0(&rot, D_800B4E24_roomModels[idx].rotOrMtx);
    return 0;
}
