#include "ctx.h"

typedef struct Vec3s16 {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s16;

typedef struct Struct8008A9FC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Struct8008A9FC;

typedef struct Camera8008AB4C {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x28];
    s16 unk58;
} Camera8008AB4C;

extern Camera8008AB4C D_800EC2A0_player;
extern Camera8008AB4C D_800F5AE0_rcCar;

extern void func_800476B0(s16, s16, s16);
extern int abs(int);

s32 func_8008AB4C(Struct8008A9FC *arg0, Vec3s16 *arg1, s16 arg2) {
    s16 x;

    x = arg1->vx;
    if (abs(x) > 0x200) {
        return 0;
    }
    if (abs(arg1->vy) > 0x400) {
        return 0;
    }
    if (abs(arg1->vz) > 0x200) {
        return 0;
    }
    if (D_800EC2A0_player.unk58 == arg2) {
        D_800EC2A0_player.unk24 += x;
        D_800EC2A0_player.unk28 += arg1->vy;
        D_800EC2A0_player.unk2C += arg1->vz;
        func_800476B0(arg1->vx, arg1->vy, arg1->vz);
    }
    if (D_800F5AE0_rcCar.unk58 == arg2) {
        D_800F5AE0_rcCar.unk24 += arg1->vx;
        D_800F5AE0_rcCar.unk28 += arg1->vy;
        D_800F5AE0_rcCar.unk2C += arg1->vz;
    }
    return 0;
}
