#include "ctx.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} GRECT;

extern s32 func_800A37F0(u8 *);
extern u8 *Krom2RawAdd(s32);
extern void DrawSync(s32);
extern void Boot_ExpandGlyph_801381D0(u16 *, u8 *, u32, s32);
extern void LoadImage(GRECT *, u16 *);
void Boot_DrawKanjiText_80138090(u8 *str, GRECT *rr) {
    u16 buf[0x100];
    s32 len;
    u8 *s;
    s32 x0;
    struct { u8 *p; s32 z; } __attribute__((aligned(8))) font;
    s32 range;
    s32 n;
    GRECT *r;

    s = str;
    r = rr;
    len = func_800A37F0(s);
    x0 = r->x;

    for (; s < str + len; s++) {
        if (*s == '\n') {
            r->x = x0;
            r->y += r->h + 3;
            continue;
        }

        if (*s & 0x80) {
            s32 hi = *s++;
            range = 7;
            n = 0x1E;
            font.z = 0;
            font.p = Krom2RawAdd(*s | (hi << 8));
        }

        DrawSync(0);
        Boot_ExpandGlyph_801381D0(buf, font.p, range, n);
        LoadImage(r, buf);
        r->x++;
        LoadImage(r, buf);
        { s16 w = r->w; r->x += w; }
    }
}
