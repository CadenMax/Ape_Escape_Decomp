#include "ctx.h"

typedef struct StructA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} StructA;

typedef struct StructB {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[12];
    u16 unk28;
    s16 unk2A[7];
} StructB;

typedef struct StructC {
    s16 unk0[10];
    s16 unk14;
    s16 unk16[5];
} StructC;

typedef struct BigStruct {
    u8 pad[0x8214];
    StructB *unk8214;
} BigStruct;

extern BigStruct D_800EC410;
extern StructC *D_800B4E24;
extern void Sound_PlaySE_800878D0(s32);

s32 func_80140BF4(StructA *arg0) {
    StructB *sp;
    s16 temp;

    sp = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unk2 == 1) {
        arg0->unk6 += (sp->unkA * 2) / arg0->unkC;
        if ((s16) arg0->unk6 > sp->unkA * 2) {
            arg0->unk6 = sp->unkA * 2;
            arg0->unk2 = 2;
            Sound_PlaySE_800878D0(0x80);
        }
        temp = sp->unk28 + arg0->unk6;
        sp->unk4 = temp;
        if (sp->unkE >= 0) {
            D_800B4E24[sp->unkE].unk14 = temp;
        }
    }
    return 0;
}
