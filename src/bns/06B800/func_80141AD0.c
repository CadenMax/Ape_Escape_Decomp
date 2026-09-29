#include "ctx.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s8  pad4[0x12];
    s16 unk16;
} Sub;

typedef struct Big {
    s8 pad0[0x8100];
    s32 unk8100;
    s8 pad8104[0x54];
    u16 unk8158;
    s8 pad815A[0xCE];
    Sub *unk8228;
} Big;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Big D_800EC410;
extern void EventCam_Start_8004D3BC(s32);
extern void Sound_PlaySE_800878D0(s32);

s32 func_80141AD0(Arg *arg0) {
    s16 temp_a0;
    Sub *sp;

    temp_a0 = arg0->unk8;
    if (temp_a0 < 0) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        sp = (Sub *)((u8 *)D_800EC410.unk8228 + temp_a0 * sizeof(Sub));
        if ((sp->unk16 >= arg0->unkA) && (D_800EC410.unk8158 == 8)) {
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            sp = (Sub *)((u8 *)D_800EC410.unk8228 + arg0->unkE * sizeof(Sub));
            sp->unk2 = 5;
            EventCam_Start_8004D3BC(arg0->unkC - 1);
            D_800EC410.unk8100 = 7;
            arg0->unk2 = 2;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
