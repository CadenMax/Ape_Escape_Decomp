#include "ctx.h"

typedef struct Entry {
    s16 x;
    s16 y;
    u8 data[0x20];
} Entry;

typedef struct Entry2 {
    s16 x;
    s16 y;
    u8 data[0x20];
} Entry2;

extern u8 D_801415A8_actionLabels[];
extern Entry2 D_801415A4_actionPos[];

extern void MemCard_DrawText_80136000(void *, s16, s16, s32);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);

s32 MemCard_DrawActionList_8013FC5C(s32 arg0, s16 *arg1) {
    s32 i;
    s32 one;

    i = 0;
    one = 1;
    for (; i < 5; i++) {
        if (arg1[i] == one) {
            if (i == arg0) {
                MemCard_DrawText_80136000(&D_801415A8_actionLabels[arg0 * 0x24], ((Entry *)(D_801415A8_actionLabels - 4))[arg0].x,
                              ((Entry *)(D_801415A8_actionLabels - 4))[arg0].y, 1);
            } else {
                MemCard_DrawText_80136000(&D_801415A8_actionLabels[i * 0x24], ((Entry *)(D_801415A8_actionLabels - 4))[i].x,
                              ((Entry *)(D_801415A8_actionLabels - 4))[i].y, 0);
            }
        }
    }
    Pause_DrawCursor_800821B0(D_801415A4_actionPos[arg0].x + 0x1C, D_801415A4_actionPos[arg0].y, 0x50);
    return 0;
}
