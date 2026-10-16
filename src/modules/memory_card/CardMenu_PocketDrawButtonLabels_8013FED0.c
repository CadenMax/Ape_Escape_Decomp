#include "ctx.h"

typedef struct Thing {
    s16 x;
    s16 y;
    u8 pad[0x20];
} Thing;

typedef struct Data {
    u8 pad[0x24];
} Data;

extern Data D_8014192C_pocketButtonLabels[];
extern void CardMenu_DrawText_80136000(void *arg0, s16 arg1, s16 arg2, s32 arg3);

s32 CardMenu_PocketDrawButtonLabels_8013FED0(void) {
    Data *d;
    Thing *p;

    d = D_8014192C_pocketButtonLabels;
    p = (Thing *)((u8 *)d - 4);
    CardMenu_DrawText_80136000(&d[0], p[0].x, p[0].y, 0);
    CardMenu_DrawText_80136000(&d[1], p[1].x, p[1].y, 0);
    return 0;
}
