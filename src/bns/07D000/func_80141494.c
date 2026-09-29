#include "ctx.h"

typedef struct Actor {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A[0xC];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34[2];
} Actor;

typedef struct Bank {
    /* 0x000 */ u8 pad0[0x214];
    /* 0x214 */ Actor *actors;
} Bank;

typedef struct Ctrl {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Ctrl;

extern u8 D_800EC410[];
extern s16 D_800EC2F8;
extern void *D_80142320;

extern void func_80094C4C(s32, Actor *, s16 *);
extern void func_8014173C(s32, s32);
extern void *func_800879B8(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Actor *);
extern void Sound_StopSE_80088144(s32, void *);
extern void func_80087C0C(s32, void *, s32, Actor *);

s32 func_80141494(Ctrl *arg0) {
    s16 idx;
    Actor *act;
    u32 base;

    base = (u32)D_800EC410;
    idx = arg0->unk04;
    act = &((Bank *)(base + 0x8000))->actors[idx];

    switch (arg0->unk02) {
    case 0:
        if ((D_800EC2F8 == idx) && (arg0->unk06 == 0)) {
            act->unk18 = (act->unk18 & 0xFFF0) | 2;
            arg0->unk06 = 1;
            arg0->unk02 = 1;
            arg0->unk12 = act->unk00;
            arg0->unk14 = act->unk02;
            arg0->unk16 = act->unk04;
            if (arg0->unk0A >= 0) {
                func_8014173C(arg0->unk0A, 1);
            }
            D_80142320 = func_800879B8(0, 0xB3);
        } else if ((D_800EC2F8 < 0) && (arg0->unk06 != 0)) {
            arg0->unk06 = 0;
        }
        break;
    case 1:
        if (arg0->unk10 >= 0) {
            func_80094C4C(arg0->unk10, act, &arg0->unk12);
        }
        if (act->unk32 >= ((arg0->unk0C * 2) + 1)) {
            act->unk18 = (act->unk18 & 0xFFF0) | 1;
            arg0->unk02 = 2;
            if (arg0->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk08, act);
            }
            arg0->unk06 = (D_800EC2F8 == arg0->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320);
        } else {
            func_80087C0C(0xB3, D_80142320, 0x1000, act);
        }
        break;
    case 2:
        if ((D_800EC2F8 == idx) && (arg0->unk06 == 0)) {
            act->unk18 = (act->unk18 & 0xFFF0) | 2;
            arg0->unk02 = 3;
            arg0->unk06 = 1;
            arg0->unk12 = act->unk00;
            arg0->unk14 = act->unk02;
            arg0->unk16 = act->unk04;
            if (arg0->unk0A >= 0) {
                func_8014173C(arg0->unk0A, 3);
            }
            D_80142320 = func_800879B8(0, 0xB3);
        } else if ((D_800EC2F8 < 0) && (arg0->unk06 != 0)) {
            arg0->unk06 = 0;
        }
        break;
    case 3:
        if (arg0->unk10 >= 0) {
            func_80094C4C(arg0->unk10, act, &arg0->unk12);
        }
        if (act->unk32 == 1) {
            act->unk18 = (act->unk18 & 0xFFF0) | 1;
            arg0->unk02 = 0;
            if (arg0->unk08 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk08, act);
            }
            arg0->unk06 = (D_800EC2F8 == arg0->unk04);
            Sound_StopSE_80088144(0xB3, D_80142320);
        } else {
            func_80087C0C(0xB3, D_80142320, 0x1000, act);
        }
        break;
    }
    return 0;
}
