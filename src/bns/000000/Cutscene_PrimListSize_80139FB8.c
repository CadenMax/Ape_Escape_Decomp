#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkEntry;

s32 Cutscene_PrimListSize_80139FB8(UnkEntry *arg0, s32 arg1) {
    s32 i;
    s32 total;
    u8 count;

    i = 0;
    total = 0;
    if (arg1 > 0) {
        do {
            count = arg0->unk1;
            i++;
            total += count;
            arg0 += count;
        } while (i < arg1);
    }
    return total;
}
