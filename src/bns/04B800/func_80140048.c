#include "ctx.h"

typedef struct Ent56 {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 pad[0x14];
} Ent56;

typedef struct Ent24 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 pad[8];
} Ent24;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u16 unk14;
} Arg;

typedef struct Glob {
    u8 pad0[0x8214];
    Ent56 *unk8214;
    u8 pad1[0x10];
    Ent24 *unk8228;
} Glob;

extern Glob D_800EC410;
extern s16 D_80141B3C;

s32 func_80140048(Arg *arg0) {
    Ent56 *sp;
    Ent24 *sp2;
    s32 idx;

    sp = &D_800EC410.unk8214[arg0->unk4];
    sp->unkC = 0;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk12 = 0;
    D_80141B3C = -1;
    arg0->unk14 = sp->unk2;
    idx = arg0->unk8;
    if (idx >= 0) {
        sp2 = &D_800EC410.unk8228[idx];
        sp2->unk6 = arg0->unkA;
    }
    return 0;
}
