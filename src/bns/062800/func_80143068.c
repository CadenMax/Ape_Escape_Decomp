#include "ctx.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Anim;

typedef struct EntryA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 pad6[0x22];
    s16 unk28;
    s8 pad2A[0xE];
} EntryA;

typedef struct EntryB {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} EntryB;

typedef struct Glob {
    s8 pad0[0x8214];
    EntryA *unk8214;
    s8 pad8218[0x10];
    EntryB *unk8228;
} Glob;

extern Glob D_800EC410;
extern s16 D_800AFB00;

s32 func_80143068(Anim *arg0) {
    EntryA *ent;
    EntryB *sub;
    s32 max;
    s16 t;
    s32 v;
    s32 st;

    ent = &D_800EC410.unk8214[arg0->unk4];
    st = arg0->unk2;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                sub = &D_800EC410.unk8228[arg0->unk8];
                v = sub->unk2;
                if (v == 1) {
                    arg0->unk2 = v;
                    arg0->unk6 = 0;
                    D_800AFB00 = v;
                }
            }
        }
    } else {
        max = arg0->unkA;
        arg0->unk6 = arg0->unk6 + 1;
        t = arg0->unk6;
        if (max < t) {
            arg0->unk2 = 2;
            arg0->unk6 = 0;
            ent->unk4 = ent->unk28 + arg0->unkC;
        } else {
            ent->unk4 = ent->unk28 + (t * arg0->unkC) / max;
        }
    }
    return 0;
}
