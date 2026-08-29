#include "ctx.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
} Arg;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10[17];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
} Ent;

typedef struct {
    /* 0x00 */ u32 *unk0;
    /* 0x04 */ s32 unk4[7];
} Node;

extern Ent *D_800EC410[];
extern Node *D_800B4E24;

s32 func_80140864(Arg *arg0) {
    Ent *ent;
    s16 idx;

    ent = &D_800EC410[0x2085][arg0->unk4];
    idx = ent->unkE;
    if (idx >= 0) {
        *D_800B4E24[idx].unk0 |= 0x2000;
    }
    ent->unk32 = ent->unk6;
    ent->unk34 = ent->unk8;
    ent->unk36 = ent->unkA;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 2;
        arg0->unk6 = 0x1000;
    }
    return 0;
}
