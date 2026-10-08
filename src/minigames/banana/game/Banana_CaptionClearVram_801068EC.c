#include "ctx.h"

extern void ClearImage_801089F0(s32, float, float, float);
extern void DrawSync_8010886C(s32);

void Banana_CaptionClearVram_801068EC(s32 self) {
    // r, g, b are u8 colours; the float 0.0f only happens to share 0's bit pattern
    ClearImage_801089F0(self + 0x624, 0.0f, 0.0f, 0.0f);
    DrawSync_8010886C(0);
}
