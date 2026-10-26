#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b);
extern void DrawSync_8010886C(s32);

void Banana_DispClear_801012F0(BananaDisp *o, u8 r, u8 g, u8 b) {
    RECT rc = (o->drawEnv + o->bufIndex)->clip;
    ClearImage_801089F0(&rc, r, g, b);
    DrawSync_8010886C(0);
}
