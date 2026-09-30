#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8  unk4[0x20];
} Elem;

extern void MemCard_DrawText_80136000(void *, s16, s16, s32);
extern u8 D_801414AC_menuTitles[];
extern u8 D_80141518_pocketSubtitle[];
extern u8 D_80141560_cardSubtitle[];
extern u8 D_80141584_monkeyBookSubtitle[];

s32 MemCard_DrawMenuTitle_8013FB60(s32 arg0) {
    u8 *p;
    Elem *e;

    MemCard_DrawText_80136000(&D_801414AC_menuTitles[arg0 * 0x24],
                  ((Elem *)(D_801414AC_menuTitles - 4))[arg0].unk0,
                  ((Elem *)(D_801414AC_menuTitles - 4))[arg0].unk2, 1);

    switch (arg0) {
    case 0:
        p = D_80141518_pocketSubtitle;
        e = (Elem *)(p - 4);
        MemCard_DrawText_80136000(p, e->unk0, e->unk2, 0);
        MemCard_DrawText_80136000(p + 0x24, e[1].unk0, e[1].unk2, 0);
        break;
    case 1: {
        u8 *q;
        Elem *f;

        q = D_80141560_cardSubtitle;
        f = (Elem *)(q - 0x4C);
        MemCard_DrawText_80136000(q, f[2].unk0, f[2].unk2, 0);
        break;
    }
    case 2: {
        u8 *r;
        Elem *g;

        r = D_80141584_monkeyBookSubtitle;
        g = (Elem *)(r - 0x70);
        MemCard_DrawText_80136000(r, g[3].unk0, g[3].unk2, 0);
        break;
    }
    }
    return 0;
}
