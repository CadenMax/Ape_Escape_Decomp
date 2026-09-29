#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Struct80010C3C;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xC6];
    s32 unk12C;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0_player;
extern void func_80010C3C(s16 arg0, s16 arg1, Struct80010C3C *arg2);
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void func_80030200(SVECTOR *arg0, SVECTOR *arg1);

s32 func_80032D58(s16 arg0, s16 arg1, s16 arg2) {
    Struct80010C3C sp10;
    SVECTOR sp38;
    s32 x;
    s32 z;
    s32 temp;

    if (arg1 == 0x3D) {
        arg2 = 0;
    }
    func_80010C3C(arg1, arg2, &sp10);
    x = sp10.unk0;
    z = sp10.unk8;
    D_800EC2A0_player.unk24 = x;
    D_800EC2A0_player.unk1C = x;
    D_800EC2A0_player.unk2C = z;
    D_800EC2A0_player.unk20 = z;
    temp = func_80043420(x, sp10.unk4, z);
    D_800EC2A0_player.unk28 = temp;
    D_800EC2A0_player.unk1E = temp;
    D_800EC2A0_player.unk12C = temp;
    sp38.vx = arg0 * sp10.unk18;
    sp38.vy = arg0 * sp10.unk1C;
    sp38.vz = arg0 * sp10.unk20;
    func_80030200(&sp38, &sp38);
    D_800EC2A0_player.unk60 = sp38.vx;
    D_800EC2A0_player.unk62 = sp38.vy;
    D_800EC2A0_player.unk64 = sp38.vz;
    return 0;
}
