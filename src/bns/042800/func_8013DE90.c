#include "ctx.h"

typedef struct SubEntity {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 pad[15];
} SubEntity;

typedef struct Node {
    /* 0x00 */ s16 unk0[9];
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18[4];
} Node;

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
} Arg;

typedef struct Table {
    /* 0x000 */ u8 pad0[0x214];
    /* 0x214 */ SubEntity *entities;
} Table;

extern u8 D_800EC410[];
extern Node *D_800B4E24;

extern s32 func_8008FD10(s32, Arg *);

s32 func_8013DE90(Arg *arg0) {
    SubEntity *sp;
    Table *tbl;
    u32 base;
    s32 idx;
    s32 idx2;

    base = (u32)D_800EC410;
    tbl = (Table *)(base + 0x8000);
    sp = &tbl->entities[arg0->unk4];
    sp->unk18 = (sp->unk18 & 0xFFF0) | 1;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        sp->unk14 = 1;
        sp->unk12 = (sp->unk12 & 0xF0FF) | 0x500;
    } else {
        arg0->unk2 = 2;
        func_8008FD10(arg0->unkC, arg0);
        idx = sp->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        sp->unk12 = sp->unk12 & 0xF0FF;
        idx2 = sp->unkE;
        sp->unk2 = sp->unk2 + arg0->unk10;
        if (idx2 >= 0) {
            D_800B4E24[idx2].unk12 = D_800B4E24[idx2].unk12 + arg0->unk10;
        }
        arg0->unk6 = 0;
    }
    return 0;
}
