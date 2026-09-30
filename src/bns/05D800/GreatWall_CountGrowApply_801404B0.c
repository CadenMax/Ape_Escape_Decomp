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

s32 GreatWall_CountGrowApply_801404B0(Elem *arg0, Ctl2 *arg1) {
    Scale sp10;
    s32 val;
    s16 temp;

    temp = arg1->unk10;
    if (temp == 0) {
        val = (arg0->unk32 * arg1->unk12) / 0x1000;
        arg0->unk6 = val;
        sp10.x = arg1->unk12;
        sp10.z = 0x1000;
        sp10.y = 0x1000;
    } else if (temp == 1) {
        sp10.y = 0x1000;
        sp10.x = 0x1000;
        sp10.z = arg1->unk12;
        val = (arg0->unk36 * arg1->unk12) / 0x1000;
        arg0->unkA = val;
    } else {
        sp10.z = 0x1000;
        sp10.x = 0x1000;
        sp10.y = arg1->unk12;
        val = (arg0->unk34 * arg1->unk12) / 0x1000;
        arg0->unk8 = val;
    }
    temp = arg0->unkE;
    if (temp >= 0) {
        Matrix_FromScale_800147F0(&sp10, D_800B4E24_roomModels[temp].mtx);
    }
    return 0;
}
