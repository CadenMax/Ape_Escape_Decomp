#include "ctx.h"

typedef struct {
    u8 data[0x20];
    s16 nx;
    s16 ny;
} Buf;

typedef struct {
    s16 x;
    s16 y;
    u8 data[0x20];
} Ent;

extern Buf D_80141680_buttonHelp[];

extern void MemCard_DrawText_80136000(void *, s16, s16, s32);

s32 MemCard_DrawButtonHelp_801400A4(s32 choosingSlot) {
    Buf *b;
    Ent *e;

    b = D_80141680_buttonHelp;
    e = (Ent *)((u8 *)b - 4);
    MemCard_DrawText_80136000(&b[0], e[0].x, e[0].y, 0);
    if (choosingSlot == 1) {
        MemCard_DrawText_80136000(&b[2], e[2].x, e[2].y, 0);
    } else {
        MemCard_DrawText_80136000(&b[1], e[1].x, e[1].y, 0);
    }
    return 0;
}
