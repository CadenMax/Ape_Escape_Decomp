#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern void ClearImage(Rect16 *rect, s32 r, s32 g, s32 b);
extern void DrawSync(s32 arg0);
extern void VSync(s32 arg0);

void Cutscene_ClearScreens_80137AC4(void) {
    Rect16 rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x180;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    rect.y = 0x100;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
}
