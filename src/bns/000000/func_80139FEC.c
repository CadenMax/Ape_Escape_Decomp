#include "ctx.h"

typedef struct UnkEntry {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkEntry;

u32 func_80139FEC(UnkEntry *arg0, u32 arg1) {
    UnkEntry *p;
    u32 total;
    u8 count;

    p = arg0;
    total = 0;
    if (arg1 != 0) {
        do {
            count = p->unk1;
            total += count;
            p += count;
        } while (total < arg1);
    }
    return total;
}
