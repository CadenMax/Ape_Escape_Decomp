#include "ctx.h"
#include "roommodel.h"

typedef struct Item80091950 {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[0x22];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Item80091950;

typedef struct Ctl80091AF8 {
    u8 pad0[6];
    u16 unk6;
    s16 unk8;
} Ctl80091AF8;

extern RoomModel *D_800B4E24_roomModels;
extern void Matrix_FromScale_800147F0(void *arg0, void *arg1);

s32 GrowBox_Apply_80091BD0(Item80091950 *obj, Ctl80091AF8 *e) {
    SVECTOR scale;
    s16 type;
    s32 size;

    type = e->unk8;
    if (type == 0) {
        size = obj->unk32 * (s16) e->unk6 / 4096;
        obj->unk6 = size;
        scale.vx = e->unk6;
        scale.vz = 0x1000;
        scale.vy = 0x1000;
    } else if (type == 1) {
        scale.vy = 0x1000;
        scale.vx = 0x1000;
        scale.vz = e->unk6;
        size = obj->unk36 * (s16) e->unk6 / 4096;
        obj->unkA = size;
    } else {
        scale.vz = 0x1000;
        scale.vx = 0x1000;
        scale.vy = e->unk6;
        size = obj->unk34 * (s16) e->unk6 / 4096;
        obj->unk8 = size;
    }
    if (obj->unkE >= 0) {
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->unkE].mtx);
    }
    return 0;
}
