#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Struct8008AC90;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x58 - 0x2E];
    s16 unk58;
} StructPlayer;

extern StructPlayer D_800EC2A0_player;
extern StructPlayer D_800F5AE0_rcCar;

extern void func_8008ADF4(Struct8008AC90 *, SVECTOR *, SVECTOR *, s16 *);
extern void func_800476B0(s16, s16, s16);

s32 func_8008AC90(Struct8008AC90 *arg0, SVECTOR *arg1, s16 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;

    if ((arg0->unk10 & 0xF000) != 0x3000) {
        return 0;
    }
    if (D_800EC2A0_player.unk58 == arg2) {
        sp10.vx = D_800EC2A0_player.unk24 - arg1->vx;
        sp10.vy = D_800EC2A0_player.unk28 - arg1->vy;
        sp10.vz = D_800EC2A0_player.unk2C - arg1->vz;
        sp20.vx = D_800EC2A0_player.unk24;
        sp20.vy = D_800EC2A0_player.unk28;
        sp20.vz = D_800EC2A0_player.unk2C;
        func_8008ADF4(arg0, arg1, &sp10, &D_800EC2A0_player.unk24);
        sp18.vx = D_800EC2A0_player.unk24 - sp20.vx;
        sp18.vy = D_800EC2A0_player.unk28 - sp20.vy;
        sp18.vz = D_800EC2A0_player.unk2C - sp20.vz;
        func_800476B0(sp18.vx, sp18.vy, sp18.vz);
    }
    if (D_800F5AE0_rcCar.unk58 != arg2) {
        return 0;
    }
    sp10.vx = D_800F5AE0_rcCar.unk24 - arg1->vx;
    sp10.vy = D_800F5AE0_rcCar.unk28 - arg1->vy;
    sp10.vz = D_800F5AE0_rcCar.unk2C - arg1->vz;
    func_8008ADF4(arg0, arg1, &sp10, &D_800F5AE0_rcCar.unk24);
    return 0;
}
