#include "ctx.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
} Arg0;

typedef struct Entry {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[8];
    u16 unk18;
    s8 pad1A[0x1E];
} Entry;

typedef struct Obj {
    s8 pad0[0x16];
    u16 unk16;
    s8 pad18[8];
} Obj;

extern Obj *D_800B4E24;
extern void *D_800EC410[];

s32 func_80141090(Arg0 *arg0) {
    Entry *ent;
    s16 idx;
    u16 cnt;

    ent = (Entry *)D_800EC410[0x2085] + arg0->unk4;
    if (arg0->unk2 == 0) {
        cnt = arg0->unk6 + 1;
        arg0->unk6 = cnt;
        if (arg0->unk8 < (s16)cnt) {
            arg0->unk2 = 1;
            idx = ent->unkE;
            if (idx >= 0) {
                D_800B4E24[idx].unk16 = 0xFFFFU;
            }
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
        }
    }
    return 0;
}
