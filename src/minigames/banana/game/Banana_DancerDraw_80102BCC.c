#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

extern void Banana_DancerUpdatePrims_80102798(void *, u8);

void Banana_DancerDraw_80102BCC(POLY_FT4 (*obj)[6], BananaDisp *context) {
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
