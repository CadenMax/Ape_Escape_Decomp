#include "ctx.h"

typedef struct {
    /* 0x00 */ u32 *unk0;
    /* 0x04 */ s32 unk4[6];
    /* 0x1C */ s32 unk1C;
} Node;

extern Node *D_800B4E24;

extern void func_8002FCE0(SVECTOR *, s32);

s32 func_80091CE4(s16 arg0, s16 arg1, s16 arg2) {
    SVECTOR rot;
    s32 amount;

    if (arg1 < 0) {
        return 0;
    }
    if ((*D_800B4E24[arg1].unk0 & 0xF) != 3) {
        return 0;
    }

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;

    switch (arg0) {
    case 5:
    case 6:
        amount = arg2;
        rot.vx = -amount;
        break;
    case 4:
    case 7:
        rot.vx = arg2;
        break;
    case 1:
    case 2:
        amount = arg2;
        rot.vz = -amount;
        break;
    case 0:
    case 3:
        rot.vz = arg2;
        break;
    case 8:
        rot.vy = arg2;
        break;
    }

    func_8002FCE0(&rot, D_800B4E24[arg1].unk1C);
    return 0;
}
