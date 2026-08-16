#include "ctx.h"

typedef struct {
    s8 pad[0x18];
    u16 unk18;
    s8 pad2[0x1E];
} Entry38;

typedef struct {
    s8 pad[0x8214];
    Entry38 *unk8214;
} BigStruct;

extern BigStruct D_800EC410;

s32 func_80090FA0(void *arg0) {
    s16 *arg0s = (s16 *) arg0;
    Entry38 *entry;
    s16 idx;

    idx = arg0s[2];
    entry = &D_800EC410.unk8214[idx];
    entry->unk18 = (entry->unk18 & 0xFFF0) | 1;
    arg0s[1] = 0;
    arg0s[3] = 0;
    return 0;
}
