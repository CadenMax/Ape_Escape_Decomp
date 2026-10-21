#include "ctx.h"

typedef struct {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8  text[0x20];                     // row text in the module glyph encoding
} Elem;

extern void CardMenu_DrawText_80136000(void *, s16, s16, s32);
extern u8 D_801414AC_menuTitles[];
extern u8 D_80141518_pocketSubtitle[];
extern u8 D_80141560_cardSubtitle[];
extern u8 D_80141584_monkeyBookSubtitle[];

s32 CardMenu_DrawMenuTitle_8013FB60(s32 menu) {
    u8 *p;
    Elem *e;

    CardMenu_DrawText_80136000(&D_801414AC_menuTitles[menu * 0x24],
                  ((Elem *)(D_801414AC_menuTitles - 4))[menu].x,
                  ((Elem *)(D_801414AC_menuTitles - 4))[menu].y, 1);

    switch (menu) {
    case 0:
        p = D_80141518_pocketSubtitle;
        e = (Elem *)(p - 4);
        CardMenu_DrawText_80136000(p, e->x, e->y, 0);
        CardMenu_DrawText_80136000(p + 0x24, e[1].x, e[1].y, 0);
        break;
    case 1: {
        u8 *q;
        Elem *f;

        q = D_80141560_cardSubtitle;
        f = (Elem *)(q - 0x4C);
        CardMenu_DrawText_80136000(q, f[2].x, f[2].y, 0);
        break;
    }
    case 2: {
        u8 *r;
        Elem *g;

        r = D_80141584_monkeyBookSubtitle;
        g = (Elem *)(r - 0x70);
        CardMenu_DrawText_80136000(r, g[3].x, g[3].y, 0);
        break;
    }
    }

    return 0;
}
