#include "ctx.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Anim;

typedef struct EntryA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 pad6[6];
    s16 unkC;
    s8 padE[4];
    u16 unk12;
    s8 pad14[4];
    u16 unk18;
    s8 pad1A[2];
    s16 unk1C;
    s8 pad1E[0xE];
    s16 unk2C;
    s16 unk2E;
    s8 pad30[6];
    s16 unk36;
} EntryA;

typedef struct EntryB {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} EntryB;

typedef struct Glob {
    s8 pad0[0x8214];
    EntryA *unk8214;
    s8 pad8218[0x8228 - 0x8218];
    EntryB *unk8228;
} Glob;

extern Glob D_800EC410;
s32 func_80142DB0(Anim *arg0) {
    EntryA *ent;
    EntryB *sub;
    s32 t;
    s32 u;

    ent = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        sub = &D_800EC410.unk8228[arg0->unk8];
        if (sub->unk2 == 2) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            if (arg0->unkA == 2) {
                ent->unk1C = 2;
                ent->unk36 = 0;
                ent->unk12 |= 0x103;
                ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
                t = ent->unkC * 2;
                ent->unkC = t / 360;
            }
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unkE < arg0->unk6) {
            arg0->unk2 = 2;
            arg0->unk6 = arg0->unkE;
        }
        if (arg0->unkA == 1) {
            ent->unk2E = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unkC))) / arg0->unkE;
            if (arg0->unkC < 0) {
                u = ent->unk2E;
                ent->unk2E = -u;
            }
        } else if (arg0->unkA == 2) {
            ent->unk2C = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unkC))) / arg0->unkE;
            if (arg0->unkC < 0) {
                u = ent->unk2C;
                ent->unk2C = -u;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
