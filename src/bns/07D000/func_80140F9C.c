#include "ctx.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg0;

typedef struct EntA {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} EntA;

typedef struct EntC {
    s8 pad0[0x16];
    s16 unk16;
    s8 pad18[0x8];
} EntC;

typedef struct Blob {
    s8 pad0[0x8214];
    EntA *unk8214;
} Blob;

extern Blob D_800EC410;
extern EntC *D_800B4E24;

extern void func_80141090(Arg0 *);
extern void func_80141134(EntA *);

s32 func_80140F9C(Arg0 *arg0) {
    EntA *ent;
    s32 i;
    s16 temp;

    ent = &D_800EC410.unk8214[arg0->unk4];
    ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
    temp = arg0->unkC;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    ent->unkE = temp;
    if (temp >= 0) {
        D_800B4E24[temp].unk16 = 0;
    }
    for (i = 0; i < arg0->unkA; i++) {
        func_80141090(arg0);
        if ((ent->unk18 & 0xF) != 1) {
            func_80141134(ent);
        }
    }
    return 0;
}
