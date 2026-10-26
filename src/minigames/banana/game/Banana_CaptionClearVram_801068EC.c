#include "ctx.h"
#include "banana.h"
#include "mini3_libgpu.h"

extern void DrawSync_8010886C(s32);

void Banana_CaptionClearVram_801068EC(s32 self) {
    // r, g, b are u8 colours; the float 0.0f only happens to share 0's bit pattern
    // Called through a cast where the bytes need it: it passes float where the function takes u8.
    ((s32 (*)(RECT *, float, float, float))ClearImage_801089F0)((RECT *)(self + 0x624), 0.0f, 0.0f, 0.0f);
    DrawSync_8010886C(0);
}
