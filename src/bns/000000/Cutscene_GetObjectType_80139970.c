#include "ctx.h"

typedef struct Entry {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Entry;

extern Entry *D_8013C5D0_objectEntries;

u8 Cutscene_GetObjectType_80139970(s32 idx) {
    return D_8013C5D0_objectEntries[idx].unk3;
}
