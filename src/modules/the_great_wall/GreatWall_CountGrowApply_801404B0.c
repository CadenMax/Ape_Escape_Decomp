#include "ctx.h"
#include "roommodel.h"

typedef struct Elem {
    u8 pad0[6];
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    u8 padC[2];
    s16 model;                          // 0x0E RoomObj.model
    u8 pad10[0x32 - 0x10];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Elem;

typedef struct Ctl2 {
    u8 pad0[0x10];
    s16 axis;                           // 0 = x, 1 = z, else y
    s16 scale;                          // scale value, x/0x1000
} Ctl2;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

extern RoomModel *D_800B4E24_roomModels;
extern void Matrix_FromScale_800147F0(Scale *, s32);

s32 GreatWall_CountGrowApply_801404B0(Elem *obj, Ctl2 *ctl) {
    Scale scale;
    s32 val;
    s16 temp;

    temp = ctl->axis;
    if (temp == 0) {
        val = (obj->unk32 * ctl->scale) / 0x1000;
        obj->sizeX = val;
        scale.x = ctl->scale;
        scale.z = 0x1000;
        scale.y = 0x1000;
    } else if (temp == 1) {
        scale.y = 0x1000;
        scale.x = 0x1000;
        scale.z = ctl->scale;
        val = (obj->unk36 * ctl->scale) / 0x1000;
        obj->sizeZ = val;
    } else {
        scale.z = 0x1000;
        scale.x = 0x1000;
        scale.y = ctl->scale;
        val = (obj->unk34 * ctl->scale) / 0x1000;
        obj->sizeY = val;
    }

    temp = obj->model;
    if (temp >= 0) {
        Matrix_FromScale_800147F0(&scale, D_800B4E24_roomModels[temp].rotOrMtx);
    }

    return 0;
}
