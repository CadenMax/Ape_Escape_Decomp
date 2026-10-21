#include "ctx.h"

typedef struct UnkEntry {
    u8 unk0;
    u8 words;                           // prim length in words
    u8 unk2;
    u8 unk3;
} UnkEntry;

// Walks a prim list (byte 1 = words per prim) until the running word total reaches words and returns that total; Cutscene_BindObjects_8013998C uses it for copies of type-2 objects and passes this word total to Cutscene_SetPrimFlags_8013B940 as the prim count.
u32 Cutscene_PrimListSpan_80139FEC(UnkEntry *list, u32 words) {
    UnkEntry *p;
    u32 total;
    u8 count;

    p = list;
    total = 0;

    if (words != 0) {
        do {
            count = p->words;
            total += count;
            p += count;
        } while (total < words);
    }

    return total;
}
