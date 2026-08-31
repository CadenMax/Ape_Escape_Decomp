#include "ctx.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Arg;

typedef struct {
    /* 0x00 */ s16 unk0[7];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10[4];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A[15];
} Ent;

typedef struct {
    /* 0x00 */ s16 unk0[11];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18[4];
} Node;

extern Ent *D_800EC410[];
extern Node *D_800B4E24;

s32 func_8013F1D8(Arg *arg0) {
    Ent *ent;
    s16 idx;

    ent = &D_800EC410[0x2085][arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        arg0->unkA = 0;
    } else {
        arg0->unk2 = 1;
        idx = ent->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        ent->unk18 |= 0x8000;
    }
    arg0->unk6 = 0;
    return 0;
}
