#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MyRect;

extern s32 D_800BF03C_pauseBlurRow;
extern s32 D_800EC41C_gameBufIdx;
extern void func_80028998(MyRect *rect, void *addr);

void Pause_UploadBackground_8007F8A8(void) {
    MyRect rect;
    s32 count;
    s32 y;

    count = D_800BF03C_pauseBlurRow;
    rect.x = 0;
    rect.w = 0x180;
    if (count > 0) {
        rect.h = count;
        rect.y = (D_800EC41C_gameBufIdx != 0) << 8;
        func_80028998(&rect, (void *)0x801A8000);
    }
    y = count;
    if (count < 0x100) {
        rect.h = 0x100 - count;
        if (D_800EC41C_gameBufIdx != 0) {
            y = count + 0x100;
        }
        rect.y = y;
        func_80028998(&rect, (void *)(0x801A8000 + (count + 2) * 0x300));
    }
}
