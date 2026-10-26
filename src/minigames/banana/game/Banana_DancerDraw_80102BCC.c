#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

void Banana_DancerDraw_80102BCC(BananaDancer *obj, BananaDisp *context) {
    s32 i = 5;

    Banana_DancerUpdatePrims_80102798(obj, context->bufIndex);

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, &obj->prims[context->bufIndex][i], 0);
        i--;
    }
}
