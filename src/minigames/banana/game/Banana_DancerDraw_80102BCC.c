#include "ctx.h"
#include "libgpu.h"

// The display object as seen here: its buffer index (Banana_DispGetBufIndex_80101444).
typedef struct {
    u8 pad0[0x84];
    u8 bufIndex;                        // 0x84 double-buffer index 0/1
} DispBuf;

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

extern void Banana_DancerUpdatePrims_80102798(void *, u8);

void Banana_DancerDraw_80102BCC(POLY_FT4 (*obj)[6], DispBuf *context) {
    s32 i = 5;

    Banana_DancerUpdatePrims_80102798(obj, context->bufIndex);

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, &obj[context->bufIndex][i], 0);
        i--;
    }
}
