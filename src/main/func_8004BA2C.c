#include "ctx.h"

typedef struct Vec3sA {
    s16 x;
    s16 y;
    s16 z;
} Vec3sA;

typedef struct StructE6990 {
    s8 pad0[0x30];
    s16 unk30;
    s8 pad32[0x41 - 0x32];
    s8 unk41;
} StructE6990;

typedef struct StructEC410 {
    s8 pad0[0x812E];
    u16 unk812E;
    s8 pad8130[2];
    u16 unk8132;
} StructEC410;

extern void Effect_Spawn_80069918(s32 arg0, Vec3sA *arg1);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern s32 func_8004BB88(s32, s32, s32);

extern StructEC410 D_800EC410;
extern StructE6990 D_800E6990_cameraCtl;
extern u8 D_800AF211;
extern Vec3sA D_800B4E48;

void func_8004BA2C(s32 arg0) {
    switch (arg0) {
    case 1:
        break;
    case 2:
        Game_Transition_8005D130(0x13, D_800EC410.unk812E, D_800EC410.unk8132);
        func_8004BB88(1, 0, 0);
        D_800E6990_cameraCtl.unk41 = 1;
        D_800E6990_cameraCtl.unk30 = 0;
        break;
    case 3:
        Effect_Spawn_80069918(0x119, &D_800B4E48);
        Pad_Vibrate_8001418C(1, 0xB4, 9);
        break;
    case 4:
        D_800AF211 = 1;
        break;
    case 5:
        D_800AF211 = 0;
        break;
    }
}