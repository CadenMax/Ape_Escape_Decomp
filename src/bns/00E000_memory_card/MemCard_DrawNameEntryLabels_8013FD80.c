#include "ctx.h"

typedef struct Pair {
    s16 x;
    s16 y;
} Pair;

typedef struct Sub {
    u8 unk0[0x24];
} Sub;

extern Sub D_80141734_nameEntryLabels[];
extern void MemCard_DrawText_80136000(void *, s16, s16, s32);

s32 MemCard_DrawNameEntryLabels_8013FD80(s16 *shown) {
    s32 i;
    Sub *sb;
    Pair *pr;

    for (i = 0; i < 7; i++) {
        if (shown[i] == 1) {
            sb = &D_80141734_nameEntryLabels[i];
            pr = (Pair *)((u8 *)&D_80141734_nameEntryLabels[i] - 4);
            MemCard_DrawText_80136000(sb, pr->x, pr->y, 0);
        }
    }
    return 0;
}
