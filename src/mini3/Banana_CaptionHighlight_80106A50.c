#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 pad0[0x624];
    u16 unk624;
    u16 unk626;
    u8 pad628[4];
    u16 tex[19][16][16];
    u8 pad[0x2C58 - 0x62C - 19 * 0x200];
    u8 *unk2C58;
    u8 unk2C5C;
    u8 unk2C5D;
    u8 unk2C5E;
    u8 unk2C5F;
    u8 unk2C60;
} Obj;

extern void LoadImage_80108B18(Rect *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionHighlight_80106A50(Obj *arg0, u16 arg1) {
    Rect r;
    s32 n;
    s32 i, j;
    u8 *p;
    s32 k;
    s32 c;
    u16 (*t)[16];
    u16 *q;

    for (n = arg0->unk2C5E; ; n++) {
        if (n >= arg0->unk2C5E + *(s8 *)arg0->unk2C58) goto done;
        for (i = 0, t = arg0->tex[n]; ; i++) {
            if (i >= 16) goto next;
            for (j = 0; ; j++) {
                if (j >= 16) goto nexti;
                q = &t[j][i];
                if (*q != 0) {
                    *q = arg1;

                }
            }
        nexti:;
        }
    next:
        r.x = arg0->unk624 + (n % 4) * 16;
        r.y = arg0->unk626 + (n / 4) * 16;
        r.w = 16;
        r.h = 16;
        LoadImage_80108B18(&r, arg0->tex[n]);
        DrawSync_8010886C(0);
    }
done:
    p = arg0->unk2C58;
    k = arg0->unk2C5E;
    arg0->unk2C60 = 0x30;
    c = *p;
    arg0->unk2C58 = arg0->unk2C58 + 1;
    arg0->unk2C5E = k + c;
}
