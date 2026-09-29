#include "ctx.h"

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad1[0xC];
} Struct214;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad1[0x14];
} Struct228;

typedef struct {
    u8 pad0[0x8214];
    Struct214 *unk8214;
    u8 pad1[0x10];
    Struct228 *unk8228;
} StructEC410;

typedef struct {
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
} StructA;

extern StructEC410 D_800EC410;
extern void func_801426B0(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_80087C7C(s32, s32, s32, s32);

s32 func_8013E3A4(StructA *arg0) {
    Struct214 *p;
    Struct228 *q;
    s16 idx;

    if (arg0->unk2 != 1) {
        if (arg0->unk2 < 2) {
            if (arg0->unk2 == 0) {
                idx = arg0->unk8;
                q = D_800EC410.unk8228 + idx;
                if (q->unk2 != 0) {
                    arg0->unk2 = 1;
                    arg0->unk6 = 0;
                }
                func_801426B0(idx);
            }
        }
    } else {
        arg0->unk6++;
        if (arg0->unk6 >= 30) {
            arg0->unk2 = 2;
            Sound_StopSE_80088144(0xB4, arg0->unk12);
            p = D_800EC410.unk8214 + arg0->unk4;
            p->unk2A = arg0->unkA;
            p = &D_800EC410.unk8214[arg0->unk4 + 1];
            p->unk2A = arg0->unkA;
        } else {
            func_80087C7C(0xB4, arg0->unk12, 30 - arg0->unk6, 30);
            p = D_800EC410.unk8214 + arg0->unk4;
            p->unk2A = arg0->unk14 + (arg0->unkA - arg0->unk14) * arg0->unk6 / 30;
            p = &D_800EC410.unk8214[arg0->unk4 + 1];
            p->unk2A = arg0->unk16 + (arg0->unkA - arg0->unk16) * arg0->unk6 / 30;
        }
    }
    return 0;
}
