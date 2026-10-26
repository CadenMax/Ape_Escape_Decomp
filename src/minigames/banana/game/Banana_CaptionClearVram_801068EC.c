// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_ClearImage_801089F0
#include "ctx.h"
#include "banana.h"
#include "mini3_libgpu.h"

// Declared as taking r, g and b as float (the definition takes them as u8): the shipped code in this file needs it.
s32 ClearImage_801089F0(RECT *rect, float r, float g, float b);

extern void DrawSync_8010886C(s32);

void Banana_CaptionClearVram_801068EC(s32 self) {
    // r, g, b are u8 colours; the float 0.0f only happens to share 0's bit pattern
    ClearImage_801089F0((RECT *)(self + 0x624), 0.0f, 0.0f, 0.0f);
    DrawSync_8010886C(0);
}
