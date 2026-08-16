#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} StructEntry;

typedef struct {
    s8 pad[0x8214];
    StructEntry *unk8214;
} StructEC410;

extern StructEC410 D_800EC410;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructArg0;

s32 func_80090A88(StructArg0 *arg0) {
    s32 idx;
    StructEntry *table;
    StructEntry *entry;

    idx = arg0->unk4;
    table = D_800EC410.unk8214;
    arg0->unk12 = -1;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    arg0->unk2 = 0;
    entry = (StructEntry *)((u8 *)table + idx * 0x38);
    arg0->unk6 = (s16) (entry->unk8 * 2);
    return 0;
}
