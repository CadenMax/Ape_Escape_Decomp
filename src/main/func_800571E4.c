#include "ctx.h"

typedef struct UnkStruct800571E4 {
    char unk0[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x30];
    s16 unk60;
    char unk62[0x2];
    s16 unk64;
    char unk66[0x2E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char unk9A[0x12];
    s16 unkAC;
    char unkAE[0x32];
    s32 unkE0;
} UnkStruct800571E4;

typedef struct UnkStructD_800EC2A0 {
    char unk0[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
} UnkStructD_800EC2A0;

extern UnkStructD_800EC2A0 D_800EC2A0_player;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 func_8002FB70(s16 arg0);
extern s32 func_8002FC40(s16 arg0);

void func_800571E4(UnkStruct800571E4 *arg0) {
    s16 angle;
    s32 temp;
    s32 speed;

    angle = (Math_AngleXZ_80046360(D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C) + 0x1000) % 0x1000;
    arg0->unkAC = angle;
    arg0->unk60 = func_8002FC40(angle);
    arg0->unk64 = func_8002FB70(arg0->unkAC);
    speed = 50;
    arg0->unk96 = -((func_8002FB70(0x238) * speed * 2) >> 12);
    temp = (func_8002FC40(0x238) * speed * 2) >> 12;
    arg0->unkE0 = (arg0->unkE0 & ~0x20) | 0x400;
    arg0->unk94 = (arg0->unk60 * temp) >> 12;
    arg0->unk98 = (arg0->unk64 * temp) >> 12;
}
