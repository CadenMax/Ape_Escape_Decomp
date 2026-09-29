#include "ctx.h"

typedef struct Ent {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8 pad6[0x12];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x18];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ u8 pad34[4];
} Ent;

typedef struct Obj {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 state;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Obj;

typedef struct Glob {
    /* 0x0000 */ u8 pad0[0x8158];
    /* 0x8158 */ u16 unk8158;
    /* 0x815A */ u8 pad815A[0xBA];
    /* 0x8214 */ Ent *unk8214;
} Glob;

extern Glob D_800EC410;
extern s16 D_800EC2F8;

extern s32 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_80087C0C(s32, s32, s32, Ent *);

s32 func_8014164C(Obj *arg0) {
    Ent *ent;
    s16 idx;

    idx = arg0->index;
    ent = &D_800EC410.unk8214[idx];

    switch (arg0->state) {
    case 0:
        if ((D_800EC2F8 == idx) && (D_800EC410.unk8158 == 6) && (arg0->unk6 == 0)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            arg0->unk6 = 1;
            arg0->state = 1;
            arg0->unk12 = ent->unk0;
            arg0->unk14 = ent->unk2;
            arg0->unk16 = ent->unk4;
            arg0->unk8 = func_800879B8(1, 0xB5);
        } else if ((D_800EC2F8 < 0) && (arg0->unk6 != 0)) {
            arg0->unk6 = 0;
        }
        break;
    case 1:
        if (ent->unk32 >= ((arg0->unkC * 2) + 1)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->state = 2;
            Sound_StopSE_80088144(0xB5, arg0->unk8);
            arg0->unk6 = (D_800EC2F8 == arg0->index);
        } else {
            func_80087C0C(0xB5, arg0->unk8, 0x1000, ent);
        }
        break;
    case 2:
        if ((D_800EC2F8 == idx) && (D_800EC410.unk8158 == 6) && (arg0->unk6 == 0)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            arg0->state = 3;
            arg0->unk6 = 1;
            arg0->unk12 = ent->unk0;
            arg0->unk14 = ent->unk2;
            arg0->unk16 = ent->unk4;
            arg0->unk8 = func_800879B8(1, 0xB5);
        } else if ((D_800EC2F8 < 0) && (arg0->unk6 != 0)) {
            arg0->unk6 = 0;
        }
        break;
    case 3:
        if (ent->unk32 == 1) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->state = 0;
            Sound_StopSE_80088144(0xB5, arg0->unk8);
            arg0->unk6 = (D_800EC2F8 == arg0->index);
        } else {
            func_80087C0C(0xB5, arg0->unk8, 0x1000, ent);
        }
        break;
    }
    return 0;
}
