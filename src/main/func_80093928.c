#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} UnkStruct800EC2A0;

extern UnkStruct800EC2A0 D_800EC2A0_player;
extern s32 func_800909FC(SVECTOR *, s32, s32, s32);

s32 func_80093928(s16 arg0, SVECTOR *arg1, SVECTOR *arg2) {
    UnkStruct800EC2A0 *p = &D_800EC2A0_player;

    if (func_800909FC(arg1, p->unk24, p->unk28, p->unk2C) == 0) {
        return 0;
    }
    if (arg0 == 1) {
        arg2->vy = 0;
        arg2->vx = 0;
        arg2->vz = (arg1->vz < p->unk2C) ? -0x1000 : 0x1000;
    } else {
        arg2->vy = 0;
        arg2->vz = 0;
        arg2->vx = (arg1->vx < p->unk24) ? -0x1000 : 0x1000;
    }
    return 1;
}
