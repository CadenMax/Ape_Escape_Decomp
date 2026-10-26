#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void LoadImage_80108B18(RECT *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionHighlight_80106A50(BananaCaption *self, u16 color) {
    RECT r;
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
        if (n >= self->highlighted + *self->listPtr) goto done;

        for (i = 0, t = self->tex[n].px; ; i++) {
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
        LoadImage_80108B18(&r, &self->tex[n]);
        DrawSync_8010886C(0);
    }
done:
    p = (u8 *)self->listPtr;
    k = self->highlighted;
    self->timer = 0x30;
    c = *p;
    self->listPtr = self->listPtr + 1;
    self->highlighted = k + c;
}
