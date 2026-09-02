#include "ctx.h"

typedef struct Node {
/* 0x00 */ s16 unk0;
/* 0x02 */ s16 unk2;
/* 0x04 */ s16 unk4;
/* 0x06 */ s16 unk6;
/* 0x08 */ s16 unk8;
/* 0x0A */ s16 unkA;
/* 0x0C */ s16 unkC;
/* 0x0E */ s16 unkE;
/* 0x10 */ s16 unk10;
/* 0x12 */ s16 unk12;
/* 0x14 */ s16 unk14;
/* 0x16 */ s16 unk16;
} Node;

typedef struct Obj {
/* 0x00 */ u16 unk0;
/* 0x02 */ u16 unk2;
/* 0x04 */ u16 unk4;
/* 0x06 */ s16 unk6;
/* 0x08 */ s16 unk8;
/* 0x0A */ s16 unkA;
/* 0x0C */ s16 unkC;
/* 0x0E */ s16 unkE;
/* 0x10 */ s16 unk10;
/* 0x12 */ s16 unk12;
/* 0x14 */ s16 unk14;
/* 0x16 */ s16 unk16;
/* 0x18 */ u16 unk18;
/* 0x1A */ s16 pad1A[15];
} Obj;

typedef struct Ent {
/* 0x00 */ s16 pad0[11];
/* 0x16 */ u16 unk16;
/* 0x18 */ s16 pad18[4];
} Ent;

typedef struct Glob {
/* 0x000 */ u8 pad0[0x214];
/* 0x214 */ Obj *unk214;
/* 0x218 */ u8 pad218[0x228 - 0x218];
/* 0x228 */ Node *unk228;
} Glob;

typedef struct BigGlob {
/* 0x0000 */ u8 pad0[0x8000];
/* 0x8000 */ Glob g;
} BigGlob;

extern BigGlob D_800EC410;
extern Glob D_800F4410;
extern Ent *D_800B4E24;

s32 func_8014134C(Node *arg0) {
    Obj *obj;
    Node *n;
    s32 idx;
    s16 e;

    obj = &D_800EC410.g.unk214[arg0->unk4];
    obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        e = obj->unkE;
        if (e >= 0) {
            D_800B4E24[e].unk16 = 0;
        }
    }
    if (arg0->unk14 == 1) {
        e = obj->unkE;
        if (e >= 0) {
            D_800B4E24[e].unk16 = 0xFFFF;
        }
        obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
        idx = arg0->unkA;
        arg0->unkE = obj->unk0;
        arg0->unk10 = obj->unk2;
        arg0->unk12 = obj->unk4;
        while (idx >= 0) {
            n = &D_800F4410.unk228[idx];
            obj = &D_800F4410.unk214[n->unk4];
            e = obj->unkE;
            if (e >= 0) {
                D_800B4E24[e].unk16 = 0xFFFF;
            }
            idx = n->unkA;
        }
    }
    return 0;
}
