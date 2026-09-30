#include "ctx.h"

typedef struct Unk7890Entry {
    u16 id;
    u8  unk2[0x1E];
} Unk7890Entry;

typedef struct Unk7890 {
    s32 unk0;
    Unk7890Entry *entries;
    s32 unk8;
    s16 count;
    s16 unkE;
} Unk7890;

extern Unk7890 D_800E7890_zakoCtl;

s32 Zako_FindEntryByType_80052008(s32 arg0) {
    s32 i;
    Unk7890Entry *e;

    e = D_800E7890_zakoCtl.entries;
    for (i = 0; i < D_800E7890_zakoCtl.count; i++) {
        if (e[i].id == arg0) {
            return i;
        }
    }
    return -1;
}
