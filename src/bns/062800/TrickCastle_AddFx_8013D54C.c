#include "ctx.h"

typedef struct Blob8 {
    s8 b[8];
} Blob8;

typedef struct Entry {
    Blob8 unk00;
    Blob8 unk08;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Entry;

extern Entry *D_80144F34_fxSlots;
extern s32 TrickCastle_FindFreeFxSlot_8013D4F8(void);

s32 TrickCastle_AddFx_8013D54C(s32 arg0, s32 arg1, Blob8 *arg2, Blob8 *arg3, s32 arg4) {
    s32 idx;
    Entry *e;

    idx = TrickCastle_FindFreeFxSlot_8013D4F8();
    if (idx == -1) {
        return -1;
    }
    e = &D_80144F34_fxSlots[idx];
    e->unk10 = 8;
    e->unk00 = *arg2;
    e->unk08 = *arg3;
    e->unk11 = arg4;
    e->unk12 = arg1;
    e->unk13 = arg0;
    if (arg0 == 2) {
        e->unk10 = 0x10;
    }
    return idx;
}
