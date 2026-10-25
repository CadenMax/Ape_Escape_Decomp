#include "ctx.h"
#include "libgpu.h"

// The display object as seen here: its buffer index (Banana_DispGetBufIndex_80101444).
typedef struct {
    u8 pad0[0x84];
    u8 bufIndex;                        // 0x84 double-buffer index 0/1
} DispBuf;

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

void Banana_BgDraw_80102268(POLY_FT4 (*obj)[7], DispBuf *context) {
    s32 i = 6;

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, &obj[context->bufIndex][i], 0);
        i--;
    }
}
