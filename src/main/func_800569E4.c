#include "ctx.h"

typedef struct {
    u8 pad00[0x7E];
    u8 unk7E;
    u8 pad7F[0x61];
    u32 unkE0;
} Entity;

typedef struct {
    u8 pad00[0x10];
    s16 count;
} Manager;

extern Manager D_800E7890;
extern Entity D_800E6A20[];
extern u16 D_800AE9D2;

s32 func_800569E4(s16 arg0, s16 arg1) {
    s32 count;
    s32 idx;
    u16 r;
    Entity *e;

    if (D_800E7890.count == 0) {
        return -1;
    }
    count = D_800E7890.count;
    r = (u16)(D_800AE9D2 * 5 + 1);
    idx = (r >> 8) % count;
    D_800AE9D2 = r;
    while (count > 0) {
        e = &D_800E6A20[idx];
        if ((e->unk7E == arg0) && (((e->unkE0 >> 4) & 1) == arg1)) {
            return idx;
        }
        count--;
        idx = (idx + 1) % D_800E7890.count;
    }
    return -1;
}
