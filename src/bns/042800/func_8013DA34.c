#include "ctx.h"

typedef struct EntA {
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
} EntA;

typedef struct EntB {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} EntB;

typedef struct EntC {
    s8 pad0[0x16];
    u16 unk16;
    s8 pad18[0x8];
} EntC;

typedef struct Globals {
    s8 pad0[0x8214];
    struct EntB *ptr;
} Globals;

extern Globals D_800EC410;
extern EntC *D_800B4E24;

s32 func_8013DA34(EntA *arg0) {
    EntB *sp;
    s16 t;

    sp = D_800EC410.ptr + arg0->unk4;
    sp->unk18 = (sp->unk18 & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        t = sp->unkE;
        if (t >= 0) {
            D_800B4E24[t].unk16 = 0;
        }
    }
    if (arg0->unk14 == 1) {
        t = sp->unkE;
        if (t >= 0) {
            D_800B4E24[t].unk16 = 0xFFFF;
        }
        sp->unk18 = (sp->unk18 & 0xFFF0) | 2;
    }
    return 0;
}
