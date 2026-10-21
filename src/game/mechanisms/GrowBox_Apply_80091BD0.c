#include "ctx.h"
#include "roommodel.h"

typedef struct Item80091950 {
    u8 pad0[6];
    s16 sizeX;                          // RoomObj.sizeX
    s16 sizeY;                          // RoomObj.sizeY
    s16 sizeZ;                          // RoomObj.sizeZ
    u8 padC[2];
    s16 model;                          // RoomObj.model
    u8 pad10[0x22];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Item80091950;

typedef struct Ctl80091AF8 {
    u8 pad0[6];
    u16 scale;                          // current scale, 0 .. 0x1000
    s16 axis;                           // 0 = x, 1 = z, else y
} Ctl80091AF8;

extern RoomModel *D_800B4E24_roomModels;
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);

s32 GrowBox_Apply_80091BD0(Item80091950 *obj, Ctl80091AF8 *e) {
    SVECTOR scale;
    s16 type;
    s32 size;

    // obj->unk32/34/36 are the sizeX/sizeY/sizeZ backup from GrowBox_Init_80091950
    type = e->axis;
    if (type == 0) {
        size = obj->unk32 * (s16) e->scale / 4096;
        obj->sizeX = size;
        scale.vx = e->scale;
        scale.vz = 0x1000;
        scale.vy = 0x1000;
    } else if (type == 1) {
        scale.vy = 0x1000;
        scale.vx = 0x1000;
        scale.vz = e->scale;
        size = obj->unk36 * (s16) e->scale / 4096;
        obj->sizeZ = size;
    } else {
        scale.vz = 0x1000;
        scale.vx = 0x1000;
        scale.vy = e->scale;
        size = obj->unk34 * (s16) e->scale / 4096;
        obj->sizeY = size;
    }

    if (obj->model >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    }

    return 0;
}
