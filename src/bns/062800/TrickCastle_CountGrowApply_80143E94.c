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

s32 TrickCastle_CountGrowApply_80143E94(Obj *arg0, Cmd *arg1) {
    SVECTOR sp10;
    s32 temp;
    s16 mode;
    s16 idx;

    mode = arg1->unk8;
    if (mode == 0) {
        temp = (arg0->unk32 * arg1->unk6) / 4096;
        arg0->unk6 = temp;
        sp10.vx = arg1->unk6;
        sp10.vy = sp10.vz = 0x1000;
    } else if (mode == 1) {
        sp10.vx = sp10.vy = 0x1000;
        sp10.vz = arg1->unk6;
        temp = (arg0->unk36 * arg1->unk6) / 4096;
        arg0->unkA = temp;
    } else {
        sp10.vx = sp10.vz = 0x1000;
        sp10.vy = arg1->unk6;
        temp = (arg0->unk34 * arg1->unk6) / 4096;
        arg0->unk8 = temp;
    }
    idx = arg0->unkE;
    if (idx >= 0) {
        Matrix_FromScale_800147F0(&sp10, (MATRIX *)D_800B4E24_roomModels[idx].mtx);
    }
    return 0;
}
