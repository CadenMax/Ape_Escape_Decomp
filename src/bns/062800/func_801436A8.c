#include "ctx.h"

typedef struct Entry801436A8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry801436A8;

typedef struct Obj801436A8 {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} Obj801436A8;

typedef struct Node801436A8 {
    s8 pad0[0x16];
    s16 unk16;
    s8 pad18[0x8];
} Node801436A8;

typedef struct Arg801436A8 {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
} Arg801436A8;

typedef struct Glob801436A8 {
    s8 pad0[0x8128];
    u16 unk8128;
    s8 pad812A[0x8214 - 0x812A];
    Obj801436A8 *unk8214;
    s8 pad8218[0x10];
    Entry801436A8 *unk8228;
} Glob801436A8;

extern Glob801436A8 D_800EC410;
extern Node801436A8 *D_800B4E24;

s32 func_801436A8(Arg801436A8 *arg0) {
    Entry801436A8 *ent;
    Obj801436A8 *obj;
    s32 idx;
    s32 idx2;
    s32 st;
    u16 raw;

    if (D_800EC410.unk8128 == 0x13) {
        ent = &D_800EC410.unk8228[arg0->unkC];
        if (ent->unk2 == 4) {
            ent->unk2 = 5;
        }
        obj = &D_800EC410.unk8214[ent->unk4];
        idx = obj->unkE;
        obj->unk18 |= 0x8000;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        arg0->unk2 = 5;
        return 0;
    }
    raw = arg0->unk8;
    arg0->unk6 = 0;
    arg0->unk2 = raw;
    st = (s16) raw;
    if (st == 5) {
        ent = &D_800EC410.unk8228[arg0->unkC];
        if (ent->unk2 == 4) {
            ent->unk2 = st;
        }
        obj = &D_800EC410.unk8214[ent->unk4];
        idx2 = obj->unkE;
        obj->unk18 |= 0x8000;
        if (idx2 >= 0) {
            D_800B4E24[idx2].unk16 = 0;
        }
    }
    return 0;
}
