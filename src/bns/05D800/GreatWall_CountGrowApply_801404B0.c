#include "ctx.h"
#include "roommodel.h"

typedef struct Elem {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[0x32 - 0x10];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Elem;

typedef struct Ctl2 {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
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

    temp = ctl->unk10;
    if (temp == 0) {
        val = (obj->unk32 * ctl->unk12) / 0x1000;
        obj->unk6 = val;
        scale.x = ctl->unk12;
        scale.z = 0x1000;
        scale.y = 0x1000;
    } else if (temp == 1) {
        scale.y = 0x1000;
        scale.x = 0x1000;
        scale.z = ctl->unk12;
        val = (obj->unk36 * ctl->unk12) / 0x1000;
        obj->unkA = val;
    } else {
        scale.z = 0x1000;
        scale.x = 0x1000;
        scale.y = ctl->unk12;
        val = (obj->unk34 * ctl->unk12) / 0x1000;
        obj->unk8 = val;
    }
    temp = obj->unkE;
    if (temp >= 0) {
        Matrix_FromScale_800147F0(&scale, D_800B4E24_roomModels[temp].mtx);
    }
    return 0;
}
