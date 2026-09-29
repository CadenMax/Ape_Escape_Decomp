#include "ctx.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 unk2;
} Arg;

typedef struct Big {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[0x4];
    u16 unk812E;
    u8 pad8130[0x2];
    u16 unk8132;
} Big;

extern Big D_800EC410;
extern s32 D_800EC2CC;
extern u16 D_800E6A7E;

extern void func_800870A8(s32);
extern void func_80087534(void);
extern s32 func_8009B880(void);
extern void func_8009B890(s32);
extern void func_80140760(void);
extern void Game_Transition_8005D130(s32, s32, s32);

s32 func_8013D014(Arg *arg0) {
    if (D_800EC410.unk8128 == 0x13) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        if (D_800EC2CC >= -0x7FF) {
            func_8009B890(0);
            arg0->unk2 = 1;
            func_800870A8(2);
        }
        break;
    case 1:
        if (func_8009B880() == 0) {
            arg0->unk2 = 3;
            func_80140760();
            func_80087534();
        }
        break;
    case 2:
        if (D_800EC2CC >= -0x7FF) {
            arg0->unk2 = 3;
            func_80140760();
        }
        break;
    case 3:
        if (D_800E6A7E == 1) {
            func_8009B890(1);
            arg0->unk2 = 4;
            func_800870A8(2);
        }
        break;
    case 4:
        if (func_8009B880() == 0) {
            arg0->unk2 = 5;
            func_80087534();
            Game_Transition_8005D130(0x12, D_800EC410.unk812E, D_800EC410.unk8132);
        }
        break;
    case 5:
        break;
    }
    return 0;
}
