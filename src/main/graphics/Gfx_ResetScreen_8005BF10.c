#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

extern Rect D_800A5820_resetClearRect;
extern u8 D_800E7980_viewMatrix[];
extern s32 D_800EC084_fogScale, D_800EC41C_gameBufIdx;
extern s32 Gfx_InitBuffers_8005D00C(void);
extern s32 func_80028870(Rect *, s32, s32, s32);
extern s32 func_800286EC(s32);
extern void Matrix_Identity_8004639C(void *);

s32 Gfx_ResetScreen_8005BF10(void) {
    Rect rect = D_800A5820_resetClearRect;

    Gfx_InitBuffers_8005D00C();
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
    Matrix_Identity_8004639C(D_800E7980_viewMatrix);
    D_800EC084_fogScale = 0;
    D_800EC41C_gameBufIdx = 0;
    return 0;
}
