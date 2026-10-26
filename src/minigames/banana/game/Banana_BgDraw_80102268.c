#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

void Banana_BgDraw_80102268(BananaBg *obj, BananaDisp *context) {
    s32 i = 6;

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, &obj->prims[context->bufIndex][i], 0);
        i--;
    }
}
