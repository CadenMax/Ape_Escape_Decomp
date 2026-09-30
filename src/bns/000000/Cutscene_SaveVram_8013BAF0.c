#include "ctx.h"

typedef struct { s16 x, y, w, h; } Rect;

extern s32 D_8013C850_savedVramRectCount;
extern Rect D_8013C820_savedVramRects[];
extern void func_800289F8(Rect *, u32 *);
extern void func_80028998(Rect *, u32 *);

void Cutscene_SaveVram_8013BAF0(s32 restore) {
    u32 *p = (u32 *)0x80196000;
    s32 i;

    D_8013C850_savedVramRectCount = 6;
    if (restore == 0) {
        i = 0;
        do {
            func_800289F8(&D_8013C820_savedVramRects[i], p);
            p += D_8013C820_savedVramRects[i].w * D_8013C820_savedVramRects[i].h / 2;
            i++;
        } while (i < D_8013C850_savedVramRectCount);
    } else {
        i = 0;
        do {
            func_80028998(&D_8013C820_savedVramRects[i], p);
            p += D_8013C820_savedVramRects[i].w * D_8013C820_savedVramRects[i].h / 2;
            i++;
        } while (i < D_8013C850_savedVramRectCount);
    }
}
