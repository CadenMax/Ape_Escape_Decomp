#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 pad0[0x624];
    u16 vramX;                          // glyph area in VRAM: x (RECT)
    u16 vramY;                          // glyph area in VRAM: y
    u8 pad628[4];
    u16 tex[19][16][16];
    u8 pad[0x2C58 - 0x62C - 19 * 0x200];
    u8 *listPtr;                        // cursor into the count list (-1 = end); mode 0 reveals that many glyphs, mode 1 highlights them
    u8 mode;                            // 0 reveal, 1 highlight (Banana_CaptionSetMode_80106BA0)
    u8 shown;                           // glyphs revealed so far
    u8 highlighted;                     // glyphs recoloured so far
    u8 glyphCount;                      // glyphs in the text
    u8 timer;                           // frames to the next list step (0x30 reload)
} Obj;

extern void LoadImage_80108B18(Rect *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionHighlight_80106A50(Obj *self, u16 color) {
    Rect r;
    s32 n;
    s32 i, j;
    u8 *p;
    s32 k;
    s32 c;
    u16 (*t)[16];
    u16 *q;

    // the three loop exits are gotos, not break or loop conditions: either form moves the end tests;
    // needed for the byte match
    for (n = self->highlighted; ; n++) {
        if (n >= self->highlighted + *(s8 *)self->listPtr) goto done;

        for (i = 0, t = self->tex[n]; ; i++) {
            if (i >= 16) goto next;

            for (j = 0; ; j++) {
                if (j >= 16) goto nexti;
                q = &t[j][i];
                if (*q != 0) {
                    *q = color;
                }
            }

        nexti:;
        }

    next:
        r.x = self->vramX + (n % 4) * 16;
        r.y = self->vramY + (n / 4) * 16;
        r.w = 16;
        r.h = 16;
        LoadImage_80108B18(&r, self->tex[n]);
        DrawSync_8010886C(0);
    }
done:
    p = self->listPtr;
    k = self->highlighted;
    self->timer = 0x30;
    c = *p;
    self->listPtr = self->listPtr + 1;
    self->highlighted = k + c;
}
