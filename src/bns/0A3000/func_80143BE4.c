#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[10];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A[7];
} Obj38;

typedef struct {
    s16 unk0[9];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18[4];
} Obj20;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

extern u32 D_800EC410[];
extern Obj20 *D_800B4E24;

s32 func_80143BE4(Arg *arg0) {
    Obj38 *sp;
    int state;
    int idx;
    int idx2;

    sp = &((Obj38 *)D_800EC410[0x8214 / 4])[arg0->unk4];
    sp->unk24 = sp->unk0;
    sp->unk26 = sp->unk2;
    sp->unk28 = sp->unk4;
    state = arg0->unkA;
    if (state == 4) {
        arg0->unk2 = state;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        arg0->unk6 = sp->unk8;
        idx = sp->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk12 -= sp->unk8;
        }
        idx2 = sp->unkE;
        sp->unk2 -= sp->unk8;
        if (idx2 >= 0) {
            D_800B4E24[idx2].unk16 = 0;
        }
    }
    return 0;
}
