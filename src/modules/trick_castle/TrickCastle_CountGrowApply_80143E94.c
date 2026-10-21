#include "ctx.h"
#include "roommodel.h"

typedef struct Obj {
    s8 pad0[6];
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    s8 padC[2];
    s16 model;                          // 0x0E RoomObj.model
    s8 pad10[0x22];
    s16 baseSizeX;                      // 0x32 RoomObj.unk32: sizeX at scale 1 (Mechanism_CountGrowInit copies sizeX here)
    s16 baseSizeY;                      // 0x34 RoomObj.unk34: sizeY at scale 1
    s16 baseSizeZ;                      // 0x36 RoomObj.unk36: sizeZ at scale 1
} Obj;

typedef struct Cmd {
    s8 pad0[6];
    s16 scale;                          // current scale, 0x1000 = size 1
    s16 axis;                           // 0 x, 1 z, else y
} Cmd;

extern RoomModel *D_800B4E24_roomModels;
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 TrickCastle_CountGrowApply_80143E94(Obj *obj, Cmd *cmd) {
    SVECTOR scale;
    s32 size;
    s16 mode;
    s16 model;

    mode = cmd->axis;
    if (mode == 0) {
        size = (obj->baseSizeX * cmd->scale) / 4096;
        obj->sizeX = size;
        scale.vx = cmd->scale;
        scale.vy = scale.vz = 0x1000;
    } else if (mode == 1) {
        scale.vx = scale.vy = 0x1000;
        scale.vz = cmd->scale;
        size = (obj->baseSizeZ * cmd->scale) / 4096;
        obj->sizeZ = size;
    } else {
        scale.vx = scale.vz = 0x1000;
        scale.vy = cmd->scale;
        size = (obj->baseSizeY * cmd->scale) / 4096;
        obj->sizeY = size;
    }

    model = obj->model;
    if (model >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[model].rotOrMtx);
    }

    return 0;
}
