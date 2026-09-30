#include "ctx.h"

extern void ClearImage_801089F0(s32, float, float, float);
extern void DrawSync_8010886C(s32);

void Banana_CaptionClearVram_801068EC(s32 arg0) {
    ClearImage_801089F0(arg0 + 0x624, 0.0f, 0.0f, 0.0f);
    DrawSync_8010886C(0);
}
