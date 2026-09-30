#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s8 pad[0x14];
} Entry;

typedef struct Obj {
    s8 pad0[0xE];
    s16 count;
    s16 ids[1];
} Obj;

extern u8 *D_800F4638;

s32 Gimmick_AllListedOn_80140B7C(Obj *arg0) {
    s16 i;
    s16 n;
    Entry *e;

    n = arg0->count;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        e = (Entry *) (D_800F4638 + *(s16 *) (i * 2 + (s32) arg0 + 0x10) * sizeof(Entry));
        if (e->unk2 != 1) {
            return 0;
        }
    }
    return 1;
}
