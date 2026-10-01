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

s32 TrickCastle_AddFx_8013D54C(s32 type, s32 zakoSlot, Blob8 *p0, Blob8 *p1, s32 prev) {
    s32 slot;
    Entry *fx;

    slot = TrickCastle_FindFreeFxSlot_8013D4F8();
    if (slot == -1) {
        return -1;
    }
    fx = &D_80144F34_fxSlots[slot];
    fx->unk10 = 8;
    fx->unk00 = *p0;
    fx->unk08 = *p1;
    fx->unk11 = prev;
    fx->unk12 = zakoSlot;
    fx->unk13 = type;
    if (type == 2) {
        fx->unk10 = 0x10;
    }
    return slot;
}
