#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 words;                           // prim length in words
    u8 unk2;
    u8 unk3;
} UnkEntry;

s32 Cutscene_PrimListSize_80139FB8(UnkEntry *list, s32 n) {
    s32 i;
    s32 total;
    u8 count;

    i = 0;
    total = 0;

    if (n > 0) {
        do {
            count = list->words;
            i++;
            total += count;
            list += count;
        } while (i < n);
    }

    return total;
}
