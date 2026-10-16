#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s8 pad[0x14];
} Entry;

typedef struct Obj {
    s8 pad0[0xE];
    s16 count;
    s16 ids[1];
} Obj;

extern u8 *D_800F4638_gimmickEntries;

s32 Gimmick_AllListedOn_80140B7C(Obj *self) {
    s16 i;
    s16 n;
    Entry *e;

    n = self->count;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        e = (Entry *) (D_800F4638_gimmickEntries + *(s16 *) (i * 2 + (s32) self + 0x10) * sizeof(Entry));
        if (e->state != 1) {
            return 0;
        }
    }
    return 1;
}
