#include "ctx.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern s16 D_80135E34_menuCursor;
extern u32 D_80135D04_options;
extern void Boxing_GetTextRect_80104CB4(s32, Rect16 *);
extern void Boxing_PrintText_80104BA4(s16 *);

void Boxing_DrawMenu_801154EC(s32 *m, u16 flags, Rect16 *r) {
    Rect16 rc;
    s16 i;
    s16 n;
    s16 *p;
    s32 k;

    n = *(s16 *)m;
    for (i = 0; i < n; i++) {
        Boxing_GetTextRect_80104CB4(m[i + 1], &rc);

        if (i != 0) {
            if (r->x > rc.x) {
                r->w = r->x + r->w - rc.x;
                r->x = rc.x;
            }

            if (r->x + r->w < rc.x + rc.w) {
                r->w = rc.x + rc.w - r->x;
            }

            if (r->y > rc.y) {
                r->h = r->y + r->h - rc.y;
                r->y = rc.y;
            }

            if (r->y + r->h < rc.y + rc.h) {
                r->h = rc.y + rc.h - r->y;
            }
        } else {
            *r = rc;
        }

        if (D_80135E34_menuCursor != i || (flags & 8)) {
            p = (s16 *)m[i + 1];
            k = m[i + m[0] + 1];
            if ((k & ~0xFFF) == ~0xFFF && (D_80135D04_options & (1 << k))) {
                while (*p++ != -1) {
                }
            }

            Boxing_PrintText_80104BA4(p);
        }
    }
}
