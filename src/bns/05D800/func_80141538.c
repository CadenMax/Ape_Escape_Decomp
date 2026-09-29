#include "ctx.h"

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} EntityA;

typedef struct StructB {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    char pad10[0x16];
    s16 unk26;
    char pad28[0x10];
} StructB;

typedef struct StructC {
    s16 unk0;
    s16 unk2;
    char pad4[0x14];
} StructC;

typedef struct StructD {
    char pad0[0x12];
    s16 unk12;
    char pad14[0xC];
} StructD;

typedef struct Globals {
    char pad0[0x8214];
    StructB *unk8214;
    char pad8218[0x10];
    StructC *unk8228;
} Globals;

extern Globals D_800EC410;
extern StructD *D_800B4E24;
extern void Sound_PlaySE_800878D0(s32);

s32 func_80141538(EntityA *arg0) {
    StructB *sp;
    StructC *cp;
    s16 t;

    sp = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->state) {
    case 0:
        cp = &D_800EC410.unk8228[arg0->unk8];
        if (cp->unk2 == 2) {
            arg0->state = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6 += 0x20;
        if (sp->unk8 < arg0->unk6) {
            arg0->unk6 = sp->unk8;
            arg0->state = 2;
            Sound_PlaySE_800878D0(0x81);
        }
        t = sp->unk26 - arg0->unk6;
        sp->unk2 = t;
        if (sp->unkE >= 0) {
            D_800B4E24[sp->unkE].unk12 = t;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
