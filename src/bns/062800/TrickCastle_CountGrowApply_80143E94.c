#include "ctx.h"
#include "roommodel.h"

typedef struct Obj {
    s8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s8 padC[2];
    s16 unkE;
    s8 pad10[0x22];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Obj;

typedef struct Cmd {
    s8 pad0[6];
    s16 unk6;
    s16 unk8;
} Cmd;

extern RoomModel *D_800B4E24_roomModels;
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 TrickCastle_CountGrowApply_80143E94(Obj *obj, Cmd *cmd) {
    SVECTOR scale;
    s32 size;
    s16 mode;
    s16 model;

    mode = cmd->unk8;
    if (mode == 0) {
        size = (obj->unk32 * cmd->unk6) / 4096;
        obj->unk6 = size;
        scale.vx = cmd->unk6;
        scale.vy = scale.vz = 0x1000;
    } else if (mode == 1) {
        scale.vx = scale.vy = 0x1000;
        scale.vz = cmd->unk6;
        size = (obj->unk36 * cmd->unk6) / 4096;
        obj->unkA = size;
    } else {
        scale.vx = scale.vz = 0x1000;
        scale.vy = cmd->unk6;
        size = (obj->unk34 * cmd->unk6) / 4096;
        obj->unk8 = size;
    }
    model = obj->unkE;
    if (model >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[model].mtx);
    }
    return 0;
}
